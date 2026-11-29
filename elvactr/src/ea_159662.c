/* ROM 0x159662: the "arrive" arm of the 0x159626 script -- install A0 as the
 * object's script pointer A4+0x20, clear the script step A4+0x44, then fall
 * into the shared tick tail at 0x15975C: latch the frame counter into A4+0xD6,
 * zero the +0x64/+0x68 velocities, set the +0x90 constant, and re-sample the
 * floor under (A4+0x46,A4+0x4A) through 0x14F550.
 *
 *   159662  $20(a4) = A0 ; clr.w $44(a4) ; bra.w 15975C
 *   15975C  $d6(a4) = $1bc6(a5) ; clr.l $64(a4) ; clr.l $68(a4)
 *   15976A  $90(a4) = #$3100
 *   159772  push $4a(a4), $46(a4) ; jsr 14F550 ; addq.w #4,a7 ; rts
 */
#include "ea_auto.h"

/* asr.w #n on a 16-bit word: arithmetic (sign-preserving) shift. */
static uint16_t asr16(uint16_t v, unsigned n)
{
    int16_t s = (int16_t)v;

    return s >= 0 ? (uint16_t)(s >> n) : (uint16_t)~((uint16_t)(~s) >> n);
}

/* Word operand sign-extended to a 32-bit delta. */
static uint32_t sx16(uint16_t v)
{
    return (uint32_t)(int32_t)(int16_t)v;
}

/* cmp2.w (ea),Dn: true when v lies outside the signed bounds {lo,hi} at ea. */
static int outside(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea), hi = (int16_t)rd16(m, ea + 2u);

    return (int16_t)v < lo || (int16_t)v > hi;
}

/* movem.w (a7)+,Dn restore: the word is sign-extended to the whole 32-bit
 * data register (verified: the capture leaves D0 = 0x00000140, not 0x00610140). */
static uint32_t sext_w(uint32_t v)
{
    return (uint32_t)(int32_t)(int16_t)(uint16_t)v;
}

/* 0x0BD516: gate for 0x0BD546. True when the map cell byte addressed through
 * A5+0x994 has the bit selected by the D0 bit-field offset set.
 * 0x0BD538 is `bftst (a0){D0:1}`: the ext word 0x0801 selects the REGISTER
 * offset form (bit 11), offset register D0 (bits 14-12 = 0), width 1. The 68020
 * core takes D0 as a bit index counted from the MSB of the byte at A0: it
 * fetches A0 + (D0>>3) and tests bit (D0&7) there -- not D0 mod 8 or mod 32
 * (the capture has D0 = 0x54 and the tested bit is at A0+10, bit 4). */
static int s_bd516(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0, d1, a0, off;
    int bit;

    d0 = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x0998u))); /* 0x0BD516 */
    d0 = set_word(d0, asr16((uint16_t)d0, 2u));          /* 0x0BD51A */
    if ((uint16_t)d0 >= rd16(m, a5 + 0x099Cu)) {         /* 0x0BD51C bcc */
        r->d[0] = 0u;                                    /* 0x0BD542 moveq #0,d0 */
        return 0;
    }
    d1 = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x099Au))); /* 0x0BD522 */
    d1 = set_word(d1, asr16((uint16_t)d1, 1u));          /* 0x0BD526 */
    if ((uint16_t)d1 >= rd16(m, a5 + 0x099Eu)) {         /* 0x0BD528 bcc */
        r->d[0] = 0u;                                    /* 0x0BD542 moveq #0,d0 */
        return 0;
    }
    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;       /* 0x0BD52E ext.l d0 */
    r->d[0] = d0;
    a0 = rd32(m, a5 + 0x0994u);                          /* 0x0BD530 */
    a0 += (uint32_t)sx16(rd16(m, a0 + sx16((uint16_t)d1) * 2)); /* 0x0BD534 adda.w */
    off = d0;                                            /* 0x0BD538 bftst (a0){D0:1} */
    bit = (int)((rd8(m, a0 + (off >> 3)) >> (7u - (off & 7u))) & 1u);
    r->d[0] = set_word(d0, bit ? 0xFFFFu : 0x0000u);     /* 0x0BD53C sne + ext.w d0 */
    r->d[1] = d1;
    r->a[0] = a0;
    return bit;
}

