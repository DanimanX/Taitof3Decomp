/* ROM 0x16B9C2: one tick of the actor's "ride the elevator / walk to it"
 * state machine. It first runs the grab/step sub-states selected by the bit
 * flags in the A4+0x5E bit field, then dispatches on the script pointer at
 * A4+0x1C (0x16C38A = walk, 0x16C56E = grab) and, through the terrain/object
 * probes 0x0BD620 / 0x0BD5B6 / 0x0BD546, aligns the actor with a floor edge
 * and arms the next 0x16C268 / 0x16C28C / 0x16C38A script. */
#include "ea_auto.h"

/* Set when a callee reached from a helper could not finish: the entry then reports the bail. */
static int ea_callee_bailed;

/* bftst/bfset/bfclr on a memory bit field: bit 0 is the MSB of the first
 * byte, the offset's high bits select the byte. */
static int bf_tst(const f3mem_t *m, uint32_t base, uint32_t ofs)
{
    return (rd8(m, base + (ofs >> 3)) >> (7u - (ofs & 7u))) & 1u;
}

static void bf_set(const f3mem_t *m, uint32_t base, uint32_t ofs)
{
    uint32_t a = base + (ofs >> 3);

    wr8(m, a, (uint8_t)(rd8(m, a) | (0x80u >> (ofs & 7u))));
}

static void bf_clr(const f3mem_t *m, uint32_t base, uint32_t ofs)
{
    uint32_t a = base + (ofs >> 3);

    wr8(m, a, (uint8_t)(rd8(m, a) & ~(0x80u >> (ofs & 7u))));
}

/* cmp2.w (ea),Dn: C set when v is outside the signed pair {lo,hi}. */
static int cmp2_out(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea), hi = (int16_t)rd16(m, ea + 2u);
    int16_t s = (int16_t)v;

    return (lo <= hi) ? !(s >= lo && s <= hi) : !(s > hi || s < lo);
}

/* 0x003706-style asr.w of a 16-bit word. */
static uint16_t asr_w(uint16_t v, unsigned n)
{
    int16_t s = (int16_t)v;

    return (uint16_t)(s >> n);
}

/* ---- 0x0BD620 / 0x0BD5B6 / 0x0BD642: floor-row walk -------------------
 * Each takes the probe point in D0.w/D1.w, returns the row's box word in
 * D0.w and the row address in A0; off the map D0.w = 0x7FFF (0x0BD5B6:
 * 0x8000) and A0 = 0x0BD5AE. D2 is pushed and restored. */
static void h_BD620(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w, d2w;
    uint32_t a0;

    push_word(m, r, (uint16_t)r->d[2]);           /* 0x0BD620 move.w d2,-(a7) */
    /* 0x0BD622 sub.w $99a(a5),d0 ; asr.w #1,d0 ; cmp.w $99e(a5),d0 ; bcc */
    d0w = asr_w((uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x099Au)), 1);
    if (d0w >= rd16(m, a5 + 0x099Eu))
        goto off;
    /* 0x0BD62E move.w d1,d2 ; sub.w $998(a5),d2 ; asr.w #2,d2 ;
     * cmp.w $99c(a5),d2 ; bcc */
    d2w = asr_w((uint16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x0998u)), 2);
    if (d2w >= rd16(m, a5 + 0x099Cu))
        goto off;
    a0 = rd32(m, a5 + 0x0990u);                   /* 0x0BD63C movea.l $990(a5),a0 */
    goto walk;

off:
    r->d[0] = set_word(r->d[0], 0x7FFFu);         /* 0x0BD67C move.w #$7fff,d0 */
    r->a[0] = 0x000BD5AEu;                        /* 0x0BD680 movea.l #$bd5ae,a0 */
    goto ret;

walk:
    /* 0x0BD662 move.w (a0,d0.w*2),d0 ; 0x0BD666 neg.w d0 ;
     * 0x0BD668 adda.w -2(a0,d0.w*2),a0 */
    d0w = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d0w * 2u);
    d0w = (uint16_t)(0u - d0w);
    a0 += (uint32_t)(int32_t)(int16_t)
          rd16(m, a0 - 2u + (uint32_t)(int32_t)(int16_t)d0w * 2u);
    /* 0x0BD66C subq.w #4,a0 ; 0x0BD66E addq.w #4,a0 ;
     * 0x0BD670 cmp.w (a0),d1 ; 0x0BD672 bgt $bd66e */
    while ((int16_t)r->d[1] > (int16_t)rd16(m, a0))
        a0 += 4u;
    /* 0x0BD674 move.w (a0)+,d0 ; 0x0BD676 adda.w (a0),a0 */
    d0w = rd16(m, a0);
    a0 += 2u;
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0);
    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = a0;

ret:
    r->d[2] = set_word(r->d[2], rd16(m, r->a[7])); /* 0x0BD678 move.w (a7)+,d2 */
    r->a[7] += 2u;
    r->a[7] += 4u;                                 /* 0x0BD67A rts */
}

static void h_BD642(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w, d2w;
    uint32_t a0;

    push_word(m, r, (uint16_t)r->d[2]);           /* 0x0BD642 move.w d2,-(a7) */
    /* 0x0BD644 sub.w $998(a5),d0 ; asr.w #2,d0 ; cmp.w $99c(a5),d0 ; bcc */
    d0w = asr_w((uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x0998u)), 2);
    if (d0w >= rd16(m, a5 + 0x099Cu))
        goto off;
    /* 0x0BD650 move.w d1,d2 ; sub.w $99a(a5),d2 ; asr.w #1,d2 ;
     * cmp.w $99e(a5),d2 ; bcc */
    d2w = asr_w((uint16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x099Au)), 1);
    if (d2w >= rd16(m, a5 + 0x099Eu))
        goto off;
    a0 = rd32(m, a5 + 0x0988u);                   /* 0x0BD65E movea.l $988(a5),a0 */
    /* falls into the shared walk tail */
    /* 0x0BD662/0x0BD666/0x0BD668 */
    d0w = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d0w * 2u);
    d0w = (uint16_t)(0u - d0w);
    a0 += (uint32_t)(int32_t)(int16_t)
          rd16(m, a0 - 2u + (uint32_t)(int32_t)(int16_t)d0w * 2u);
    while ((int16_t)r->d[1] > (int16_t)rd16(m, a0))   /* 0x0BD670/0x0BD672 */
        a0 += 4u;
    d0w = rd16(m, a0);                             /* 0x0BD674 move.w (a0)+,d0 */
    a0 += 2u;
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0);  /* 0x0BD676 */
    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = a0;
    goto ret;

off:
    r->d[0] = set_word(r->d[0], 0x7FFFu);         /* 0x0BD67C */
    r->a[0] = 0x000BD5AEu;                        /* 0x0BD680 */

ret:
    r->d[2] = set_word(r->d[2], rd16(m, r->a[7])); /* 0x0BD686 move.w (a7)+,d2 */
    r->a[7] += 2u;
    r->a[7] += 4u;                                 /* 0x0BD688 rts */
}

