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

/* 0x1503F8: fill A5-0xAE4..A5-0xADC from the object's box fields and set the
 * flags word at A5-0xAD8 (bit2 when $cc(a4) is set). */
static void ea_1503F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4];
    uint16_t d0, d1;

    if (rd16(m, a4 + 0xACu) == 0)                   /* 0x1503F8 tst.w $ac(a4) */
        d0 = rd16(m, a4 + 0x70u);                   /* 0x1503FE */
    else
        d0 = rd16(m, a4 + 0x72u);                   /* 0x150404 */
    wr16(m, a5 - 0xAE4u, d0);                       /* 0x150408 */
    d0 = (uint16_t)(d0 + rd16(m, a4 + 0x76u));      /* 0x15040C add.w $76(a4),d0 */
    wr16(m, a5 - 0xAE2u, d0);                       /* 0x150410 */
    d0 = rd16(m, a4 + 0x74u);                       /* 0x150414 */
    wr16(m, a5 - 0xAE0u, d0);                       /* 0x150418 */
    d0 = (uint16_t)(d0 + rd16(m, a4 + 0x78u));      /* 0x15041C add.w $78(a4),d0 */
    wr16(m, a5 - 0xADEu, d0);                       /* 0x150420 */

    d0 = rd16(m, a4 + 0x46u);                       /* 0x150424 */
    d1 = rd16(m, a4 + 0x4Au);                       /* 0x150428 */
    d0 = (uint16_t)(d0 + rd16(m, a4 + 0x52u));      /* 0x15042C */
    d1 = (uint16_t)(d1 + rd16(m, a4 + 0x54u));      /* 0x150430 */
    wr16(m, a5 - 0xADCu, d0);                       /* 0x150434 */
    wr16(m, a5 - 0xAE4u, (uint16_t)(rd16(m, a5 - 0xAE4u) + d0)); /* 0x150438 */
    wr16(m, a5 - 0xAE2u, (uint16_t)(rd16(m, a5 - 0xAE2u) + d0)); /* 0x15043C */
    wr16(m, a5 - 0xAE0u, (uint16_t)(rd16(m, a5 - 0xAE0u) + d1)); /* 0x150440 */
    wr16(m, a5 - 0xADEu, (uint16_t)(rd16(m, a5 - 0xADEu) + d1)); /* 0x150444 */

    wr16(m, a5 - 0xAD8u, 0);                        /* 0x150448 move.w #$0,-$ad8(a5) */
    if (rd16(m, a4 + 0xCCu) != 0)                   /* 0x15044E tst.w $cc(a4) */
        wr8(m, a5 - 0xAD8u,                         /* 0x150456 bset.b #$2 */
            (uint8_t)(rd8(m, a5 - 0xAD8u) | 4u));

    SW(r->d[0], d0);                                /* 0x15045C rts */
    SW(r->d[1], d1);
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

/* 0x004856: (re)build the hit rect at the A0 buffer from the object fields and
 * append the object's own displacement to every corner.  Does nothing when
 * $4(a4) is null. */