/* 0x0BD546: 0/1/2 probe of the object list at 0x41B81C -- 1 when the probe
 * lies in the record's +0x34/+0x3C box, 2 in its +0x24/+0x2C box, 0 when the
 * scan runs out. A0 ends at the record that matched (or the last one read).
 * Returns the D0 verdict; the ROM's caller branches on the *flags* this leaves
 * (0x14F584 ble: only the two moveq hit paths set N=0,Z=0). */
static int s_bd546(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0], d1 = r->d[1];           /* 0x0BD546 movem.w d0-d1,-(a7) */
    uint32_t d2, a1, a0;
    int gate = s_bd516(m, r);                      /* 0x0BD54A bsr.b $bd516 */

    /* 0x0BD54C movem.w (a7)+,d0-d1: only the low words come back, sign-extended.
     * The condition codes are still those of 0x0BD53E (ext.w), so the caller's
     * 0x14F584 ble is taken (N=1) even though D0 is positive again -- that is
     * why a gated probe stores 0 into A4+0xC6 and only the 0x0BD5A2/0x0BD59E
     * moveq hit paths store A0. */
    r->d[0] = sext_w(d0);
    r->d[1] = sext_w(d1);
    if (gate != 0) {                               /* 0x0BD550 bne $bd59c */
        r->a[7] += 4u;                             /* 0x0BD59C rts */
        return 0;
    }
    if ((int16_t)rd16(m, 0x0041B818u) < 0) {       /* 0x0BD552 tst.w / bmi */
        r->d[0] = 0u;                              /* 0x0BD59A moveq #$0,d0 */
        r->a[7] += 4u;
        return 0;
    }

    d2 = set_word(r->d[2], rd16(m, 0x0041B818u));  /* 0x0BD55E */
    a1 = 0x0041B81Cu;                              /* 0x0BD564 */
    for (;;) {
        a0 = rd32(m, a1);                          /* 0x0BD56A movea.l (a1)+,a0 */
        a1 += 4u;
        if (!outside(m, a0 + 0x0034u, (uint16_t)d0)) {         /* 0x0BD56C bcs */
            if (!outside(m, a0 + 0x003Cu, (uint16_t)d1)) {     /* 0x0BD574 bcc */
                r->d[0] = 1u;                      /* 0x0BD5A2 moveq #$1,d0 */
                r->a[0] = a0;
                r->a[7] += 4u;                     /* 0x0BD5A4 rts */
                return 1;                          /* N=0,Z=0 -> the caller stores A0 */
            }
        }
        if (rd32(m, a0 + 0x0024u) != 0u &&                     /* 0x0BD57C tst.l */
            !outside(m, a0 + 0x0024u, (uint16_t)d0) &&         /* 0x0BD582 bcs */
            !outside(m, a0 + 0x002Cu, (uint16_t)d1)) {         /* 0x0BD58A bcc */
            r->d[0] = 2u;                          /* 0x0BD59E moveq #$2,d0 */
            r->a[0] = a0;
            r->a[7] += 4u;                         /* 0x0BD5A4 rts */
            return 2;                              /* N=0,Z=0 -> the caller stores A0 */
        }
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 - 1u));      /* 0x0BD592 dbra */
        if ((uint16_t)d2 == 0xFFFFu)
            break;
    }
    r->d[0] = 0u;                                  /* 0x0BD59A moveq #$0,d0 */
    r->a[0] = a0;
    r->a[7] += 4u;                                 /* 0x0BD5A4 rts */
    return 0;
}

/* 0x0BD9F2: probe the map/object world at (D0.w,D1.w) -- index the strip
 * table at A5+0x988, walk that strip's row list for the bucket covering D1.w,
 * then scan the D3+1 records at 0x41B81C (the D3 != 0 arm, since D3 starts as
 * 0xFFFF) and keep the last box whose {cmp2} bounds and edges contain the
 * probe; returns the found key word in D0.w and its record address in A0.
 * Off the map: D0.w = 0x7FFF (0x0BD9BC `move.w #$7fff,d0`), A0 = 0x0BD5AE.
 * Only D0/D1/A0 change; D2-D4/A1/A2 are saved by the movem.
 * (Translated here rather than reusing Ea_0BD9F2 in src: that draft carries
 * 0x8000 as the off-map sentinel, while the ROM stores 0x7FFF.) */