static void h_BD5B6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w, d2w;
    uint32_t a0;

    push_word(m, r, (uint16_t)r->d[2]);           /* 0x0BD5B6 move.w d2,-(a7) */
    /* 0x0BD5B8 sub.w $99a(a5),d0 ; asr.w #1,d0 ; cmp.w $99e(a5),d0 ; bcc */
    d0w = asr_w((uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x099Au)), 1);
    if (d0w >= rd16(m, a5 + 0x099Eu))
        goto off;
    /* 0x0BD5C4 move.w d1,d2 ; sub.w $998(a5),d2 ; asr.w #2,d2 ;
     * cmp.w $99c(a5),d2 ; bcc */
    d2w = asr_w((uint16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x0998u)), 2);
    if (d2w >= rd16(m, a5 + 0x099Cu))
        goto off;
    a0 = rd32(m, a5 + 0x098Cu);                   /* 0x0BD5D2 movea.l $98c(a5),a0 */
    /* falls into the walk tail */
    d0w = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d0w * 2u); /* 0x0BD5F8 */
    d0w = (uint16_t)(0u - d0w);                   /* 0x0BD5FC neg.w d0 */
    a0 += (uint32_t)(int32_t)(int16_t)            /* 0x0BD5FE adda.w -2(a0,d0.w*2) */
          rd16(m, a0 - 2u + (uint32_t)(int32_t)(int16_t)d0w * 2u);
    /* 0x0BD606 cmp.w (a0),d1 ; 0x0BD608 blt $bd604 */
    while ((int16_t)r->d[1] < (int16_t)rd16(m, a0))
        a0 += 4u;
    d0w = rd16(m, a0);                            /* 0x0BD60A move.w (a0)+,d0 */
    a0 += 2u;
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0); /* 0x0BD60C */
    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = a0;
    goto ret;

off:
    r->d[0] = set_word(r->d[0], 0x8000u);         /* 0x0BD612 move.w #$8000,d0 */
    r->a[0] = 0x000BD5AEu;                        /* 0x0BD616 */

ret:
    r->d[2] = set_word(r->d[2], rd16(m, r->a[7])); /* 0x0BD60E move.w (a7)+,d2 */
    r->a[7] += 2u;
    r->a[7] += 4u;                                 /* 0x0BD610 rts */
}

/* ---- 0x0BD516 / 0x0BD546 ---------------------------------------------
 * 0x0BD516 tests the terrain bit for (D0.w,D1.w); 0x0BD546 keeps the
 * caller's D0 when that bit is solid, else scans the 0x41B81C object boxes
 * and returns 0 / 1 / 2 (A0 = the matching box). */
static int h_BD516(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t x, y;
    uint32_t a0;

    /* 0x0BD516 sub.w $998(a5),d0 ; asr.w #2,d0 ; cmp.w $99c(a5),d0 ; bcc */
    x = asr_w((uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x0998u)), 2);
    if (x >= rd16(m, a5 + 0x099Cu))
        return 0;                                  /* 0x0BD542 moveq #0,d0 */
    /* 0x0BD522 sub.w $99a(a5),d1 ; asr.w #1,d1 ; cmp.w $99e(a5),d1 ; bcc */
    y = asr_w((uint16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x099Au)), 1);
    if (y >= rd16(m, a5 + 0x099Eu))
        return 0;
    /* 0x0BD52E ext.l d0 ; 0x0BD530 movea.l $994(a5),a0 ;
     * 0x0BD534 adda.w (a0,d1.w*2),a0 ; 0x0BD538 bftst (a0){D0:1} */
    r->d[0] = set_word(r->d[0], x);
    a0 = rd32(m, a5 + 0x0994u);
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0 +
          (uint32_t)(int32_t)(int16_t)y * 2u);
    r->a[0] = a0;
    return bf_tst(m, a0, (uint32_t)(int32_t)(int16_t)x);
}

static int h_BD546(const f3mem_t *m, f3regs_t *r)
{
    uint32_t saved_d0 = r->d[0], saved_d1 = r->d[1];
    uint16_t d0w = (uint16_t)r->d[0], d1w = (uint16_t)r->d[1];
    uint16_t d2;
    uint32_t a1;
    int solid;

    /* 0x0BD546 movem.w d0-d1,-(a7) ; 0x0BD54A bsr $bd516 */
    push_word(m, r, d1w);
    push_word(m, r, d0w);
    push_long(m, r, 0x0BD54Cu);
    solid = h_BD516(m, r);
    /* 0x0BD54C movem.w (a7)+,d0-d1 — restores both, keeps the flags */
    r->d[0] = saved_d0;
    r->d[1] = saved_d1;
    r->a[7] += 4u;

    if (solid)                                     /* 0x0BD550 bne $bd59c */
        return (int16_t)d0w;
    /* 0x0BD552 tst.w $41b818 ; 0x0BD558 bmi $bd59a */
    if ((int16_t)rd16(m, 0x41B818u) < 0) {
        r->d[0] = 0u;                              /* 0x0BD59A moveq #0,d0 */
        return 0;
    }
    /* 0x0BD55E move.w $41b818,d2 ; 0x0BD564 lea $41b81c,a1 */
    d2 = rd16(m, 0x41B818u);
    a1 = 0x0041B81Cu;
    for (;;) {
        uint32_t a0 = rd32(m, a1);                 /* 0x0BD56A movea.l (a1)+,a0 */

        a1 += 4u;
        r->a[0] = a0;
        /* 0x0BD56C cmp2.w $34(a0),d0 ; 0x0BD572 bcs $bd57c ;
         * 0x0BD574 cmp2.w $3c(a0),d1 ; 0x0BD57A bcc $bd5a6 */
        if (!cmp2_out(m, a0 + 0x34u, d0w) &&
            !cmp2_out(m, a0 + 0x3Cu, d1w)) {
            r->d[0] = set_word(r->d[0], 1u);       /* 0x0BD5A6 moveq #1 */
            return 1;
        }
        /* 0x0BD57C tst.l $24(a0) ; beq $bd592 ;
         * cmp2.w $24(a0),d0 ; bcs $bd592 ;
         * cmp2.w $2c(a0),d1 ; bcc $bd59e */
        if (rd32(m, a0 + 0x24u) != 0u &&
            !cmp2_out(m, a0 + 0x24u, d0w) &&
            !cmp2_out(m, a0 + 0x2Cu, d1w)) {
            r->d[0] = set_word(r->d[0], 2u);       /* 0x0BD5A2 moveq #2 */
            return 2;
        }
        /* 0x0BD592 dbra d2,$bd56a */
        if (d2 == 0u) {
            r->d[0] = 0u;                          /* 0x0BD59A moveq #0,d0 */
            return 0;
        }
        d2 = (uint16_t)(d2 - 1u);
    }
}

/* ---- 0x004794: pick the structure entry nearest the actor ------------
 * Walks the 0x10-byte records at long(A5-0x866) for the one whose +4 word
 * (masked to 0xFFF0) matches A4+0x4A, then the neighbouring entries while
 * A4+0x46 stays within +-0x20 of their +2 word. A0 = the record, D0/D1 its
 * +2/+4 words, or A0 = 0. */