static void ea_4856(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;
    uint16_t d0, d1;

    r->d[0] = rd32(m, a4 + 0x04u);                  /* 0x004856 move.l $4(a4),d0 */
    if (r->d[0] == 0)                               /* 0x00485A beq.w $48f4 */
        return;
    a0 = r->d[0];
    r->a[0] = a0;                                   /* 0x00485E movea.l d0,a0 */

    if (rd16(m, a4 + 0xACu) == 0) {                 /* 0x004860 tst.w $ac(a4) */
        wr16(m, a4 + 0xA8u, rd16(m, a4 + 0x86u));   /* 0x004866 */
        d0 = rd16(m, a4 + 0x70u);                   /* 0x00486C */
        d1 = rd16(m, a4 + 0x7Au);                   /* 0x004870 */
    } else {
        wr16(m, a4 + 0xA8u, rd16(m, a4 + 0x88u));   /* 0x004876 */
        d0 = rd16(m, a4 + 0x72u);                   /* 0x00487C */
        d1 = rd16(m, a4 + 0x7Cu);                   /* 0x004880 */
    }
    wr16(m, a0 + 0x00u, d0);                        /* 0x004884 */
    d0 = (uint16_t)(d0 + rd16(m, a4 + 0x76u));      /* 0x004886 */
    wr16(m, a0 + 0x02u, d0);                        /* 0x00488A */
    d0 = rd16(m, a4 + 0x74u);                       /* 0x00488E */
    wr16(m, a0 + 0x04u, d0);                        /* 0x004892 */
    d0 = (uint16_t)(d0 + rd16(m, a4 + 0x78u));      /* 0x004896 */
    wr16(m, a0 + 0x06u, d0);                        /* 0x00489A */
    wr16(m, a0 + 0x08u, d1);                        /* 0x00489E */
    d1 = (uint16_t)(d1 + rd16(m, a4 + 0x80u));      /* 0x0048A2 */
    wr16(m, a0 + 0x0Au, d1);                        /* 0x0048A6 */
    d0 = rd16(m, a4 + 0x7Eu);                       /* 0x0048AA */
    wr16(m, a0 + 0x0Cu, d0);                        /* 0x0048AE */
    d0 = (uint16_t)(d0 + rd16(m, a4 + 0x82u));      /* 0x0048B2 */
    wr16(m, a0 + 0x0Eu, d0);                        /* 0x0048B6 */
    wr16(m, a4 + 0xAAu, rd16(m, a4 + 0x8Au));       /* 0x0048BA */

    d0 = (uint16_t)(rd16(m, a4 + 0x46u) + rd16(m, a4 + 0x52u)); /* 0x0048C0..C8 */
    d1 = (uint16_t)(rd16(m, a4 + 0x4Au) + rd16(m, a4 + 0x54u)); /* 0x0048C4..CC */
    wr16(m, a0 + 0x00u, (uint16_t)(rd16(m, a0 + 0x00u) + d0)); /* 0x0048D0 */
    wr16(m, a0 + 0x02u, (uint16_t)(rd16(m, a0 + 0x02u) + d0)); /* 0x0048D2 */
    wr16(m, a0 + 0x04u, (uint16_t)(rd16(m, a0 + 0x04u) + d1)); /* 0x0048D6 */
    wr16(m, a0 + 0x06u, (uint16_t)(rd16(m, a0 + 0x06u) + d1)); /* 0x0048DA */
    wr16(m, a0 + 0x08u, (uint16_t)(rd16(m, a0 + 0x08u) + d0)); /* 0x0048DE */
    wr16(m, a0 + 0x0Au, (uint16_t)(rd16(m, a0 + 0x0Au) + d0)); /* 0x0048E2 */
    wr16(m, a0 + 0x0Cu, (uint16_t)(rd16(m, a0 + 0x0Cu) + d1)); /* 0x0048E6 */
    wr16(m, a0 + 0x0Eu, (uint16_t)(rd16(m, a0 + 0x0Eu) + d1)); /* 0x0048EA */
    wr8(m, a0 + 0x13u, 1u);                         /* 0x0048EE move.b #$1,$13(a0) */

    SW(r->d[0], d0);                                /* 0x0048F4 rts */
    SW(r->d[1], d1);
}

/* 0x003AAC: screen rect into A4+0x98..0x9E, on-screen test of the object point
 * against a rect that grows with the size pair at (A4+8), then push one entry
 * onto the per-layer queue at A5+0x1D00+4*n (count at A5+0x1CF0+2*n).  Ends by
 * re-arming the object handler. */
