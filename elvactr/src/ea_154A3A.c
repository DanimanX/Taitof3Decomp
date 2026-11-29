/* ROM 0x154A3A: (re)initialise the elevator/panel object at A4 -- key its two
 * probe words A4+0x46/0x4A off the LCG at 0x4007A2, free the linked node at
 * A4+4, fill the tile block A4+0xBC..A4+0xC6 from the map probe, then set up
 * the 8 state fields and re-arm the state machine:
 *
 *   154A3A  jsr $1338                 ; D0 = swapped LCG long
 *   154A40  D1 = (D0 & $F000) | $10000
 *   154A4E  word A4+0xAC = 0 ; jsr $A6954 (unlink node at A4+4)
 *   154A62  long A4+0xDA = D1
 *   154A66  jsr $1338 ; D0 = (D0 & $F000) | $30000 ; long A4+0xDE = D0
 *   154A7C  long A4+0x64 = A4+0xDA ; long A4+0x68 = A4+0xDE
 *   154A88  push word A4+0x4A ; push word A4+0x46 ; jsr $14F550 ; SP += 4
 *   154A98  clr.w A4+0x5E ; A4+0x90 = $2E00 ; A4+0x96 = $46 ...
 *   154AD6  jmp $3A4A                 ; arm the four handlers, A4+0 = $3A7A
 *
 * The trailing jmp is the re-arm block at 0x003A4A, so its stores and its rts
 * are inlined here: A4+0/0x0C/0x10/0x14/0x18/0x20 are written, A0 = A4+0x34,
 * A6 = 0x3A7A, and SP pops the caller's return address.
 * D0/D1 end as the probe words (sign-extended by 0x0BD54C movem.w), D2-D7
 * are untouched and A1 is what 0x0A6954 left there. */
#include "ea_auto.h"

/* ---- the ROM callees that have no translation yet ----------------------- */

/* asr.w #n on a 16-bit word: arithmetic (sign-preserving) shift. */
static uint16_t asr_w(uint16_t v, unsigned n)
{
    int16_t s = (int16_t)v;

    return s >= 0 ? (uint16_t)(s >> n) : (uint16_t)~((uint16_t)(~s) >> n);
}

/* Word operand sign-extended to a 32-bit delta (adda.w / Dn.w*2 / disp16). */
static uint32_t sx16(uint16_t v)
{
    return (uint32_t)(int32_t)(int16_t)v;
}

/* bftst (ea){...}: the descriptor holds the bit offset in bits 11-6 and the
 * width in bits 4-0 (0 = 32), the offset counting from the MSB of the byte at
 * ea. Calibrated on this ROM: $0041 = {1:1} (mask 0x40), $0341 = {13:1} (0x04
 * in the second byte), $0801 = {32:1} (bit 0 of the fifth byte). Returns 1
 * when any bit of the field is set (Z clear). */
static int bftst_mem(const f3mem_t *m, uint32_t ea, uint16_t desc)
{
    unsigned off = (unsigned)(desc >> 6);
    unsigned width = (unsigned)(desc & 0x1Fu), i;

    if (width == 0u)
        width = 32u;
    for (i = 0; i < width; i++) {
        unsigned b = off + i;

        if ((rd8(m, ea + (b >> 3)) & (0x80u >> (b & 7u))) != 0u)
            return 1;
    }
    return 0;
}

/* cmp2.w (ea),Dn: true when Dn.w lies outside the signed bounds at ea. */
static int outside(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea), hi = (int16_t)rd16(m, ea + 2u);

    return (int16_t)v < lo || (int16_t)v > hi;
}

/* 0x0BD516: map-cell probe at (D0.w,D1.w). Column = (D0.w - A5+0x998) asr 2,
 * row = (D1.w - A5+0x99A) asr 1; past A5+0x99C / A5+0x99E is off the map
 * (moveq #0,D0). Otherwise A0 = the strip base at A5+0x994 plus the
 * sign-extended word at (A0 + row*2), and D0.w = $FFFF when bit {32:1} of that
 * byte (descriptor $0801: offset 32 = bit 0 of the fifth byte, width 1) is
 * set. Returns 1 for a solid cell; leaves A0 in *a0p. */