static void h_4794(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4];
    uint32_t saved_d2 = r->d[2], saved_d3 = r->d[3], saved_d4 = r->d[4];
    uint16_t d0, d1, d2, d3;
    uint32_t a0;

    /* 0x004794 movem.l d2-d4,-(a7) */
    push_long(m, r, saved_d4);
    push_long(m, r, saved_d3);
    push_long(m, r, saved_d2);

    d0 = rd16(m, a4 + 0x0046u);                    /* 0x004798 */
    d1 = rd16(m, a4 + 0x004Au);                    /* 0x00479C */
    d2 = (uint16_t)(d1 & 7u);                      /* 0x0047A0/0x0047A2 */
    if (d2 != 0u)                                  /* 0x0047A6 bne.w $4840 */
        goto ret0;
    d1 = (uint16_t)(d1 & 0xFFF0u);                 /* 0x0047AA andi.w #$fff0 */
    d2 = 0u;                                       /* 0x0047AE clr.w d2 */
    a0 = rd32(m, a5 - 0x0866u);                    /* 0x0047B0 movea.l -$866(a5),a0 */

    for (;;) {
        /* 0x0047B4 tst.w (a0) ; 0x0047B6 blt $47d6 */
        if ((int16_t)rd16(m, a0) >= 0) {
            /* 0x0047B8 move.w $4(a0),d3 ; andi.w #$fff0,d3 ;
             * 0x0047C0 cmp.w d3,d1 ; 0x0047C2 beq $47e6 ; 0x0047C4 blt $47d6 */
            d3 = (uint16_t)(rd16(m, a0 + 0x04u) & 0xFFF0u);
            if (d1 == d3)
                break;                             /* found */
            if ((int16_t)d1 > (int16_t)d3) {       /* bge: d1 >= d3 → step up */
                if ((int16_t)d2 < 0)               /* 0x0047C6 tst.w d2 ; blt */
                    goto ret0;
                d2 = 1u;                           /* 0x0047CC move.w #1,d2 */
                a0 += 0x10u;                       /* 0x0047D0 lea $10(a0),a0 */
                continue;                          /* 0x0047D4 bra $47b4 */
            }
        }
        /* 0x0047D6 tst.w d2 ; 0x0047D8 bgt.w $4840 */
        if ((int16_t)d2 > 0)
            goto ret0;
        d2 = 0xFFFFu;                              /* 0x0047DC move.w #$ffff,d2 */
        a0 -= 0x10u;                               /* 0x0047E0 lea -$10(a0),a0 */
    }

    /* 0x0047E6 move.w #$1,d2 */
    d2 = 1u;
    for (;;) {
        /* 0x0047EA move.w d0,d3 ; sub.w $2(a0),d3 ;
         * 0x0047F0 cmp2.w $5e(pc),d3 ; 0x0047F8 bcc $481e */
        d3 = (uint16_t)(d0 - rd16(m, a0 + 0x0002u));
        if (!cmp2_out(m, 0x4852u, d3))
            goto found_in_range;
        /* 0x0047FA move.w #$10,d3 ; 0x0047FE tst.w d2 ; 0x004800 bgt $4804 ;
         * 0x004802 neg.w d3 */
        d3 = 0x0010u;
        if ((int16_t)d2 <= 0)
            d3 = (uint16_t)(0u - d3);
        a0 += (uint32_t)(int32_t)(int16_t)d3;      /* 0x004804 adda.w d3,a0 */
        /* 0x004806 tst.w (a0) ; 0x004808 blt $481c */
        if ((int16_t)rd16(m, a0) >= 0) {
            /* 0x00480A move.w d1,d4 ; andi.w #$fff0,d4 ;
             * 0x004810 move.w $4(a0),d3 ; andi.w #$fff0,d3 ;
             * 0x004818 sub.w d3,d4 ; 0x00481A beq $47ea */
            uint16_t d4 = (uint16_t)(d1 & 0xFFF0u);

            d3 = (uint16_t)(rd16(m, a0 + 0x0004u) & 0xFFF0u);
            if ((uint16_t)(d4 - d3) == 0u)
                continue;
        }
        /* 0x00481C suba.w d3,a0 */
        a0 -= (uint32_t)(int32_t)(int16_t)d3;
        break;
    }

found_in_range:
    /* 0x00481E moveq #$0,d0 ; 0x004820 move.w $e(a0),d0 ;
     * 0x004824 bftst -$84e(a5){D0:1} ; 0x00482A beq $4840 */
    d0 = rd16(m, a0 + 0x000Eu);
    if (!bf_tst(m, a5 - 0x084Eu, (uint32_t)d0))
        goto ret0;
    /* 0x00482C move.w $2(a0),d0 ; 0x004830 move.w $4(a0),d1 ;
     * 0x004834 move.w $a(a0),$5c(a4) */
    r->d[0] = set_word(r->d[0], rd16(m, a0 + 0x0002u));
    r->d[1] = set_word(r->d[1], rd16(m, a0 + 0x0004u));
    wr16(m, a4 + 0x005Cu, rd16(m, a0 + 0x000Au));
    r->a[0] = a0;
    goto out;

ret0:
    /* 0x004840 move.w $46(a4),d0 ; 0x004844 move.w $4a(a4),d1 ;
     * 0x004848 movea.w #$0,a0 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0046u));
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x004Au));
    r->a[0] = 0u;

out:
    /* 0x00484C / 0x004850 movem.l (a7)+,d2-d4 ; rts */
    r->d[2] = rd32(m, r->a[7]);
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->d[4] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;
}

/* ---- 0x005986: does 0x00471A pick the actor's own column? ------------ */
static void h_5986(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    push_long(m, r, 0x00598Au);
    Ea_00471A(m, r);                               /* 0x005986 jsr $471a.w */
    /* 0x00598A cmp.w $46(a4),d0 ; 0x00598E sgt.b d0 ; 0x005990 andi.w #$1,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) |
              (((int16_t)r->d[0] > (int16_t)rd16(m, a4 + 0x0046u)) ? 0xFFu : 0x00u);
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 1u));
    /* 0x005994 move.w $ac(a4),d1 ; 0x005998 eor.w d1,d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x00ACu));
    r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] ^ r->d[1]) & 0xFFFFu));
    r->a[7] += 4u;                                 /* 0x00599A rts */
}

/* ---- 0x005924: pick the player state and probe the floor next to it ---
 * D7 = 4 here (the 0x5928 entry uses 0x20). The mismatched movem at
 * 0x592E/0x5980 leaves D1 = the 0x00471A D0 and D2 = its D1. */
static void h_5924(const f3mem_t *m, f3regs_t *r, uint16_t scan)
{
    uint32_t a4 = r->a[4];
    uint16_t d1w, d2w, d3w;
    uint32_t mid_d0, mid_d1;

    r->d[7] = set_word(r->d[7], scan);             /* 0x005924 moveq #$4,d7 */
    push_long(m, r, 0x0000592Eu);
    Ea_00471A(m, r);                               /* 0x00592A jsr $471a.w */

    /* 0x00592E movem.l d0-d1,-(a7) — highest register first */
    mid_d0 = r->d[0];
    mid_d1 = r->d[1];
    push_long(m, r, mid_d1);
    push_long(m, r, mid_d0);

    /* 0x005932 sub.w $4a(a4),d1 ; 0x005936 tst.w d1 ; 0x005938 bge ;
     * 0x00593A neg.w d1 */
    d1w = (uint16_t)((uint16_t)r->d[1] - rd16(m, a4 + 0x004Au));
    if ((int16_t)d1w < 0)
        d1w = (uint16_t)(0u - d1w);
    r->d[1] = set_word(r->d[1], d1w);

    /* 0x00593C cmp.w d7,d1 ; 0x00593E bls $5944 */
    if ((uint16_t)d1w > scan) {
        r->d[0] = 0xFFFFFFFFu;                     /* 0x005940 moveq #$ff,d0 */
        goto out;
    }
    /* 0x005944 move.w d0,d2 ; 0x005946 move.w $4a(a4),d3 ; 0x00594A subi.w #$10,d3 */
    d2w = (uint16_t)r->d[0];
    r->d[2] = set_word(r->d[2], d2w);
    d3w = (uint16_t)(rd16(m, a4 + 0x004Au) - 0x10u);
    r->d[3] = set_word(r->d[3], d3w);

    /* 0x00594E cmp.w $46(a4),d2 ; 0x005952 blt $5968 */
    if ((int16_t)d2w >= (int16_t)rd16(m, a4 + 0x0046u)) {
        /* 0x005954 move.w d3,d0 ; 0x005956 move.w $46(a4),d1 ;
         * 0x00595A jsr $bd620 ; 0x005960 cmp.w d2,d0 ; 0x005962 bgt $597c */
        r->d[0] = set_word(r->d[0], d3w);
        r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x0046u));
        push_long(m, r, 0x005960u);
        h_BD620(m, r);
        if (!((int16_t)r->d[0] > (int16_t)d2w)) {
            r->d[0] = 0xFFFFFFFFu;                 /* 0x005964 moveq #$ff,d0 */
            goto out;
        }
    } else {
        /* 0x005968 move.w d3,d0 ; 0x00596A move.w $46(a4),d1 ;
         * 0x00596E jsr $bd5b6 ; 0x005974 cmp.w d2,d0 ; 0x005976 blt $597c */
        r->d[0] = set_word(r->d[0], d3w);
        r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x0046u));
        push_long(m, r, 0x005974u);
        h_BD5B6(m, r);
        if (!((int16_t)r->d[0] < (int16_t)d2w)) {
            r->d[0] = 0xFFFFFFFFu;                 /* 0x005978 moveq #$ff,d0 */
            goto out;
        }
    }
    /* 0x00597C bsr.w $5986 */
    push_long(m, r, 0x005980u);
    h_5986(m, r);

