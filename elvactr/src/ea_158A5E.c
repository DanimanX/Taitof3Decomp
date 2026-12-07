/* ROM 0x158A5E: per-tick step of the "stairs" object state.  It counts the
 * +0x56 timer down; when it expires it clears +0x64/+0x68, seeds +0x90 =
 * 0x3100, chains the state fn at +0x0C to 0x14F78E, fills the +0xBC..+0xC6
 * tile/actor fields with 0x14F550, points +0x1C at 0x1597AC, sets +0x20 =
 * &+0x34 and clears +0x44.  Every tick it mirrors +0x46/+0x4A into
 * +0xD8/+0xDC, runs 0x14F316 and tail-jumps into 0x3AAC (task re-arm).
 *
 *   158A5E  subq.w #1,$56(a4) ; tst.w $56(a4) ; bgt.w $158AA6
 *   158A6A  clr.l $64(a4) ; clr.l $68(a4) ; move.l #$3100,$90(a4)
 *   158A7A  move.l #$14F78E,$C(a4)
 *   158A82  move.w $4A(a4),-(SP) ; move.w $46(a4),-(SP)
 *   158A8A  jsr $14F550 ; addq.w #4,SP
 *   158A92  move.l #$1597AC,$1C(a4) ; lea $34(a4),A0 ; move.l A0,$20(a4)
 *   158AA2  clr.w $44(a4)
 *   158AA6  move.l $46(a4),$D8(a4) ; move.l $4A(a4),$DC(a4)
 *   158AB2  jsr $14F316 ; 158AB8 jmp $3AAC
 */
#include "ea_auto.h"

/* .b/.w writes to a data register keep the upper bits. */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

/* cmp2.w: C set (=bcs) when v lies outside the signed bound pair at addr. */
static int cmp2_outside(const f3mem_t *m, uint32_t addr, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, addr), hi = (int16_t)rd16(m, addr + 2u);

    return (int16_t)v < lo || (int16_t)v > hi;
}

/* ROM 0x0BD546: re-test bit 0 of the map tile at (D0.w, D1.w) through
 * 0x0BD516, and when that test comes back clear (D0.w = 0) scan the object
 * table at 0x41B81C (count word 0x41B818) for an object whose +0x34/+0x3C
 * box holds the point (D0 = 1) or whose non-null +0x24/+0x2C box does
 * (D0 = 2); A0 = the object found.  D0 = 0 when nothing matched (the 0x41B818
 * count goes negative, or the table runs out).  Only the low words of D0/D1
 * are saved/restored.  Returns 1 when the flags this rts leaves make the
 * caller's `ble` branch: Z set, or N set with V clear - the 0xFFFF "tile bit
 * set" result of 0x0BD516 sign-extends to a word with N=1. */
static int Sub_0BD546(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t dx = (uint16_t)r->d[0], dy = (uint16_t)r->d[1];
    uint16_t count, counter, res;
    uint32_t a0 = r->a[0], a1 = r->a[1];
    uint32_t s2, s1;
    int nflag, zflag, hit;

    r->a[7] = sp - 4u;                              /* 0x0BD546 movem.w d0-d1,-(SP) */
    wr16(m, r->a[7] + 0u, dx);
    wr16(m, r->a[7] + 2u, dy);

    push_long(m, r, 0x000BD54Cu);                   /* 0x0BD54A bsr.b $0BD516 */
    Ea_0BD516(m, r);
    res = (uint16_t)r->d[0];                        /* 0x0BD53E ext.w d0 */
    nflag = (res & 0x8000u) != 0;
    zflag = (res == 0u);

    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)(dx);                    /* 0x0BD54C movem.w (SP)+,d0-d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)(uint16_t)(dy);
    r->a[7] += 4u;

    if (!zflag)                                     /* 0x0BD550 bne.b $0BD59C */
        return nflag;                               /* 0x0BD59C rts, flags kept */

    count = rd16(m, 0x0041B818u);                   /* 0x0BD552 tst.w $41B818 */
    if ((int16_t)count < 0) {                       /* 0x0BD558 bmi.b $0BD59A */
        r->d[0] = 0u;                               /* 0x0BD59A moveq #0,d0 */
        return 1;                                   /* Z set -> ble taken */
    }

    s2 = r->d[2];                                   /* 0x0BD55A movem.l d2/a1,-(SP) */
    s1 = r->a[1];
    r->a[7] -= 8u;
    wr32(m, r->a[7] + 0u, s2);
    wr32(m, r->a[7] + 4u, s1);

    counter = count;                                /* 0x0BD55E move.w $41B818,d2 */
    a1 = 0x0041B81Cu;                               /* 0x0BD564 lea $41B81C.l,a1 */
    hit = 0;
    for (;;) {
        a0 = rd32(m, a1);                           /* 0x0BD56A movea.l (A1)+,A0 */
        a1 += 4u;
        if (!cmp2_outside(m, a0 + 0x34u, dx) &&     /* 0x0BD56C cmp2.w $34(A0),D0 */
            !cmp2_outside(m, a0 + 0x3Cu, dy)) {     /* 0x0BD574 cmp2.w $3C(A0),D1 */
            hit = 1;                                /* 0x0BD5AA moveq #1,d0 */
            break;
        }
        if (rd32(m, a0 + 0x24u) != 0u &&            /* 0x0BD57C tst.l $24(A0) */
            !cmp2_outside(m, a0 + 0x24u, dx) &&     /* 0x0BD582 cmp2.w $24(A0),D0 */
            !cmp2_outside(m, a0 + 0x2Cu, dy)) {     /* 0x0BD58A cmp2.w $2C(A0),D1 */
            hit = 2;                                /* 0x0BD5A2 moveq #2,d0 */
            break;
        }
        counter = (uint16_t)(counter - 1u);         /* 0x0BD592 dbra d2,$0BD56A */
        if (counter == 0xFFFFu)
            break;
    }

    r->d[2] = s2;                                   /* 0x0BD596/59E/5A6 movem.l (SP)+ */
    r->a[1] = s1;
    r->a[7] += 8u;
    r->d[0] = (uint32_t)hit;                        /* moveq #0/#1/#2,d0 */
    r->a[0] = a0;
    return (hit == 0) ? 1 : 0;                      /* moveq #0 -> Z -> ble taken */
}