static int s_0BD516(const f3mem_t *m, f3regs_t *r, uint32_t *a0p)
{
    const uint32_t a5 = r->a[5];
    uint16_t col, row;
    uint32_t a0;
    int solid;

    col = asr_w((uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x0998u)), 2);
    if (col >= rd16(m, a5 + 0x099Cu)) {               /* 0x0BD51C bcc */
        r->d[0] = 0u;                                 /* 0x0BD542 moveq #0 */
        return 0;
    }
    row = asr_w((uint16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x099Au)), 1);
    if (row >= rd16(m, a5 + 0x099Eu)) {               /* 0x0BD52C bcc */
        r->d[0] = 0u;
        return 0;
    }
    a0 = rd32(m, a5 + 0x0994u);                       /* 0x0BD530 */
    a0 += sx16(rd16(m, a0 + sx16(row) * 2u));         /* 0x0BD534 adda.w */
    *a0p = a0;
    solid = bftst_mem(m, a0, 0x0801u);                /* 0x0BD538 bftst (a0){32:1} */
    /* 0x0BD52E ext.l d0 ; 0x0BD53C sne.b d0 ; 0x0BD53E ext.w d0 */
    r->d[0] = ((uint32_t)(int32_t)(int16_t)col & 0xFFFF0000u) |
              (solid ? 0xFFFFu : 0u);
    return solid;
}

/* 0x0BD546: probe the cell then look for a record covering (D0.w,D1.w) in the
 * D2+1 object pointers at 0x41B81C, whose boxes sit at +0x24/+0x2C (secondary,
 * only when +0x24 is set) and +0x34/+0x3C (primary):
 *
 *   0BD546  movem.w D0-D1,-(SP) ; bsr $BD516 ; movem.w (SP)+,D0-D1
 *   0BD550  bne rts                       ; solid cell -> D0/D1 restored, N=1
 *   0BD552  tst.w $41B818 ; bmi. not-found
 *   0BD56A  (A1)+ -> A0 ; cmp2 $34(A0),D0 ; bcs next ; cmp2 $3C(A0),D1 ; bcc found1
 *   0BD57C  if long $24(A0): cmp2 $24(A0),D0 ; bcs next ; cmp2 $2C(A0),D1 ; bcc found2
 *   0BD592  dbra D2,0BD56A ; not-found: moveq #0,D0
 *   0BD59E  found2: movem.l (SP)+,D2/A1 ; moveq #2,D0
 *   0BD5A6  found1: movem.l (SP)+,D2/A1 ; moveq #1,D0
 *
 * Only A0/D0/D1 change. A movem.w load into a data register sign-extends the
 * word, so D0/D1 come back sign-extended. Returns 1 when the caller's BLE at
 * 0x14F584 is taken (Z set by moveq #0, or N=1 from the solid-cell ext.w). */