out:
    /* 0x005980 movem.l (a7)+,d1-d2 : D1 = saved D0, D2 = saved D1 */
    r->d[1] = rd32(m, r->a[7]);
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                 /* 0x005984 rts */
}

/* ---- 0x005C16: reroll the seed and latch the actor's column ---------- */
static void h_5C16(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4];

    push_long(m, r, 0x005C1Au);
    Ea_001338(m, r);                               /* 0x005C16 jsr $1338.w */
    wr16(m, a4 + 0x00EEu, rd16(m, a5 - 0x785Eu));  /* 0x005C1A */
    r->a[7] += 4u;                                 /* 0x005C20 rts */
}

/* ---- 0x16AFE8 / 0x16AFFA: the A5+0x4E02 grab counter ------------------ */
static void h_16AFFA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4];

    /* 0x16AFFA bftst $5e(a4){11:1} ; 0x16B000 beq $16b00c */
    if (bf_tst(m, a4 + 0x5Eu, 11u)) {
        bf_clr(m, a4 + 0x5Eu, 11u);                /* 0x16B002 */
        wr16(m, a5 + 0x4E02u, (uint16_t)(rd16(m, a5 + 0x4E02u) - 1u)); /* 0x16B008 */
    }
    r->a[7] += 4u;                                 /* 0x16B00C rts */
}

static void h_16AFE8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4];

    bf_set(m, a4 + 0x5Eu, 11u);                    /* 0x16AFE8 */
    wr16(m, a4 + 0x00F0u, 0xFFD4u);                /* 0x16AFEE */
    wr16(m, a5 + 0x4E02u, (uint16_t)(rd16(m, a5 + 0x4E02u) + 1u)); /* 0x16AFF4 */
    r->a[7] += 4u;                                 /* 0x16AFF8 rts */
}

/* ---- 0x16BB88: start the grab when the actor is close to a lifted box -- */
static void h_16BB88(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d0;

    /* 0x16BB88/0x16BB90 bftst $5e(a4){2:1} / {4:1} */
    if (bf_tst(m, a4 + 0x5Eu, 2u) || bf_tst(m, a4 + 0x5Eu, 4u))
        return;
    push_long(m, r, 0x16BB9Cu);
    h_5924(m, r, 4u);                              /* 0x16BB98 jsr $5924.w */
    /* 0x16BB9C tst.l a0 ; 0x16BB9E beq ; 0x16BBA0 tst.w d0 ; 0x16BBA2 bne */
    if (r->a[0] == 0u || (uint16_t)r->d[0] != 0u)
        return;
    /* 0x16BBA4 move.w $6a(a0),d0 ; 0x16BBA8 move.w $ac(a4),d1 ;
     * 0x16BBAC eor.w d0,d1 ; 0x16BBAE andi.w #$1,d1 ; 0x16BBB2 bne */
    d0 = rd16(m, r->a[0] + 0x006Au);
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x00ACu));
    r->d[1] = set_word(r->d[1], (uint16_t)((r->d[1] ^ r->d[0]) & 0xFFFFu));
    if ((r->d[1] & 1u) != 0u)
        return;
    /* 0x16BBB4 tst.w $38(a0) ; bne ; 0x16BBBA tst.w $3a(a0) ; bge ;
     * 0x16BBC0 tst.w $32(a0) ; ble */
    if (rd16(m, r->a[0] + 0x0038u) != 0u)
        return;
    if ((int16_t)rd16(m, r->a[0] + 0x003Au) >= 0)
        return;
    if ((int16_t)rd16(m, r->a[0] + 0x0032u) <= 0)
        return;
    /* 0x16BBC6 tst.w $ac(a4) ; beq $16bbd6 ; 0x16BBCC move.w $c2(a4),d0 ;
     * sub.w $46(a4),d0 ; bra $16bbde */
    if (rd16(m, a4 + 0x00ACu) != 0u)
        d0 = (uint16_t)(rd16(m, a4 + 0x00C2u) - rd16(m, a4 + 0x0046u));
    else
        d0 = (uint16_t)(rd16(m, a4 + 0x0046u) - rd16(m, a4 + 0x00C0u));
    r->d[0] = set_word(r->d[0], d0);
    /* 0x16BBDE cmpi.w #$40,d0 ; 0x16BBE2 ble */
    if ((int16_t)d0 <= 0x0040)
        return;
    /* 0x16BBE4 move.l #$16c56e,$1c(a4) ; lea $34(a4),a0 ;
     * move.l a0,$20(a4) ; jsr $5c16.w ; clr.w $44(a4) */
    wr32(m, a4 + 0x001Cu, 0x0016C56Eu);
    r->a[0] = a4 + 0x0034u;
    wr32(m, a4 + 0x0020u, r->a[0]);
    push_long(m, r, 0x16BBF8u);
    h_5C16(m, r);
    wr16(m, a4 + 0x0044u, 0u);
}

/* ---- 0x16BB16: snap onto the floor level next to the actor ------------ */
static void h_16BB16(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d0, d1;

    if (bf_tst(m, a4 + 0x5Eu, 2u) || bf_tst(m, a4 + 0x5Eu, 4u))
        return;
    /* 0x16BB26 tst.w $ac(a4) ; beq $16bb3a */
    if (rd16(m, a4 + 0x00ACu) != 0u) {
        /* 0x16BB2C move.w $c2(a4),d0 ; 0x16BB30 move.w d0,d1 ;
         * 0x16BB32 subq.w #$8,d1 ; 0x16BB34 sub.w $46(a4),d0 */
        d0 = rd16(m, a4 + 0x00C2u);
        d1 = (uint16_t)(d0 - 8u);
        d0 = (uint16_t)(d0 - rd16(m, a4 + 0x0046u));
    } else {
        /* 0x16BB3A move.w $c0(a4),d1 ; 0x16BB3E addq.w #$8,d1 ;
         * 0x16BB40 move.w $46(a4),d0 ; 0x16BB44 sub.w $c0(a4),d0 */
        d1 = (uint16_t)(rd16(m, a4 + 0x00C0u) + 8u);
        d0 = (uint16_t)(rd16(m, a4 + 0x0046u) - rd16(m, a4 + 0x00C0u));
    }
    /* 0x16BB48 cmpi.w #$8,d0 ; 0x16BB4C bgt */
    if ((int16_t)d0 > 8)
        return;
    /* 0x16BB4E move.w d1,$46(a4) ; copies ; 0x16BB74 movea.l #$16c38a,a3 */
    wr16(m, a4 + 0x0046u, d1);
    wr32(m, a4 + 0x00D4u, rd32(m, a4 + 0x000Cu));
    wr32(m, a4 + 0x00D8u, rd32(m, a4 + 0x0010u));
    wr32(m, a4 + 0x00DCu, rd32(m, a4 + 0x0014u));
    wr32(m, a4 + 0x00E0u, rd32(m, a4 + 0x0018u));
    r->a[0] = rd32(m, a4 + 0x0020u);               /* 0x16BB6A movea.l $20(a4),a0 */
    r->a[0] -= 4u;
    wr32(m, r->a[0], r->a[3]);                     /* 0x16BB6E move.l a3,-(a0) */
    wr32(m, a4 + 0x0020u, r->a[0]);
    r->a[3] = 0x0016C38Au;
    wr32(m, a4 + 0x001Cu, r->a[3]);
    push_long(m, r, 0x16BB7Eu);
    h_5C16(m, r);                                  /* 0x16BB7E jsr $5c16.w */
    wr16(m, a4 + 0x0044u, 0u);
}