static void s_bd9f2(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp0 = r->a[7];          /* entry SP: the return address */
    const uint32_t sp = sp0 - 20u;         /* 0x0BD9F2 movem.l d2-d4/a1-a2 */
    const uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint32_t d2, d3, d4, a0, a1, a2, row, ea;
    int in_map = 1;

    r->a[7] = sp;
    wr32(m, sp + 0x00u, r->d[2]);
    wr32(m, sp + 0x04u, r->d[3]);
    wr32(m, sp + 0x08u, r->d[4]);
    wr32(m, sp + 0x0Cu, r->a[1]);
    wr32(m, sp + 0x10u, r->a[2]);

    d3 = 0xFFFFu;                          /* 0x0BD9F6 moveq #$ff,d3 */
    d2 = (uint16_t)d0;                     /* 0x0BD9F8 move.w d0,d2 */

    /* 0x0BD9FA..0x0BDA06: row = (D1.w - A5+0x99A).w asr 1, reject if past rows */
    d4 = (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x099Au));
    d4 = asr16((uint16_t)d4, 1u);                        /* 0x0BDA00 */
    if ((uint16_t)d4 >= rd16(m, a5 + 0x099Eu))           /* 0x0BDA02 bcc */
        in_map = 0;
    /* 0x0BDA08..0x0BDA14: column = (D0.w - A5+0x998).w asr 2, reject if past */
    if (in_map) {
        d4 = (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x0998u));
        d4 = asr16((uint16_t)d4, 2u);                    /* 0x0BDA0E */
        if ((uint16_t)d4 >= rd16(m, a5 + 0x099Cu))       /* 0x0BDA10 bcc */
            in_map = 0;
    }

    if (in_map) {
        /* 0x0BDA16..0x0BDA24: A0 = row-list base of the strip at A5+0x988 */
        a0 = rd32(m, a5 + 0x0988u);
        row = rd16(m, a0 + sx16((uint16_t)d4) * 2u);     /* 0x0BDA1A */
        d4 = (uint16_t)(0u - row);                       /* 0x0BDA1E neg.w d4 */
        ea = a0 + sx16((uint16_t)d4) * 2u - 2u;          /* 0x0BDA20 -$2(a0,d4.w*2) */
        a0 += sx16(rd16(m, ea));                         /* adda.w, sign-extended */
        a0 -= 4u;                                        /* 0x0BDA24 subq.w #4,a0 */
        /* 0x0BDA26..0x0BDA2A: first bucket whose top word is >= D1.w */
        do {
            a0 += 4u;                                    /* 0x0BDA26 addq.w #4 */
        } while ((int16_t)d1 > (int16_t)rd16(m, a0));    /* 0x0BDA28 bgt */
        d0 = (d0 & 0xFFFF0000u) | rd16(m, a0);           /* 0x0BDA2C move.w (a0)+ */
        a0 += 2u;
        a0 += sx16(rd16(m, a0));                         /* 0x0BDA2E adda.w (a0),a0 */
    } else {
        /* 0x0BD9BC..0x0BD9C6: off the map -> the sentinel record */
        d0 = (d0 & 0xFFFF0000u) | 0x7FFFu;               /* move.w #$7fff,d0 */
        a0 = 0x000BD5AEu;                                /* movea.l #$bd5ae,a0 */
    }

    /* 0x0BDA30..0x0BDA38: A2 = the object list; D3.w = 0xFFFF picks the
     * 0x0BDA8E arm (the 0x0BDA3A arm is unreachable from this entry). */
    a2 = 0x0041B81Cu;
    d3 = rd16(m, 0x0041B818u);                           /* 0x0BDA8E */
    if ((int16_t)d3 >= 0) {                              /* 0x0BDA94 bmi -> rts */
        for (;;) {
            a1 = rd32(m, a2);                            /* 0x0BDA96 movea.l (a2)+,a1 */
            a2 += 4u;
            if (rd32(m, a1 + 0x0024u) != 0u) {                       /* 0x0BDA98 */
                if (!outside(m, a1 + 0x0024u, (uint16_t)d2)) {       /* 0x0BDA9E bcs */
                    row = rd16(m, a1 + 0x002Cu);
                    if ((int16_t)d0 > (int16_t)row &&                /* 0x0BDAA6 ble */
                        (int16_t)d1 <= (int16_t)row) {               /* 0x0BDAB0 bgt */
                        d0 = (d0 & 0xFFFF0000u) | row;               /* 0x0BDAB2 */
                        a0 = a1 + 0x0024u;                           /* 0x0BDAB6 */
                    }
                }
            }
            if (!outside(m, a1 + 0x0034u, (uint16_t)d2)) {           /* 0x0BDABA bcs */
                row = rd16(m, a1 + 0x003Cu);
                if ((int16_t)d0 > (int16_t)row &&                    /* 0x0BDAC2 ble */
                    (int16_t)d1 <= (int16_t)row) {                   /* 0x0BDAC8 bgt */
                    d0 = (d0 & 0xFFFF0000u) | row;                   /* 0x0BDACE */
                    a0 = a1 + 0x0034u;                               /* 0x0BDAD2 */
                }
            }
            if ((uint16_t)d3 == 0u)                              /* 0x0BDAD6 dbra */
                break;
            d3 = (d3 - 1u) & 0xFFFFu;
        }
    }

    /* 0x0BDADA / 0x0BDA88: movem.l (a7)+,d2-d4/a1-a2 ; rts */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->d[2] = rd32(m, sp + 0x00u);
    r->d[3] = rd32(m, sp + 0x04u);
    r->d[4] = rd32(m, sp + 0x08u);
    r->a[1] = rd32(m, sp + 0x0Cu);
    r->a[2] = rd32(m, sp + 0x10u);
    r->a[7] = sp0 + 4u;
}