static int s_0BD546(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], a0 = r->a[0];
    const uint16_t d0w = (uint16_t)d0, d1w = (uint16_t)d1;
    uint16_t count;
    uint32_t a1;
    int found = 0;

    /* 0x0BD546 movem.w d0-d1,-(a7): D0 at SP+0, D1 at SP+2 */
    sp -= 4u;
    r->a[7] = sp;
    wr16(m, sp + 0u, d0w);
    wr16(m, sp + 2u, d1w);

    found = s_0BD516(m, r, &a0);

    /* 0x0BD54C movem.w (a7)+,d0-d1 -- word loads sign-extend into the long */
    sp += 4u;
    r->a[7] = sp;
    d0 = (uint32_t)(int32_t)(int16_t)d0w;
    d1 = (uint32_t)(int32_t)(int16_t)d1w;
    if (found != 0) {                                 /* 0x0BD550 bne */
        r->d[0] = d0;
        r->d[1] = d1;
        r->a[0] = a0;
        return 1;                                     /* BLE taken: N=1 */
    }

    count = rd16(m, 0x0041B818u);                     /* 0x0BD552 tst.w */
    if ((int16_t)count < 0) {                         /* 0x0BD558 bmi */
        r->d[0] = 0u;                                 /* 0x0BD59A moveq #0 */
        r->d[1] = d1;
        r->a[0] = a0;
        return 1;
    }

    /* 0x0BD55A movem.l d2/a1,-(a7): D2 at SP+0, A1 at SP+4 */
    sp -= 8u;
    r->a[7] = sp;
    wr32(m, sp + 0u, r->d[2]);
    wr32(m, sp + 4u, r->a[1]);

    a1 = 0x0041B81Cu;                                 /* 0x0BD564 */
    for (;;) {
        a0 = rd32(m, a1);                             /* 0x0BD56A movea.l (a1)+ */
        a1 += 4u;
        if (!outside(m, a0 + 0x34u, d0w)) {           /* 0x0BD56C bcs */
            if (!outside(m, a0 + 0x3Cu, d1w)) {       /* 0x0BD574 bcc */
                d0 = 1u;                              /* 0x0BD5A6 moveq #1 */
                found = 1;
                break;
            }
        }
        if (rd32(m, a0 + 0x24u) != 0u &&              /* 0x0BD57C tst.l */
            !outside(m, a0 + 0x24u, d0w) &&           /* 0x0BD582 bcs */
            !outside(m, a0 + 0x2Cu, d1w)) {           /* 0x0BD58A bcc */
            d0 = 2u;                                  /* 0x0BD59E moveq #2 */
            found = 1;
            break;
        }
        if (count == 0u)                              /* 0x0BD592 dbra d2 */
            break;
        count--;
    }

    /* 0x0BD596 / 0x0BD59E / 0x0BD5A6 movem.l (a7)+,d2/a1 */
    r->d[2] = rd32(m, sp + 0u);
    r->a[1] = rd32(m, sp + 4u);
    r->a[7] = sp + 8u;
    if (found == 0)                                   /* 0x0BD59A moveq #0 */
        d0 = 0u;
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    return found == 0 ? 1 : 0;                        /* moveq #1/#2: Z=0 */
}

/* 0x14F550: build the object's 6-word tile block from the map probe at
 * (A4+0x46,A4+0x4A) and keep the covering record pointer in A4+0xC6:
 *
 *   14F550  D1 = A4+0x4A ; D0 = A4+0x46 ; jsr $BD9F2
 *   14F55E  A4+0xBC = D0.w ; A4+0xBE/0xC0/0xC2/0xC4 = A0[0..3]
 *   14F578  D1 = D0.w ; D0 = A4+0x46 ; jsr $BD546 ; ble clear
 *   14F588  A4+0xC6 = A0            (or long 0 when the BLE is taken)
 *   14F596  rts
 *
 * A7 points at the caller's return address on entry and past it on return. */
static void s_14F550(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];

    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x4Au);  /* 0x14F550 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);  /* 0x14F554 */
    push_long(m, r, 0x0014F55Eu);                             /* 0x14F558 */
    Ea_0BD9F2(m, r);

    wr16(m, a4 + 0xBCu, (uint16_t)r->d[0]);                   /* 0x14F55E */
    wr16(m, a4 + 0xBEu, rd16(m, r->a[0] + 0u));               /* 0x14F562 */
    wr16(m, a4 + 0xC0u, rd16(m, r->a[0] + 2u));               /* 0x14F566 */
    wr16(m, a4 + 0xC2u, rd16(m, r->a[0] + 4u));               /* 0x14F56C */
    wr16(m, a4 + 0xC4u, rd16(m, r->a[0] + 6u));               /* 0x14F572 */

    r->d[1] = (r->d[1] & 0xFFFF0000u) | (r->d[0] & 0xFFFFu);  /* 0x14F578 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);  /* 0x14F57A */
    push_long(m, r, 0x0014F584u);                             /* 0x14F57E */
    if (s_0BD546(m, r) != 0)                                  /* 0x14F584 ble */
        wr32(m, a4 + 0xC6u, 0u);                              /* 0x14F58E */
    else
        wr32(m, a4 + 0xC6u, r->a[0]);                         /* 0x14F588 */

    r->a[7] += 4u;                                            /* 0x14F596 rts */
}

/* ---- the routine ------------------------------------------------------- */

