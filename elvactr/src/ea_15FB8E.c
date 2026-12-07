/* ROM 0x15FB8E: rebuild the A5-0xAE4 hitbox block, set the camera-overlap flag
 * bit, rect-test the 0x60 hit records and the 16 hit-table slots, then tail-jump
 * to 0x3AAC which rebuilds the screen rect, queues one entry and re-arms the
 * object handler at (A4) = 0x3A7A. */
#include "ea_auto.h"

/* .w result into the low word of a data register (upper word untouched) */
#define SW(reg, v) ((reg) = ((reg) & 0xFFFF0000u) | (uint16_t)(v))

/* cmp2.w <pair>,Dn test: the pair at the EA is (lower,upper) in memory order;
 * bit11 of the extension word is clear, so this is CMP2 (signed), not CHK2. */
static int ea_in_range(uint16_t v, uint16_t lo, uint16_t hi)
{
    int16_t s = (int16_t)v;

    return s >= (int16_t)lo && s <= (int16_t)hi;
}

/* 0x0A6870: test one 0x18-byte hit record at A0 against the block rect in
 * D0..D3; on a hit rewrite the flag byte at A0+0x10 from D5 (bit3 follows
 * A5-0xAD8 bit2).  The ROM's bset/bclr of bits 2/0/1 at A0+0x10 are overwritten
 * by the following move.b D5,$10(a0), so only that move and bit3 survive. */
static void ea_A6870(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0 = r->a[0];
    int16_t d0 = (int16_t)r->d[0], d1 = (int16_t)r->d[1];
    int16_t d2 = (int16_t)r->d[2], d3 = (int16_t)r->d[3];
    uint8_t d5 = (uint8_t)r->d[5];

    if (!(d0 > (int16_t)rd16(m, a0 + 0x02u) ||      /* 0x0A6870 cmp.w $2(a0),d0 */
          d1 > (int16_t)rd16(m, a0 + 0x06u) ||      /* 0x0A6876 */
          d2 < (int16_t)rd16(m, a0 + 0x00u) ||      /* 0x0A687C */
          d3 < (int16_t)rd16(m, a0 + 0x04u))) {     /* 0x0A6880 */
        wr8(m, a0 + 0x10u, d5);                     /* 0x0A6898 move.b d5,$10(a0) */
        if (rd8(m, a5 - 0xAD8u) & 4u)               /* 0x0A689C btst.b #$2 */
            wr8(m, a0 + 0x10u, (uint8_t)(d5 | 8u)); /* 0x0A68A4 bset.b #$3 */
        return;                                     /* 0x0A68AA rts */
    }
    /* second sub-box at A0+8..A0+0xE */
    if (d0 > (int16_t)rd16(m, a0 + 0x0Au) ||        /* 0x0A68AC */
        d1 > (int16_t)rd16(m, a0 + 0x0Eu) ||        /* 0x0A68B2 */
        d2 < (int16_t)rd16(m, a0 + 0x08u) ||        /* 0x0A68B8 */
        d3 < (int16_t)rd16(m, a0 + 0x0Cu))          /* 0x0A68BE */
        return;                                     /* 0x0A68E8 rts */
    wr8(m, a0 + 0x10u, d5);                         /* 0x0A68D6 */
    if (rd8(m, a5 - 0xAD8u) & 4u)                   /* 0x0A68DA */
        wr8(m, a0 + 0x10u, (uint8_t)(d5 | 8u));     /* 0x0A68E2 */
}

/* 0x0A6854: walk the 0x60 hit records at A5-0x1568 (stride 0x18) and mark the
 * ones that overlap the block rect. */
static void ea_A6854(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 - 0x1568u;                     /* 0x0A6854 lea -$1568(a5),a0 */
    uint32_t d7 = 0x5Fu;                            /* 0x0A6858 moveq #$5f,d7 */

    for (;;) {
        if (rd8(m, a0 + 0x13u) != 0) {              /* 0x0A685A tst.b $13(a0) */
            r->a[0] = a0;
            push_long(m, r, 0x0A6866u);             /* 0x0A6862 bsr.w $a6870 */
            ea_A6870(m, r);
            r->a[7] += 4u;
        }
        a0 += 0x18u;                                /* 0x0A6866 lea $18(a0),a0 */
        d7 = (uint16_t)((uint16_t)d7 - 1u);         /* 0x0A686A dbra d7 */
        if ((uint16_t)d7 == 0xFFFFu)
            break;
    }
    r->a[0] = a0;                                   /* 0x0A686E rts */
    r->d[7] = d7;
}

/* 0x0A6ACE: mark (0xFFFF at +0xE) the 16 hit-table slots at A5-0xA6A
 * (stride 0x20) whose stored point falls inside the block rect. */