/* ---- 0x16BD8A: latch the grabbed box -------------------------------- */
static void h_16BD8A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;
    uint16_t d0;

    a0 = rd32(m, a4 + 0x00C8u);                    /* 0x16BD8A movea.l $c8(a4),a0 */
    d0 = (uint16_t)(rd16(m, a0 + 0x000Cu) + 0x10u); /* 0x16BD8E/0x16BD92 */
    /* 0x16BD96 tst.w $ac(a4) ; beq $16bda4 ; 0x16BD9C cmp.w $46(a4),d0 ;
     * 0x16BDA0 bgt $16be02 */
    if (rd16(m, a4 + 0x00ACu) != 0u) {
        if ((int16_t)d0 > (int16_t)rd16(m, a4 + 0x0046u))
            return;
    } else {
        if ((int16_t)d0 < (int16_t)rd16(m, a4 + 0x0046u)) /* 0x16BDA8 blt */
            return;
    }
    /* 0x16BDAA move.w d0,$46(a4) ; 0x16BDAE move.w $c(a0),d0 ;
     * 0x16BDB2 move.w d0,$c0(a4) ; 0x16BDB6 addi.w #$20,d0 ;
     * 0x16BDBA move.w d0,$c2(a4) */
    wr16(m, a4 + 0x0046u, d0);
    d0 = rd16(m, a0 + 0x000Cu);
    wr16(m, a4 + 0x00C0u, d0);
    wr16(m, a4 + 0x00C2u, (uint16_t)(d0 + 0x20u));
    /* 0x16BDBE move.w #$ffff,$c6(a4) ; 0x16BDC4 move.w #$ffff,$c4(a4) ;
     * 0x16BDCA move.w #$1,$6(a0) */
    wr16(m, a4 + 0x00C6u, 0xFFFFu);
    wr16(m, a4 + 0x00C4u, 0xFFFFu);
    wr16(m, a0 + 0x0006u, 1u);
    /* 0x16BDD0 bfset {4:1} ; 0x16BDD6 bfclr {2:1} ;
     * 0x16BDDC bftst {11:1} ; 0x16BDE2 beq $16bdea */
    bf_set(m, a4 + 0x5Eu, 4u);
    bf_clr(m, a4 + 0x5Eu, 2u);
    if (bf_tst(m, a4 + 0x5Eu, 11u))
        wr16(m, a0 + 0x0006u, 0x000Bu);            /* 0x16BDE4 move.w #$b,$6(a0) */
    /* 0x16BDEA move.l #$16c28c,$1c(a4) ; lea $34(a4),a0 ;
     * move.l a0,$20(a4) ; jsr $5c16.w ; clr.w $44(a4) */
    wr32(m, a4 + 0x001Cu, 0x0016C28Cu);
    r->a[0] = a4 + 0x0034u;
    wr32(m, a4 + 0x0020u, r->a[0]);
    push_long(m, r, 0x16BDFAu);
    h_5C16(m, r);
    wr16(m, a4 + 0x0044u, 0u);
}

/* ---- 0x16BE04: release the grabbed box ------------------------------- */
static void h_16BE04(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d0;

    /* 0x16BE04 tst.w $ac(a4) ; beq $16be14 */
    if (rd16(m, a4 + 0x00ACu) != 0u)
        d0 = (uint16_t)(rd16(m, a4 + 0x0046u) - rd16(m, a4 + 0x00C0u));
    else
        d0 = (uint16_t)(rd16(m, a4 + 0x00C2u) - rd16(m, a4 + 0x0046u));
    r->d[0] = set_word(r->d[0], d0);
    /* 0x16BE1C cmpi.w #$8,d0 ; 0x16BE20 blt $16be30 */
    if ((int16_t)d0 < 8)
        return;
    /* 0x16BE22 bfclr {4:1} ; 0x16BE28 clr.l $c8(a4) ; 0x16BE2C bsr $16affa */
    bf_clr(m, a4 + 0x5Eu, 4u);
    wr32(m, a4 + 0x00C8u, 0u);
    push_long(m, r, 0x16BE30u);
    h_16AFFA(m, r);
}