int Ea_154A3A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t entry_sp = r->a[7];

    /* 0x154A3A jsr $1338 ; 0x154A40..0x154A48 D1 = (D0 & $F000) | $10000 */
    push_long(m, r, 0x00154A40u);
    Ea_001338(m, r);
    r->d[1] = (r->d[0] & 0x0000F000u) | 0x00010000u;

    /* 0x154A4E word A4+0xAC = 0 ; 0x154A54 jsr $A6954 (unlink node at A4+4) */
    wr16(m, a4 + 0xACu, 0u);
    push_long(m, r, 0x00154A5Au);
    Ea_0A6954(m, r);

    /* 0x154A5A long A4+4 = 0 ; 0x154A62 long A4+0xDA = D1 */
    wr32(m, a4 + 0x04u, 0u);
    wr32(m, a4 + 0xDAu, r->d[1]);

    /* 0x154A66 jsr $1338 ; 0x154A6C..0x154A72 D0 = (D0 & $F000) | $30000 */
    push_long(m, r, 0x00154A6Cu);
    Ea_001338(m, r);
    r->d[0] = (r->d[0] & 0x0000F000u) | 0x00030000u;

    /* 0x154A78 long A4+0xDE = D0 ; 0x154A7C long A4+0x64 = A4+0xDA ;
     * 0x154A82 long A4+0x68 = A4+0xDE */
    wr32(m, a4 + 0xDEu, r->d[0]);
    wr32(m, a4 + 0x64u, rd32(m, a4 + 0xDAu));
    wr32(m, a4 + 0x68u, rd32(m, a4 + 0xDEu));

    /* 0x154A88..0x154A90 word A4+0x4A then word A4+0x46 pushed, jsr $14F550 */
    push_word(m, r, rd16(m, a4 + 0x4Au));
    push_word(m, r, rd16(m, a4 + 0x46u));
    push_long(m, r, 0x00154A96u);
    s_14F550(m, r);
    r->a[7] += 4u;                                    /* 0x154A96 addq.w #4,a7 */

    /* 0x154A98..0x154AC4 the state block */
    wr16(m, a4 + 0x5Eu, 0u);                          /* clr.w $5e(a4) */
    wr32(m, a4 + 0x90u, 0x00002E00u);                 /* move.l #$2e00 */
    wr16(m, a4 + 0x96u, 0x0046u);                     /* move.w #$46 */
    wr32(m, a4 + 0x1Cu, 0x00154B4Cu);                 /* move.l #$154b4c */
    wr16(m, a4 + 0x4Eu, 1u);                          /* move.w #$1 */
    wr16(m, a4 + 0x52u, 2u);                          /* move.w #$2 */
    wr16(m, a4 + 0x54u, 8u);                          /* move.w #$8 */
    wr16(m, a4 + 0x56u, 0x0050u);                     /* move.w #$50 */

    /* 0x154ACA lea $34(a4),A0 ; 0x154ACE long A4+0x20 = A0 */
    r->a[0] = a4 + 0x34u;
    wr32(m, a4 + 0x20u, r->a[0]);

    /* 0x154AD2 clr.w $44(a4) */
    wr16(m, a4 + 0x44u, 0u);

    /* 0x154AD6 jmp $3A4A -- the re-arm block: four handlers, the frame at
     * A4+0x20, A6 = $3A7A stored at A4+0 (the next tick), then its rts. */
    wr32(m, a4 + 0x0Cu, 0x00003A9Au);
    wr32(m, a4 + 0x10u, 0x00003AA0u);
    wr32(m, a4 + 0x14u, 0x00003AA6u);
    wr32(m, a4 + 0x18u, 0x00003AACu);
    r->a[0] = a4 + 0x34u;                             /* 0x003A6A lea */
    wr32(m, a4 + 0x20u, r->a[0]);                     /* 0x003A6E */
    r->a[6] = 0x00003A7Au;                            /* 0x003A72 lea $3a7a(pc) */
    wr32(m, a4 + 0x00u, r->a[6]);                     /* 0x003A76 move.l a6,(a4) */

    r->a[7] = entry_sp + 4u;                          /* 0x003A78 rts */
    return 0;
}