static void ea_3AAC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4];
    uint16_t d0, d1, d2, d3;
    uint32_t a1, a2, slot;

    wr16(m, a4 + 0xAEu, 0);                         /* 0x003AAC clr.w $ae(a4) */
    if (rd16(m, a4 + 0xB2u) != 0)                   /* 0x003AB0 tst.w $b2(a4) */
        goto rearm;                                 /* 0x003AB4 bne.w $3b92 */

    if (rd16(m, a4 + 0xACu) == 0)                   /* 0x003AB8 */
        d0 = rd16(m, a4 + 0x70u);                   /* 0x003ABE */
    else
        d0 = rd16(m, a4 + 0x72u);                   /* 0x003AC4 */
    wr16(m, a4 + 0x98u, d0);                        /* 0x003AC8 */
    d0 = (uint16_t)(d0 + rd16(m, a4 + 0x76u));      /* 0x003ACC */
    wr16(m, a4 + 0x9Au, d0);                        /* 0x003AD0 */
    d0 = rd16(m, a4 + 0x74u);                       /* 0x003AD4 */
    wr16(m, a4 + 0x9Eu, d0);                        /* 0x003AD8 */
    d0 = (uint16_t)(d0 - rd16(m, a4 + 0x78u));      /* 0x003ADC sub.w $78(a4),d0 */
    wr16(m, a4 + 0x9Cu, d0);                        /* 0x003AE0 */

    d0 = (uint16_t)(rd16(m, a4 + 0x46u) + rd16(m, a4 + 0x52u)); /* 0x003AE4..EC */
    d1 = (uint16_t)(rd16(m, a4 + 0x4Au) + rd16(m, a4 + 0x54u)); /* 0x003AE8..F0 */
    d0 = (uint16_t)(d0 - rd16(m, a5 + 0x1BC4u));    /* 0x003AF4 */
    d1 = (uint16_t)(d1 - rd16(m, a5 + 0x1BC6u));    /* 0x003AF8 */

    a1 = rd32(m, a4 + 0x08u);                       /* 0x003AFC movea.l $8(a4),a1 */
    r->a[1] = a1;
    d3 = rd16(m, a1 + 0x00u);                       /* 0x003B00 move.w (a1),d3 */
    d2 = rd16(m, a1 + 0x02u);                       /* 0x003B02 move.w $2(a1),d2 */
    d2 = (uint16_t)(d2 + 1u);                       /* 0x003B06 addq.w #$1,d2 */
    d3 = (uint16_t)(d3 + 1u);                       /* 0x003B08 addq.w #$1,d3 */
    d2 = (uint16_t)(d2 << 4);                       /* 0x003B0A lsl.w #$4,d2 */
    d3 = (uint16_t)(d3 << 4);                       /* 0x003B0C lsl.w #$4,d3 */

    /* 0x003B0E/0x003B16 are long writes: (0x140) and (0xE8) as word pairs */
    wr32(m, a5 - 0x60DEu, 0x140u);
    wr32(m, a5 - 0x60DAu, 0xE8u);
    wr16(m, a5 - 0x60DEu, (uint16_t)(rd16(m, a5 - 0x60DEu) - d2)); /* 0x003B1E */
    wr16(m, a5 - 0x60DAu, (uint16_t)(rd16(m, a5 - 0x60DAu) - d3)); /* 0x003B22 */
    wr16(m, a5 - 0x60DCu, (uint16_t)(rd16(m, a5 - 0x60DCu) + d2)); /* 0x003B26 */
    wr16(m, a5 - 0x60D8u, (uint16_t)(rd16(m, a5 - 0x60D8u) + d3)); /* 0x003B2A */

    SW(r->d[0], d0);
    SW(r->d[1], d1);
    SW(r->d[2], d2);
    SW(r->d[3], d3);

    /* 0x003B2E/0x003B38 cmp2.w: signed test of the point against the rect */
    if (!ea_in_range(d0, rd16(m, a5 - 0x60DEu), rd16(m, a5 - 0x60DCu)))
        goto call4856;
    if (!ea_in_range(d1, rd16(m, a5 - 0x60DAu), rd16(m, a5 - 0x60D8u)))
        goto call4856;

    d2 = (uint16_t)(d2 + 1u);                       /* 0x003B42 */
    d3 = (uint16_t)(d3 + 1u);                       /* 0x003B44 */
    d2 = (uint16_t)(d2 >> 1);                       /* 0x003B46 lsr.w #$1,d2 */
    d0 = (uint16_t)(d0 - d2);                       /* 0x003B48 */
    d1 = (uint16_t)(d1 - d3);                       /* 0x003B4A (d3 is not halved) */
    SW(r->d[0], d0);
    SW(r->d[1], d1);

    d2 = (uint16_t)(rd16(m, a4 + 0x4Eu) & 7u);      /* 0x003B4C andi.w #$7,d2 */
    SW(r->d[2], d2);
    a2 = a5 + 0x1CF0u + 2u * d2;                    /* 0x003B54 lea (a2,d2.w*2) */
    if (rd16(m, a2) == 0)                           /* 0x003B5C tst.w (a2) */
        goto call4856;
    wr16(m, a2, (uint16_t)(rd16(m, a2) - 1u));      /* 0x003B60 subq.w #$1,(a2) */

    slot = a5 + 0x1D00u + 4u * d2;                  /* 0x003B62 lea (a2,d2.w*4) */
    r->d[2] = slot;                                 /* 0x003B6A move.l a2,d2 */
    a2 = rd32(m, slot);                             /* 0x003B6C movea.l (a2),a2 */
    a2 -= 2u; wr16(m, a2, rd16(m, a4 + 0xCEu));     /* 0x003B6E */
    a2 -= 2u; wr16(m, a2, rd16(m, a4 + 0xACu));     /* 0x003B72 */
    a2 -= 2u; wr16(m, a2, rd16(m, a4 + 0x96u));     /* 0x003B76 */
    a2 -= 2u; wr16(m, a2, d1);                      /* 0x003B7A */
    a2 -= 2u; wr16(m, a2, d0);                      /* 0x003B7C */
    a2 -= 2u; wr16(m, a2, rd16(m, a4 + 0xD0u));     /* 0x003B7E */
    a2 -= 2u; wr16(m, a2, rd16(m, a4 + 0x84u));     /* 0x003B82 */
    a2 -= 4u; wr32(m, a2, a1);                      /* 0x003B86 move.l a1,-(a2) */
    wr32(m, slot, a2);                              /* 0x003B88 move.l a2,(d2.l) */
    r->a[2] = a2;                                   /* final A2 = record base */
    SW(r->d[0], d0);
    SW(r->d[1], d1);