/* ---- 0x16BBFE: look for a reachable floor and step to it ------------- */
static void h_16BBFE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4];
    uint16_t d0, d2, d3;

    /* 0x16BBFE tst.w $4e02(a5) ; 0x16BC02 bne.w $16bd88 */
    if (rd16(m, a5 + 0x4E02u) != 0u)
        return;

    if (rd16(m, a4 + 0x00ACu) != 0u) {
        /* ---- right-facing (0xc2 column) ---- */
        d0 = (uint16_t)(rd16(m, a4 + 0x00C2u) + 3u); /* 0x16BC0E/0x16BC12 */
        d2 = d0;                                   /* 0x16BC14 */
        r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0x004Au) - 3u));
        r->d[0] = set_word(r->d[0], d0);
        push_long(m, r, 0x16BC22u);
        h_BD642(m, r);                             /* 0x16BC1C jsr $bd642 */
        d3 = (uint16_t)r->d[0];                    /* 0x16BC22 move.w d0,d3 */
        r->d[3] = set_word(r->d[3], d3);
        /* 0x16BC24 sub.w $4a(a4),d0 ; 0x16BC28 cmpi.w #$2,d0 ; 0x16BC2C bgt */
        d0 = (uint16_t)((uint16_t)r->d[0] - rd16(m, a4 + 0x004Au));
        r->d[0] = set_word(r->d[0], d0);
        if ((int16_t)d0 > 2)
            return;
        /* 0x16BC30 move.w d3,d1 ; 0x16BC32 move.w d2,d0 ; jsr $bd546 ;
         * 0x16BC3A bge */
        r->d[1] = set_word(r->d[1], d3);
        r->d[0] = set_word(r->d[0], d2);
        push_long(m, r, 0x16BC3Au);
        h_BD546(m, r);
        if ((int16_t)r->d[0] >= 0)
            return;
        /* 0x16BC3E move.w $c2(a4),d0 ; addq.w #$3,d0 ; move.w d0,d2 ;
         * move.w $4a(a4),d1 ; jsr $bd8ce ; move.w d0,$ce(a4) */
        d0 = (uint16_t)(rd16(m, a4 + 0x00C2u) + 3u);
        d2 = d0;
        r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x004Au));
        r->d[0] = set_word(r->d[0], d0);
        push_long(m, r, 0x16BC50u);
        Ea_0BD8CE(m, r);                           /* 0x16BC4A jsr $bd8ce.l */
        wr16(m, a4 + 0x00CEu, (uint16_t)r->d[0]);
        /* 0x16BC54 move.w d0,d1 ; 0x16BC56 move.w d2,d0 ; jsr $bd546 ;
         * 0x16BC5E ble */
        r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);
        r->d[0] = set_word(r->d[0], d2);
        push_long(m, r, 0x16BC5Eu);
        h_BD546(m, r);
        if ((int16_t)r->d[0] <= 0)
            return;
        wr32(m, a4 + 0x00C8u, r->a[0]);            /* 0x16BC62 move.l a0,$c8(a4) */
        /* 0x16BC66 move.w $c2(a4),d0 ; addi.w #$23,d0 ; move.w $4a(a4),d1 ;
         * subq.w #$3,d1 ; jsr $bd546 ; 0x16BC7A bne */
        d0 = (uint16_t)(rd16(m, a4 + 0x00C2u) + 0x23u);
        r->d[0] = set_word(r->d[0], d0);
        r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0x004Au) - 3u));
        push_long(m, r, 0x16BC7Au);
        h_BD546(m, r);
        if ((uint16_t)r->d[0] != 0u)
            goto step;
        /* 0x16BC7C move.w $c2(a4),d0 ; addi.w #$23,d0 ;
         * move.w d0,$4e18(a5) ; move.w $4a(a4),d1 ; subq.w #$3,d1 ;
         * move.w $4a(a4),d1 ; jsr $bd642 */
        d0 = (uint16_t)(rd16(m, a4 + 0x00C2u) + 0x23u);
        wr16(m, a5 + 0x4E18u, d0);
        r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x004Au));
        r->d[0] = set_word(r->d[0], d0);
        push_long(m, r, 0x16BC98u);
        h_BD642(m, r);
        /* 0x16BC98 cmpi.w #$7fff,d0 ; 0x16BC9C beq $16bcb8 */
        if ((uint16_t)r->d[0] == 0x7FFFu)
            goto step;
        /* 0x16BC9E move.w $4e18(a5),d0 ; 0x16BCA2 cmp.w $2(a0),d0 ;
         * 0x16BCA6 bge $16bcb8 */
        d0 = rd16(m, a5 + 0x4E18u);
        r->d[0] = set_word(r->d[0], d0);
        if ((int16_t)d0 >= (int16_t)rd16(m, r->a[0] + 0x0002u))
            goto step;
        /* 0x16BCA8 move.w $2(a0),$c2(a4) ; 0x16BCAE move.w $6(a0),$c6(a4) */
        wr16(m, a4 + 0x00C2u, rd16(m, r->a[0] + 0x0002u));
        wr16(m, a4 + 0x00C6u, rd16(m, r->a[0] + 0x0006u));
        goto snap;
    }

    /* ---- left-facing (0xc0 column) ---- */
    d0 = (uint16_t)(rd16(m, a4 + 0x00C0u) - 3u);   /* 0x16BCC8/0x16BCCC */
    d2 = d0;
    r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0x004Au) - 3u));
    r->d[0] = set_word(r->d[0], d0);
    push_long(m, r, 0x16BCE0u);
    h_BD642(m, r);                                 /* 0x16BCDA jsr $bd642 */
    d3 = (uint16_t)r->d[0];                        /* 0x16BCE0 */
    r->d[3] = set_word(r->d[3], d3);
    /* 0x16BCE2 sub.w $4a(a4),d0 ; 0x16BCE6 cmpi.w #$2,d0 ; 0x16BCEA bgt */
    d0 = (uint16_t)((uint16_t)r->d[0] - rd16(m, a4 + 0x004Au));
    r->d[0] = set_word(r->d[0], d0);
    if ((int16_t)d0 > 2)
        return;
    /* 0x16BCEE move.w d3,d1 ; 0x16BCF0 move.w d2,d0 ; jsr $bd546 ; 0x16BCF8 bge */
    r->d[1] = set_word(r->d[1], d3);
    r->d[0] = set_word(r->d[0], d2);
    push_long(m, r, 0x16BCF8u);
    h_BD546(m, r);
    if ((int16_t)r->d[0] >= 0)
        return;
    /* 0x16BCFC move.w $c0(a4),d0 ; subq.w #$3,d0 ; move.w d0,d2 ;
     * move.w $4a(a4),d1 ; jsr $bd8ce ; move.w d0,$ce(a4) */
    d0 = (uint16_t)(rd16(m, a4 + 0x00C0u) - 3u);
    d2 = d0;
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x004Au));
    r->d[0] = set_word(r->d[0], d0);
    push_long(m, r, 0x16BD0Eu);
    Ea_0BD8CE(m, r);                               /* 0x16BD08 jsr $bd8ce.l */
    wr16(m, a4 + 0x00CEu, (uint16_t)r->d[0]);
    /* 0x16BD12 move.w d0,d1 ; 0x16BD14 move.w d2,d0 ; jsr $bd546 ; 0x16BD1C ble */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);
    r->d[0] = set_word(r->d[0], d2);
    push_long(m, r, 0x16BD1Cu);
    h_BD546(m, r);
    if ((int16_t)r->d[0] <= 0)
        return;
    wr32(m, a4 + 0x00C8u, r->a[0]);                /* 0x16BD20 move.l a0,$c8(a4) */
    /* 0x16BD24 move.w $c0(a4),d0 ; subi.w #$23,d0 ; move.w $4a(a4),d1 ;
     * subq.w #$3,d1 ; jsr $bd546 ; 0x16BD38 bne */
    d0 = (uint16_t)(rd16(m, a4 + 0x00C0u) - 0x23u);
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0x004Au) - 3u));
    push_long(m, r, 0x16BD38u);
    h_BD546(m, r);
    if ((uint16_t)r->d[0] != 0u)
        goto step;
    /* 0x16BD3A move.w $c0(a4),d0 ; subi.w #$23,d0 ; move.w d0,$4e18(a5) ;
     * move.w $4a(a4),d1 ; jsr $bd642 */
    d0 = (uint16_t)(rd16(m, a4 + 0x00C0u) - 0x23u);
    wr16(m, a5 + 0x4E18u, d0);
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x004Au));
    r->d[0] = set_word(r->d[0], d0);
    push_long(m, r, 0x16BD50u);
    h_BD642(m, r);
    /* 0x16BD50 cmpi.w #$7fff,d0 ; 0x16BD54 beq $16bd6a */
    if ((uint16_t)r->d[0] == 0x7FFFu)
        goto step;
    /* 0x16BD56 move.w $4e18(a5),d0 ; 0x16BD5A cmp.w (a0),d0 ; 0x16BD5C ble */
    d0 = rd16(m, a5 + 0x4E18u);
    r->d[0] = set_word(r->d[0], d0);
    if ((int16_t)d0 <= (int16_t)rd16(m, r->a[0]))
        goto step;
    /* 0x16BD5E move.w (a0),$c0(a4) ; 0x16BD62 move.w $4(a0),$c4(a4) */
    wr16(m, a4 + 0x00C0u, rd16(m, r->a[0]));
    wr16(m, a4 + 0x00C4u, rd16(m, r->a[0] + 0x0004u));
    goto snap;

step:
    if (rd16(m, a4 + 0x00ACu) != 0u) {
        /* 0x16BCB8 addi.w #$20,$c2(a4) ; 0x16BCBE move.w #$ffff,$c6(a4) */
        wr16(m, a4 + 0x00C2u, (uint16_t)(rd16(m, a4 + 0x00C2u) + 0x20u));
        wr16(m, a4 + 0x00C6u, 0xFFFFu);
    } else {
        /* 0x16BD6A subi.w #$20,$c0(a4) ; 0x16BD70 move.w #$ffff,$c4(a4) */
        wr16(m, a4 + 0x00C0u, (uint16_t)(rd16(m, a4 + 0x00C0u) - 0x20u));
        wr16(m, a4 + 0x00C4u, 0xFFFFu);
    }

snap:
    /* 0x16BD76 movea.l $20(a4),a0 ; 0x16BD7A movea.l (a0)+,a3 ;
     * 0x16BD7C clr.l -$4(a0) ; 0x16BD80 move.l a0,$20(a4) ;
     * 0x16BD84 bsr.w $16afe8 */
    r->a[0] = rd32(m, a4 + 0x0020u);
    r->a[3] = rd32(m, r->a[0]);
    r->a[0] += 4u;
    wr32(m, r->a[0] - 4u, 0u);
    wr32(m, a4 + 0x0020u, r->a[0]);
    push_long(m, r, 0x16BD88u);
    h_16AFE8(m, r);
}