/* 0x14F550: record the floor cell under the object at A4+0x46/0x4A into
 * A4+0xBC..0xC4 and store the covering prop record in A4+0xC6 (0 when none).
 * The two pushed words are never read; the caller drops them. */
static void s_14f550(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1, a0;
    int hit;

    d0 = set_word(r->d[0], rd16(m, a4 + 0x0046u));  /* 0x14F554 */
    d1 = set_word(r->d[1], rd16(m, a4 + 0x004Au));  /* 0x14F550 */
    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x14F55Eu);                     /* 0x14F558 jsr $bd9f2.l */
    s_bd9f2(m, r);

    d0 = r->d[0];
    a0 = r->a[0];
    wr16(m, a4 + 0x00BCu, (uint16_t)d0);            /* 0x14F55E */
    wr16(m, a4 + 0x00BEu, rd16(m, a0 + 0x0000u));   /* 0x14F562 */
    wr16(m, a4 + 0x00C0u, rd16(m, a0 + 0x0002u));   /* 0x14F566 */
    wr16(m, a4 + 0x00C2u, rd16(m, a0 + 0x0004u));   /* 0x14F56C */
    wr16(m, a4 + 0x00C4u, rd16(m, a0 + 0x0006u));   /* 0x14F572 */

    d1 = set_word(r->d[1], (uint16_t)d0);           /* 0x14F578 move.w d0,d1 */
    d0 = set_word(r->d[0], rd16(m, a4 + 0x0046u));  /* 0x14F57A */
    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x14F584u);                     /* 0x14F57E jsr $bd546.l */
    hit = s_bd546(m, r);
    if (hit != 0)                                   /* 0x14F584 ble (N=0,Z=0 only on a hit) */
        wr32(m, a4 + 0x00C6u, r->a[0]);             /* 0x14F588 move.l a0,$c6(a4) */
    else
        wr32(m, a4 + 0x00C6u, 0u);                  /* 0x14F58E */

    r->a[7] += 4u;                                  /* 0x14F596 rts */
}

int Ea_159662(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x0020u, r->a[0]);                 /* 0x159662 move.l a0,$20(a4) */
    wr16(m, a4 + 0x0044u, 0u);                      /* 0x159666 clr.w $44(a4) */
    /* 0x15966A bra.w $15975c */

    wr16(m, a4 + 0x00D6u, rd16(m, r->a[5] + 0x1BC6u)); /* 0x15975C move.w $1bc6(a5),$d6(a4) */
    wr32(m, a4 + 0x0064u, 0u);                      /* 0x159762 clr.l $64(a4) */
    wr32(m, a4 + 0x0068u, 0u);                      /* 0x159766 clr.l $68(a4) */
    wr32(m, a4 + 0x0090u, 0x00003100u);             /* 0x15976A move.l #$3100,$90(a4) */

    push_word(m, r, rd16(m, a4 + 0x004Au));         /* 0x159772 move.w $4a(a4),-(a7) */
    push_word(m, r, rd16(m, a4 + 0x0046u));         /* 0x159776 move.w $46(a4),-(a7) */
    push_long(m, r, 0x159780u);                     /* 0x15977A jsr $14f550.l */
    s_14f550(m, r);
    r->a[7] += 4u;                                  /* 0x159780 addq.w #$4,a7 */
    r->a[7] += 4u;                                  /* 0x159782 rts */
    return 0;
}