call4856:
    push_long(m, r, 0x3B92u);                       /* 0x003B8C jsr $4856 */
    ea_4856(m, r);
    r->a[7] += 4u;

rearm:
    /* 0x003B92 bra.w $3a72 */
    r->a[6] = 0x3A7Au;                              /* 0x003A72 lea $3a7a(pc),a6 */
    wr32(m, a4, 0x3A7Au);                           /* 0x003A76 move.l a6,(a4) */
                                                    /* 0x003A78 rts pops the caller PC */
}

int Ea_15FB8E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    r->a[2] = r->a[5] + 0x3794u;                    /* 0x15FB8E lea.l $3794(a5),a2 */
    push_long(m, r, 0x15FB98u);                     /* 0x15FB92 jsr $1503f8 */
    ea_1503F8(m, r);
    r->a[7] += 4u;
    wr8(m, r->a[5] - 0xAD8u,                        /* 0x15FB98 bset.b #$1,-$ad8(a5) */
        (uint8_t)(rd8(m, r->a[5] - 0xAD8u) | 2u));
    push_long(m, r, 0x15FBA4u);                     /* 0x15FB9E jsr $a66fe */
    ea_A66FE(m, r);
    r->a[7] += 4u;
    ea_3AAC(m, r);                                  /* 0x15FBA4 jmp $3aac */

    r->a[7] = sp + 4u;                              /* tail rts pops the caller PC */
    return 0;
}