/* ---- 0x00569E: spawn the ride-marker objects ------------------------- */
static void h_569E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4];
    uint16_t d1, d2;

    /* 0x00569E tst.w $ac(a4) ; 0x0056A2 beq.w $5742 */
    if (rd16(m, a4 + 0x00ACu) == 0u)
        goto ret0;
    push_long(m, r, 0x0056AAu);
    h_4794(m, r);                                  /* 0x0056A6 jsr $4794.w */
    /* 0x0056AA tst.l a0 ; 0x0056AC beq.w $5742 */
    if (r->a[0] == 0u)
        goto ret0;
    /* 0x0056B0 sub.w $4a(a4),d1 ; 0x0056B4 tst.w d1 ; 0x0056B6 bge ;
     * 0x0056B8 neg.w d1 */
    d1 = (uint16_t)((uint16_t)r->d[1] - rd16(m, a4 + 0x004Au));
    if ((int16_t)d1 < 0)
        d1 = (uint16_t)(0u - d1);
    r->d[1] = set_word(r->d[1], d1);
    /* 0x0056BA cmpi.w #$2,d1 ; 0x0056BE bhi.w $5742 */
    if (d1 > 2u)
        goto ret0;
    /* 0x0056C2 subi.w #$10,d0 ; 0x0056C6 move.w d0,d2 ;
     * 0x0056C8 sub.w $46(a4),d2 ;
     * 0x0056CC cmp2.w $5760(pc),d2 ; 0x0056D4 bcs $5742 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x10u));
    d2 = (uint16_t)((uint16_t)r->d[0] - rd16(m, a4 + 0x0046u));
    r->d[2] = set_word(r->d[2], d2);
    if (cmp2_out(m, 0x5762u, d2))
        goto ret0;
    /* 0x0056D6 tst.w -$60b6(a5) ; 0x0056DA bne.b $5748 */
    if (rd16(m, a5 - 0x60B6u) != 0u)
        goto other;
    /* 0x0056DC move.w #$ffff,-$60b6(a5) ; 0x0056E2 move.w d0,$46(a4) */
    wr16(m, a5 - 0x60B6u, 0xFFFFu);
    wr16(m, a4 + 0x0046u, (uint16_t)r->d[0]);
    /* 0x0056E6 move.w $5c(a4),-$60c0(a5) ;
     * 0x0056EC move.w $46(a4),d0 ; 0x0056F0 addi.w #$10,d0 ;
     * 0x0056F4 move.w d0,-$60c6(a5) ; 0x0056F8 move.w $4a(a4),-$60c4(a5) ;
     * 0x0056FE move.w #$37,-$60c2(a5) */
    wr16(m, a5 - 0x60C0u, rd16(m, a4 + 0x005Cu));
    wr16(m, a5 - 0x60C6u, (uint16_t)(rd16(m, a4 + 0x0046u) + 0x10u));
    wr16(m, a5 - 0x60C4u, rd16(m, a4 + 0x004Au));
    wr16(m, a5 - 0x60C2u, 0x0037u);
    push_long(m, r, 0x00570Au);
    if (Ea_00393C(m, r) != 0) ea_callee_bailed = 1;                               /* 0x005704 jsr $393c.l */
    /* 0x00570A move.w $5c(a4),-$60c0(a5) ;
     * 0x005710 move.w $46(a4),d0 ; 0x005714 addi.w #$10,d0 ;
     * 0x005718 move.w d0,-$60c6(a5) ; 0x00571C move.w $4a(a4),-$60c4(a5) ;
     * 0x005722 move.w #$38,-$60c2(a5) */
    wr16(m, a5 - 0x60C0u, rd16(m, a4 + 0x005Cu));
    wr16(m, a5 - 0x60C6u, (uint16_t)(rd16(m, a4 + 0x0046u) + 0x10u));
    wr16(m, a5 - 0x60C4u, rd16(m, a4 + 0x004Au));
    wr16(m, a5 - 0x60C2u, 0x0038u);
    push_long(m, r, 0x00572Eu);
    if (Ea_00393C(m, r) != 0) ea_callee_bailed = 1;                               /* 0x005728 jsr $393c.l */
    /* 0x00572E move.l $4e18(a5),$1c(a4) ; 0x005734 lea $34(a4),a0 ;
     * 0x005738 move.l a0,$20(a4) ; 0x00573C clr.w $44(a4) */
    wr32(m, a4 + 0x001Cu, rd32(m, a5 + 0x4E18u));
    r->a[0] = a4 + 0x0034u;
    wr32(m, a4 + 0x0020u, r->a[0]);
    wr16(m, a4 + 0x0044u, 0u);
    r->a[7] += 4u;                                 /* 0x005740 rts */
    return;

other:
    /* 0x005748 bset.b #$0,$ad(a4) ; 0x00574E move.l $4e1c(a5),$1c(a4) ;
     * 0x005754 lea $34(a4),a0 ; 0x005758 move.l a0,$20(a4) ;
     * 0x00575C clr.w $44(a4) */
    wr8(m, a4 + 0x00ADu, (uint8_t)(rd8(m, a4 + 0x00ADu) | 0x80u));
    wr32(m, a4 + 0x001Cu, rd32(m, a5 + 0x4E1Cu));
    r->a[0] = a4 + 0x0034u;
    wr32(m, a4 + 0x0020u, r->a[0]);
    wr16(m, a4 + 0x0044u, 0u);
    r->a[7] += 4u;                                 /* 0x005760 rts */
    return;

ret0:
    r->a[0] = 0u;                                  /* 0x005742 movea.w #$0,a0 */
    r->a[7] += 4u;                                 /* 0x005746 rts */
}

static int ea_16b9c2_body(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4];

    /* 0x16B9C2 bftst $5e(a4){2:1} ; 0x16B9C8 beq.b $16b9d2 */
    if (bf_tst(m, a4 + 0x5Eu, 2u)) {
        push_long(m, r, 0x16B9CEu);
        h_16BD8A(m, r);                            /* 0x16B9CA bsr.w $16bd8a */
        goto done;
    }
    /* 0x16B9D2 bftst {4:1} ; 0x16B9D8 beq.b $16b9e2 */
    if (bf_tst(m, a4 + 0x5Eu, 4u)) {
        push_long(m, r, 0x16B9DEu);
        h_16BE04(m, r);                            /* 0x16B9DA bsr.w $16be04 */
        goto done;
    }
    /* 0x16B9E2 bsr.w $16bb88 */
    push_long(m, r, 0x16B9E6u);
    h_16BB88(m, r);
    /* 0x16B9E6 cmpi.l #$16c56e,$1c(a4) ; 0x16B9EE beq.w $16bb14 */
    if (rd32(m, a4 + 0x001Cu) == 0x0016C56Eu)
        goto done;
    /* 0x16B9F2 bsr.w $16bb16 */
    push_long(m, r, 0x16B9F6u);
    h_16BB16(m, r);
    /* 0x16B9F6 cmpi.l #$16c38a,$1c(a4) ; 0x16B9FE bne.w $16ba7a */
    if (rd32(m, a4 + 0x001Cu) != 0x0016C38Au)
        goto l16BA7A;
    /* 0x16BA02 bftst {11:1} ; 0x16BA08 bne.w $16bb14 */
    if (bf_tst(m, a4 + 0x5Eu, 11u))
        goto done;
    /* 0x16BA0C tst.w $ac(a4) ; 0x16BA10 beq.b $16ba1c ;
     * 0x16BA12 tst.w $c6(a4) ; 0x16BA16 bne.w $16bb14 ; bra.b $16ba24 */
    if (rd16(m, a4 + 0x00ACu) != 0u) {
        if (rd16(m, a4 + 0x00C6u) != 0u)
            goto done;
    } else {
        /* 0x16BA1C tst.w $c4(a4) ; 0x16BA20 bne.w $16bb14 */
        if (rd16(m, a4 + 0x00C4u) != 0u)
            goto done;
    }
    /* 0x16BA24 jsr $1338.w */
    push_long(m, r, 0x16BA28u);
    Ea_001338(m, r);
    /* 0x16BA28 move.w -$785e(a5),d0 ; 0x16BA2C andi.w #$c0,d0 ;
     * 0x16BA30 bne.b $16ba3a */
    r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x785Eu));
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x00C0u));
    if ((uint16_t)r->d[0] == 0u) {
        /* 0x16BA32 bsr.w $16bbfe ; 0x16BA36 bra.w $16bb14 */
        push_long(m, r, 0x16BA36u);
        h_16BBFE(m, r);
        goto done;
    }
    /* 0x16BA3A jsr $5924.w ; 0x16BA3E sub.w $4a(a4),d2 ; 0x16BA42 tst.w d2 ;
     * 0x16BA44 bge.b $16ba48 ; 0x16BA46 neg.w d2 ;
     * 0x16BA48 cmpi.w #$30,d2 ; 0x16BA4C bls.w $16bb14 */
    push_long(m, r, 0x16BA3Eu);
    h_5924(m, r, 4u);
    {
        uint16_t d2 = (uint16_t)((uint16_t)r->d[2] - rd16(m, a4 + 0x004Au));

        if ((int16_t)d2 < 0)
            d2 = (uint16_t)(0u - d2);
        r->d[2] = set_word(r->d[2], d2);
        if (d2 <= 0x0030u)
            goto done;
    }
    /* 0x16BA50 bfset $5e(a4){2:1} ; 0x16BA56 bsr.w $16affa ;
     * 0x16BA5A clr.l $c8(a4) ; 0x16BA5E move.l #$16c268,$1c(a4) ;
     * 0x16BA66 lea $34(a4),a0 ; 0x16BA6A move.l a0,$20(a4) ;
     * 0x16BA6E jsr $5c16.w ; 0x16BA72 clr.w $44(a4) */
    bf_set(m, a4 + 0x5Eu, 2u);
    push_long(m, r, 0x16BA5Au);
    h_16AFFA(m, r);
    wr32(m, a4 + 0x00C8u, 0u);
    wr32(m, a4 + 0x001Cu, 0x0016C268u);
    r->a[0] = a4 + 0x0034u;
    wr32(m, a4 + 0x0020u, r->a[0]);
    push_long(m, r, 0x16BA72u);
    h_5C16(m, r);
    wr16(m, a4 + 0x0044u, 0u);
    goto done;