/* ROM 0x14F550: fill the object's +0xBE..+0xC4 box words from the map record
 * that 0x0BD9F2 returns for (+0x46, +0x4A) (D0 -> +0xBC), then look the point
 * up with 0x0BD546: the actor pointer it returns goes to +0xC6, or 0 when the
 * `ble` fires. */
static void Sub_14F550(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;

    r->d[1] = wset(r->d[1], rd16(m, a4 + 0x004Au)); /* 0x14F550 move.w $4A(a4),d1 */
    r->d[0] = wset(r->d[0], rd16(m, a4 + 0x0046u)); /* 0x14F554 move.w $46(a4),d0 */

    push_long(m, r, 0x0014F55Eu);                   /* 0x14F558 jsr $0BD9F2 */
    Ea_0BD9F2(m, r);

    wr16(m, a4 + 0x00BCu, (uint16_t)r->d[0]);       /* 0x14F55E move.w d0,$BC(a4) */
    a0 = r->a[0];
    wr16(m, a4 + 0x00BEu, rd16(m, a0 + 0u));        /* 0x14F562 move.w (a0),$BE(a4) */
    wr16(m, a4 + 0x00C0u, rd16(m, a0 + 2u));        /* 0x14F566 move.w $2(a0),$C0(a4) */
    wr16(m, a4 + 0x00C2u, rd16(m, a0 + 4u));        /* 0x14F56C move.w $4(a0),$C2(a4) */
    wr16(m, a4 + 0x00C4u, rd16(m, a0 + 6u));        /* 0x14F572 move.w $6(a0),$C4(a4) */

    r->d[1] = wset(r->d[1], (uint16_t)r->d[0]);     /* 0x14F578 move.w d0,d1 */
    r->d[0] = wset(r->d[0], rd16(m, a4 + 0x0046u)); /* 0x14F57A move.w $46(a4),d0 */

    push_long(m, r, 0x0014F584u);                   /* 0x14F57E jsr $0BD546 */
    if (!Sub_0BD546(m, r))                          /* 0x14F584 ble.w $14F58E */
        wr32(m, a4 + 0x00C6u, r->a[0]);             /* 0x14F588 move.l a0,$C6(a4) */
    else
        wr32(m, a4 + 0x00C6u, 0u);                  /* 0x14F58E move.l #0,$C6(a4) */
}                                                   /* 0x14F596 rts */

int Ea_158A5E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr16(m, a4 + 0x0056u,                           /* 0x158A5E subq.w #1,$56(a4) */
         (uint16_t)(rd16(m, a4 + 0x0056u) - 1u));

    if ((int16_t)rd16(m, a4 + 0x0056u) <= 0) {      /* 0x158A62 tst.w ; bgt.w $158AA6 */
        wr32(m, a4 + 0x0064u, 0u);                  /* 0x158A6A clr.l $64(a4) */
        wr32(m, a4 + 0x0068u, 0u);                  /* 0x158A6E clr.l $68(a4) */
        wr32(m, a4 + 0x0090u, 0x00003100u);         /* 0x158A72 move.l #$3100,$90(a4) */
        wr32(m, a4 + 0x000Cu, 0x0014F78Eu);          /* 0x158A7A move.l #$14F78E,$C(a4) */

        push_word(m, r, rd16(m, a4 + 0x004Au));     /* 0x158A82 move.w $4A(a4),-(SP) */
        push_word(m, r, rd16(m, a4 + 0x0046u));     /* 0x158A86 move.w $46(a4),-(SP) */
        push_long(m, r, 0x00158A90u);               /* 0x158A8A jsr $14F550 */
        Sub_14F550(m, r);
        r->a[7] += 4u;                              /* 0x158A90 addq.w #4,SP */

        wr32(m, a4 + 0x001Cu, 0x001597ACu);         /* 0x158A92 move.l #$1597AC,$1C(a4) */
        r->a[0] = a4 + 0x0034u;                     /* 0x158A9A lea $34(a4),A0 */
        wr32(m, a4 + 0x0020u, r->a[0]);             /* 0x158A9E move.l a0,$20(a4) */
        wr16(m, a4 + 0x0044u, 0u);                  /* 0x158AA2 clr.w $44(a4) */
    }

    wr32(m, a4 + 0x00D8u, rd32(m, a4 + 0x0046u));   /* 0x158AA6 move.l $46(a4),$D8(a4) */
    wr32(m, a4 + 0x00DCu, rd32(m, a4 + 0x004Au));   /* 0x158AAC move.l $4A(a4),$DC(a4) */

    push_long(m, r, 0x00158AB8u);                   /* 0x158AB2 jsr $14F316 */
    if (Ea_14F316(m, r) != 0) return -1;

    return Ea_003AAC(m, r);                         /* 0x158AB8 jmp $3AAC */
}