static void ea_A6ACE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 - 0xA6Au;                      /* 0x0A6ACE lea -$a6a(a5),a0 */
    uint32_t d7 = (r->d[7] & 0xFFFF0000u) | 0x0Fu;  /* 0x0A6AD2 move.w #$f,d7 */
    uint16_t d0 = (uint16_t)r->d[0], d1 = (uint16_t)r->d[1];

    for (;;) {
        if (rd32(m, a0) != 0) {                     /* 0x0A6AD6 tst.l (a0) */
            d0 = rd16(m, a0 + 0x04u);               /* 0x0A6ADA */
            d1 = rd16(m, a0 + 0x08u);               /* 0x0A6ADE */
            /* 0x0A6AE2/0x0A6AEA cmp2.w: bcs means outside the (lower,upper)
             * pair at A5-0xAE4 resp. A5-0xAE0. */
            if (ea_in_range(d0, rd16(m, a5 - 0xAE4u), rd16(m, a5 - 0xAE2u)) &&
                ea_in_range(d1, rd16(m, a5 - 0xAE0u), rd16(m, a5 - 0xADEu)))
                wr16(m, a0 + 0x0Eu, 0xFFFFu);       /* 0x0A6AF2 */
        }
        a0 += 0x20u;                                /* 0x0A6AF8 */
        d7 = (d7 & 0xFFFF0000u) | (uint16_t)((uint16_t)d7 - 1u);
        if ((uint16_t)d7 == 0xFFFFu)                /* 0x0A6AFC dbra */
            break;
    }
    r->a[0] = a0;                                   /* 0x0A6B00 rts */
    r->d[7] = d7;
    SW(r->d[0], d0);
    SW(r->d[1], d1);
}

/* 0x0A66FE: hand the block rect in D0..D4 and the flag bits in D5 to the two
 * record walkers.  D2-D5/D7 are saved around the walk. */
static void ea_A66FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7] - 20u;                    /* 0x0A66FE movem.l d2-d5/d7,-(a7) */
    uint32_t sd2 = r->d[2], sd3 = r->d[3], sd4 = r->d[4];
    uint32_t sd5 = r->d[5], sd7 = r->d[7];
    uint32_t d5;

    r->a[7] = sp;
    wr32(m, sp + 0u, sd2);                          /* ascending register order */
    wr32(m, sp + 4u, sd3);
    wr32(m, sp + 8u, sd4);
    wr32(m, sp + 12u, sd5);
    wr32(m, sp + 16u, sd7);

    SW(r->d[0], rd16(m, a5 - 0xAE4u));              /* 0x0A6702 */
    SW(r->d[1], rd16(m, a5 - 0xAE0u));              /* 0x0A6706 */
    SW(r->d[2], rd16(m, a5 - 0xAE2u));              /* 0x0A670A */
    SW(r->d[3], rd16(m, a5 - 0xADEu));              /* 0x0A670E */
    SW(r->d[4], rd16(m, a5 - 0xADCu));              /* 0x0A6712 */

    d5 = r->d[5] & 0xFFFF0000u;                     /* 0x0A6716 clr.w d5 */
    if (rd8(m, a5 - 0xAD8u) & 1u)                   /* 0x0A6718 btst.b #$0 */
        d5 |= 0x10u;                                /* 0x0A6720 ori.w #$10,d5 */
    if (rd8(m, a5 - 0xAD8u) & 2u)                   /* 0x0A6724 btst.b #$1 */
        d5 |= 0x40u;                                /* 0x0A672C ori.w #$40,d5 */
    SW(r->d[5], d5);

    push_long(m, r, 0x0A6734u);                     /* 0x0A6730 bsr.w $a6854 */
    ea_A6854(m, r);
    r->a[7] += 4u;
    if (rd8(m, a5 - 0xAD8u) & 1u) {                 /* 0x0A6734 btst.b #$0 */
        push_long(m, r, 0x0A6740u);                 /* 0x0A673C bsr.w $a6ace */
        ea_A6ACE(m, r);
        r->a[7] += 4u;
    }

    r->d[2] = rd32(m, sp + 0u);                     /* 0x0A6740 movem.l (a7)+ */
    r->d[3] = rd32(m, sp + 4u);
    r->d[4] = rd32(m, sp + 8u);
    r->d[5] = rd32(m, sp + 12u);
    r->d[7] = rd32(m, sp + 16u);
    r->a[7] = sp + 20u;                             /* 0x0A6744 rts */
}

int Ea_15FB8E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    r->a[2] = r->a[5] + 0x3794u;                    /* 0x15FB8E lea.l $3794(a5),a2 */
    push_long(m, r, 0x15FB98u);                     /* 0x15FB92 jsr $1503f8 */
    if (Ea_1503F8(m, r) != 0)
        return -1;
    wr8(m, r->a[5] - 0xAD8u,                        /* 0x15FB98 bset.b #$1,-$ad8(a5) */
        (uint8_t)(rd8(m, r->a[5] - 0xAD8u) | 2u));
    push_long(m, r, 0x15FBA4u);                     /* 0x15FB9E jsr $a66fe */
    ea_A66FE(m, r);
    r->a[7] += 4u;
    if (Ea_003AAC(m, r) != 0)                       /* 0x15FBA4 jmp $3aac */
        return -1;

    r->a[7] = sp + 4u;                              /* tail rts pops the caller PC */
    return 0;
}