l16BA7A:
    /* 0x16BA7A cmpi.w #$a8c,$cc(a4) ; 0x16BA80 blt.b $16ba9a */
    if ((int16_t)rd16(m, a4 + 0x00CCu) >= 0x0A8C) {
        /* 0x16BA82 move.l #$16cb16,$4e18(a5) ;
         * 0x16BA8A move.l #$16cb04,$4e1c(a5) ; 0x16BA92 jsr $569e.w ;
         * 0x16BA96 tst.l a0 ; 0x16BA98 bne.b $16bb14 */
        wr32(m, a5 + 0x4E18u, 0x0016CB16u);
        wr32(m, a5 + 0x4E1Cu, 0x0016CB04u);
        push_long(m, r, 0x16BA96u);
        h_569E(m, r);
        if (r->a[0] != 0u)
            goto done;
    }
    /* 0x16BA9A move.w $ee(a4),d1 ; 0x16BA9E andi.w #$3f,d1 ;
     * 0x16BAA2 addi.w #$3c,d1 ; 0x16BAA6 moveq #$0,d0 ;
     * 0x16BAA8 move.w $cc(a4),d0 ; 0x16BAAC divu.w d1,d0 ;
     * 0x16BAAE swap d0 ; 0x16BAB0 tst.w d0 ; 0x16BAB2 bne.b $16bb14 */
    {
        uint16_t d1 = (uint16_t)((rd16(m, a4 + 0x00EEu) & 0x003Fu) + 0x3Cu);
        uint32_t dd = rd16(m, a4 + 0x00CCu);
        uint16_t q = 0u, rem = 0u;

        r->d[1] = set_word(r->d[1], d1);
        r->d[0] = 0u;                              /* 0x16BAA6 moveq #$0,d0 */
        r->d[0] = set_word(r->d[0], (uint16_t)dd);
        if (d1 != 0u && (dd / d1) <= 0xFFFFu) {
            q = (uint16_t)(dd / d1);
            rem = (uint16_t)(dd % d1);
            r->d[0] = ((uint32_t)rem << 16) | q;
        }
        r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16); /* 0x16BAAE swap d0 */
        if ((uint16_t)r->d[0] != 0u)
            goto done;
    }
    /* 0x16BAB4 addq.w #$1,$cc(a4) ; 0x16BAB8 jsr $5924.w ;
     * 0x16BABC tst.l a0 ; 0x16BABE beq.b $16bb14 */
    wr16(m, a4 + 0x00CCu, (uint16_t)(rd16(m, a4 + 0x00CCu) + 1u));
    push_long(m, r, 0x16BABCu);
    h_5924(m, r, 4u);
    if (r->a[0] == 0u)
        goto done;
    /* 0x16BAC0 tst.w d0 ; 0x16BAC2 blt.b $16bb14 ; 0x16BAC4 bgt.b $16bae0 */
    if ((int16_t)r->d[0] < 0)
        goto done;
    if ((int16_t)r->d[0] > 0)
        goto l16BAE0;
    /* 0x16BAC6 move.l #$16c268,$1c(a4) ; lea $34(a4),a0 ;
     * move.l a0,$20(a4) ; jsr $5c16.w ; clr.w $44(a4) ; bra.b $16bb14 */
    wr32(m, a4 + 0x001Cu, 0x0016C268u);
    r->a[0] = a4 + 0x0034u;
    wr32(m, a4 + 0x0020u, r->a[0]);
    push_long(m, r, 0x16BADAu);
    h_5C16(m, r);
    wr16(m, a4 + 0x0044u, 0u);
    goto done;

l16BAE0:
    /* 0x16BAE0 move.l $c(a4),$d4(a4) ; 0x16BAE6 move.l $10(a4),$d8(a4) ;
     * 0x16BAEC move.l $14(a4),$dc(a4) ; 0x16BAF2 move.l $18(a4),$e0(a4) ;
     * 0x16BAF8 movea.l $20(a4),a0 ; 0x16BAFC move.l a3,-(a0) ;
     * 0x16BAFE move.l a0,$20(a4) ; 0x16BB02 movea.l #$16c38a,a3 ;
     * 0x16BB08 move.l a3,$1c(a4) ; 0x16BB0C jsr $5c16.w ;
     * 0x16BB10 clr.w $44(a4) */
    wr32(m, a4 + 0x00D4u, rd32(m, a4 + 0x000Cu));
    wr32(m, a4 + 0x00D8u, rd32(m, a4 + 0x0010u));
    wr32(m, a4 + 0x00DCu, rd32(m, a4 + 0x0014u));
    wr32(m, a4 + 0x00E0u, rd32(m, a4 + 0x0018u));
    r->a[0] = rd32(m, a4 + 0x0020u);
    r->a[0] -= 4u;
    wr32(m, r->a[0], r->a[3]);
    wr32(m, a4 + 0x0020u, r->a[0]);
    r->a[3] = 0x0016C38Au;
    wr32(m, a4 + 0x001Cu, r->a[3]);
    push_long(m, r, 0x16BB10u);
    h_5C16(m, r);
    wr16(m, a4 + 0x0044u, 0u);

done:
    r->a[7] += 4u;                                 /* 0x16BB14 rts */
    return 0;
}

/* 0x16B9C2 leaves through an rts on a balanced stack: A7 at exit is the entry A7
 * plus the return address the rts pops, whatever its inner calls did to it. */
int Ea_16B9C2(const f3mem_t *m, f3regs_t *r)
{
    ea_callee_bailed = 0;
    const uint32_t sp = r->a[7];
    int rc = ea_16b9c2_body(m, r);

    if (rc == 0)
        r->a[7] = sp + 4u;
    { int ea_rc = (rc); return ea_callee_bailed ? -1 : ea_rc; }
}
