/* ROM 0x0CDE96: one step of the object at A4 -- run the 0x0CE028 state update
 * and the 0x0CD892 contact probe, then copy the state word saved before the
 * state update into A4+0x4A and re-arm the object's step to 0x0CDEAE.
 *
 *   0CDE96  move.w $4(a4),-(a7) ; bsr $ce028 ; bsr $cd892
 *   0CDEA2  move.w (a7)+,$4a(a4)
 *   0CDEA6  move.l #$CDEAE,(a4) ; rts
 *
 * The same body is the second half of 0x0CDE90 (src/ea_0CDE90.c), which also
 * arms the A4+0x06 timer to 0x258 first; from this entry the timer is whatever
 * the caller left, so the zero-state branch of 0x0CE028 may reach its
 * 0x0CEDF6 hand-off. */
#include "ea_auto.h"

/* 0x0BD642: collision entry for the tile at D0/D1. A0 = entry, D0.w = the
 * entry's first word; out of range gives A0 = 0x0BD5AE, D0.w = 0x7FFF. */
static void s_bd642(const f3mem_t *m, f3regs_t *r, uint32_t a5)
{
    uint32_t a0;
    int16_t d0, d1, d2;

    d0 = (int16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x0998u));
    d0 = (int16_t)(d0 >> 2);
    if ((uint16_t)d0 >= rd16(m, a5 + 0x099Cu))
        goto out_of_range;                          /* 0x0BD64E bcc */
    d1 = (int16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x099Au));
    d2 = (int16_t)(d1 >> 1);
    d1 = d2;
    if ((uint16_t)d1 >= rd16(m, a5 + 0x099Eu))
        goto out_of_range;                          /* 0x0BD65C bcc */
    /* 0x0BD65E movea.l $988(a5),a0 ; move.w (a0,d0.w*2),d0 */
    a0 = rd32(m, a5 + 0x0988u);
    d0 = (int16_t)rd16(m, a0 + (int32_t)d0 * 2);
    /* 0x0BD666 neg.w d0 ; adda.w -$2(a0,d0.w*2),a0 */
    d0 = (int16_t)(0u - (uint16_t)d0);
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0 + (int32_t)d0 * 2 - 2);
    /* 0x0BD66C subq.w #$4,a0 ; 0x0BD66E addq.w #$4,a0 ; scan Y buckets */
    a0 -= 4u;
    do {
        a0 += 4u;
    } while ((int16_t)r->d[1] > (int16_t)rd16(m, a0));   /* 0x0BD670 bgt */
    /* 0x0BD674 move.w (a0)+,d0 ; adda.w (a0),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a0);
    a0 += 2u;
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0);
    r->a[0] = a0;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)d2;  /* 0x0BD678 */
    return;

out_of_range:
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x7FFFu;   /* 0x0BD67C */
    r->a[0] = 0x0BD5AEu;                            /* 0x0BD680 */
}

/* 0x0CD6EA: refresh the four corner positions of the object at A4 from its
 * 0x44(A4) descriptor: descriptor+8 (offset by the word at A4+0x0C in both
 * halves) goes to A4+0x24, descriptor+0x0C (offset by A4+0x10) to A4+0x2C,
 * descriptor+0x10 (offset by A4+0x0C) to A4+0x34 and descriptor+0x14 (offset
 * by A4+0x10) to A4+0x3C. A zero descriptor entry stays zero. */
static void s_cd6ea(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t a0 = rd32(m, a4 + 0x44u);              /* 0x0CD6EA movea.l $44(a4),a0 */
    uint32_t d0 = set_word(r->d[0], rd16(m, a4 + 0x0Cu));   /* 0x0CD6EE */
    uint32_t d2 = set_word(r->d[2], rd16(m, a4 + 0x10u));   /* 0x0CD6F2 */
    uint32_t d1;

    /* add.w d,D1 ; swap D1 ; add.w d,D1 ; swap D1 -- both halves grow by the
     * same word and keep their places. */
#define S_ADD_BOTH(v, d) do { \
        (v) = set_word((v), (uint16_t)((uint16_t)(v) + (uint16_t)(d))); \
        (v) = ((v) << 16) | ((v) >> 16); \
        (v) = set_word((v), (uint16_t)((uint16_t)(v) + (uint16_t)(d))); \
        (v) = ((v) << 16) | ((v) >> 16); \
    } while (0)

    d1 = rd32(m, a0 + 0x08u);                       /* 0x0CD6F6 */
    if (d1 != 0u)                                   /* 0x0CD6FA beq.b */
        S_ADD_BOTH(d1, d0);                         /* 0x0CD6FC..0x0CD702 */
    wr32(m, a4 + 0x24u, d1);                        /* 0x0CD704 move.l d1,$24(a4) */
    d1 = rd32(m, a0 + 0x0Cu);                       /* 0x0CD708 (no beq) */
    S_ADD_BOTH(d1, d2);                             /* 0x0CD70C..0x0CD712 */
    wr32(m, a4 + 0x2Cu, d1);                        /* 0x0CD714 */
    d1 = rd32(m, a0 + 0x10u);                       /* 0x0CD718 */
    S_ADD_BOTH(d1, d0);                             /* 0x0CD71C..0x0CD722 */
    wr32(m, a4 + 0x34u, d1);                        /* 0x0CD724 */
    d1 = rd32(m, a0 + 0x14u);                       /* 0x0CD728 */
    S_ADD_BOTH(d1, d2);                             /* 0x0CD72C..0x0CD732 */
    wr32(m, a4 + 0x3Cu, d1);                        /* 0x0CD734 */
#undef S_ADD_BOTH

    r->d[0] = d0;
    r->d[1] = d1;                                   /* the last corner is left in D1 */
    r->d[2] = d2;
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x0CD738 rts */
}

/* One corner probe of 0x0CD73A: D0 = word (A4+xo) + dx, D1 = word (A4+yo) +
 * dy. A hit tiles A4+fo with 0xFFFF; a miss clears it and a second probe of
 * the same tile that hits replaces A4+xo / A4+fo from the entry at A0.
 * ra1/ra2 are the two jsr return addresses of this corner (the probe helpers
 * never look at them, they only pop them). */
static void s_corner(const f3mem_t *m, f3regs_t *r, uint32_t a4,
                     uint32_t xo, uint32_t yo, uint32_t fo,
                     int16_t dx, int16_t dy, uint32_t lo0, uint32_t lo1,
                     uint32_t ra1, uint32_t ra2)
{
    const uint32_t a5 = r->a[5];

    r->a[7] -= 4u;                                  /* 0x0CD760 jsr $bd516 */
    wr32(m, r->a[7], ra1);
    r->d[1] = set_word(r->d[1], rd16(m, a4 + yo));
    r->d[0] = set_word(r->d[0], rd16(m, a4 + xo));
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)dx));
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)dy));
    (void)Ea_0BD516(m, r);
    if ((uint16_t)r->d[0] != 0u) {                  /* 0x0CD766 beq not taken */
        wr16(m, a4 + fo, 0xFFFFu);                  /* 0x0CD768 */
        return;
    }
    wr16(m, a4 + fo, 0u);                           /* 0x0CD770 clr.w */
    r->a[7] -= 4u;                                  /* 0x0CD77E jsr $bd516 */
    wr32(m, r->a[7], ra2);
    r->d[1] = set_word(r->d[1], rd16(m, a4 + yo));  /* 0x0CD774 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + xo));  /* 0x0CD778 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)dx));
    (void)Ea_0BD516(m, r);
    if ((uint16_t)r->d[0] == 0u)                    /* 0x0CD784 beq */
        return;
    r->d[1] = set_word(r->d[1], rd16(m, a4 + yo));  /* 0x0CD786 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + xo));  /* 0x0CD78A */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)dx));
    s_bd642(m, r, a5);                              /* 0x0CD790 jsr $bd642 */
    wr16(m, a4 + xo, rd16(m, r->a[0] + lo0));       /* 0x0CD796 move.w (a0),$24(a4) */
    wr16(m, a4 + fo, rd16(m, r->a[0] + lo1));       /* 0x0CD79A move.w $4(a0),$28(a4) */
}

/* 0x0CD73A: refresh the four corner checks at A4+0x24..0x3E. Only runs when
 * A4+0x4A or A4+0x04 is set. */
static void s_cd73a(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];

    if (rd16(m, a4 + 0x4Au) == 0u) {                /* 0x0CD73A tst.w $4a(a4) */
        if (rd16(m, a4 + 0x04u) == 0u)
            goto L_CD890;                           /* 0x0CD746 beq */
    }
    r->a[7] -= 4u;                                  /* 0x0CD74A bsr.w $cd6ea */
    wr32(m, r->a[7], 0x0CD74Cu);
    s_cd6ea(m, r);
    if (rd32(m, a4 + 0x24u) != 0u)                  /* 0x0CD74C tst.l $24(a4) */
        s_corner(m, r, a4, 0x24u, 0x2Cu, 0x28u, -1, -1, 0u, 4u,
                 0x0CD766u, 0x0CD784u);

    /* 0x0CD7A0 */
    s_corner(m, r, a4, 0x34u, 0x3Cu, 0x38u, -1, -1, 0u, 4u,
             0x0CD7B2u, 0x0CD7D0u);

    /* 0x0CD7EC tst.l $24(a4) */
    if (rd32(m, a4 + 0x24u) != 0u)
        s_corner(m, r, a4, 0x26u, 0x2Cu, 0x2Au, 1, -1, 2u, 6u,
                 0x0CD806u, 0x0CD824u);

    /* 0x0CD842 */
    s_corner(m, r, a4, 0x36u, 0x3Cu, 0x3Au, 1, -1, 2u, 6u,
             0x0CD854u, 0x0CD872u);

L_CD890:
    r->a[7] += 4u;                                  /* 0x0CD890 rts */
}

/* 0x0CD892: contact probe of the object at A4. 0x0CD73A refreshes its four
 * corners; the camera-relative position (A4+0x0C/0x10 minus A5+0x1BC4/0x1BC6)
 * is then tested against the 0x140 x 0xE8 window and, when inside, an 18-byte
 * record built from the block descriptor at A4+0x44 is pushed on the
 * A5+0x1D14 stack (and, when the descriptor's long at -4 is positive, a second
 * one carrying that long on the A5+0x1D04 stack, with the ROM word table
 * 0xCD954 entry selected by the stage selector at A5-0x6104). */
static void s_cd892(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];
    uint32_t a0, a1;
    uint32_t d2, d3;

    r->a[7] -= 4u;                                  /* 0x0CD892 bsr.w $cd73a */
    wr32(m, r->a[7], 0x0CD896u);
    s_cd73a(m, r);

    /* 0x0CD896 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0Cu));
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x10u));
    r->d[0] = set_word(r->d[0],
                       (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x1BC4u)));
    r->d[1] = set_word(r->d[1],
                       (uint16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x1BC6u)));
    if ((int16_t)r->d[0] >= 0x140)                  /* 0x0CD8A6 cmpi/bge */
        goto L_CD952;
    if ((int16_t)r->d[1] >= 0x00E8)                 /* 0x0CD8AE cmpi/bge */
        goto L_CD952;

    /* 0x0CD8B6 movea.l ([$44,a4],$4),a1 = mem32[mem32[a4+0x44] + 4] */
    a1 = rd32(m, rd32(m, a4 + 0x0044u) + 4u);
    r->a[1] = a1;

    /* 0x0CD8BE..0x0CD8C8: (word (a1+2) + 1) << 4 + d0, give up when <= 0 */
    d2 = (uint16_t)rd16(m, a1 + 2u);
    d2 = (uint16_t)(d2 + 1u);
    d2 = (uint16_t)(d2 << 4);
    d2 = (uint16_t)(d2 + (uint16_t)r->d[0]);
    if ((int16_t)d2 <= 0)                           /* 0x0CD8C8 ble */
        goto L_CD952;
    /* 0x0CD8CC..0x0CD8D4: (word (a1) + 1) << 4 + d1, give up when <= 0 */
    d2 = (uint16_t)rd16(m, a1);
    d2 = (uint16_t)(d2 + 1u);
    d2 = (uint16_t)(d2 << 4);
    d2 = (uint16_t)(d2 + (uint16_t)r->d[1]);
    if ((int16_t)d2 <= 0)                           /* 0x0CD8D4 ble */
        goto L_CD952;

    /* 0x0CD8D6 tst.w $1cfa(a5) : queue the block descriptor request */
    if (rd16(m, a5 + 0x1CFAu) != 0u) {
        a0 = rd32(m, a5 + 0x1D14u);                 /* 0x0CD8DC */
        a0 -= 2u; wr16(m, a0, 0u);                  /* 0x0CD8E0 */
        a0 -= 2u; wr16(m, a0, 0u);                  /* 0x0CD8E4 */
        a0 -= 2u; wr16(m, a0, rd16(m, a4 + 0x4Cu)); /* 0x0CD8E8 */
        a0 -= 2u; wr16(m, a0, (uint16_t)r->d[1]);   /* 0x0CD8EC */
        a0 -= 2u; wr16(m, a0, (uint16_t)r->d[0]);   /* 0x0CD8EE */
        a0 -= 2u; wr16(m, a0, 0u);                  /* 0x0CD8F0 */
        a0 -= 2u; wr16(m, a0, 0u);                  /* 0x0CD8F4 */
        a0 -= 4u; wr32(m, a0, a1);                  /* 0x0CD8F8 move.l a1,-(a0) */
        wr16(m, a5 + 0x1CFAu,                       /* 0x0CD8FA subq.w #$1 */
             (uint16_t)(rd16(m, a5 + 0x1CFAu) - 1u));
        wr32(m, a5 + 0x1D14u, a0);                  /* 0x0CD8FE */
        r->a[0] = a0;
    }

    /* 0x0CD902 move.l ([$44,a4],$fffc),d2 = mem32[mem32[a4+0x44] - 4] */
    d2 = rd32(m, rd32(m, a4 + 0x0044u) - 4u);
    if ((int32_t)d2 <= 0)                           /* 0x0CD90A ble */
        goto L_CD952;

    /* 0x0CD90C add.w ([$44,a4],$fff8),d0 = word at descriptor-8 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0]
             + rd16(m, rd32(m, a4 + 0x0044u) - 8u)));
    /* 0x0CD914 add.w ([$44,a4],$fffa),d1 = word at descriptor-6 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1]
             + rd16(m, rd32(m, a4 + 0x0044u) - 6u)));

    /* 0x0CD91C move.w -$6104(a5),d3 ; 0x0CD920 move.w (0xCD954,PC,D3.W*2),d3
     * (brief extension word 0x3232: D3.W, scale 2, disp +0x32 from 0xCD922) */
    d3 = set_word(r->d[3], rd16(m, a5 - 0x6104u));
    d3 = set_word(d3, rd16(m, 0x0CD954u + (uint32_t)((int32_t)(int16_t)d3 * 2)));
    r->d[3] = d3;
    if (rd16(m, a5 + 0x1CF2u) == 0u)                /* 0x0CD928 tst/beq */
        goto L_CD952;
    a0 = rd32(m, a5 + 0x1D04u);                     /* 0x0CD92E */
    a0 -= 2u; wr16(m, a0, 0u);                      /* 0x0CD932 */
    a0 -= 2u; wr16(m, a0, 0u);                      /* 0x0CD936 */
    a0 -= 2u; wr16(m, a0, (uint16_t)d3);            /* 0x0CD93A */
    a0 -= 2u; wr16(m, a0, (uint16_t)r->d[1]);       /* 0x0CD93C */
    a0 -= 2u; wr16(m, a0, (uint16_t)r->d[0]);       /* 0x0CD93E */
    a0 -= 2u; wr16(m, a0, 0u);                      /* 0x0CD940 */
    a0 -= 2u; wr16(m, a0, 0u);                      /* 0x0CD944 */
    a0 -= 4u; wr32(m, a0, d2);                      /* 0x0CD948 move.l d2,-(a0) */
    wr16(m, a5 + 0x1CF2u,                           /* 0x0CD94A subq.w #$1 */
         (uint16_t)(rd16(m, a5 + 0x1CF2u) - 1u));
    wr32(m, a5 + 0x1D04u, a0);                      /* 0x0CD94E */
    r->a[0] = a0;

L_CD952:
    r->a[7] += 4u;                                  /* 0x0CD952 rts */
}

/* 0x0CEA7A: falling / airborne step of the object at A4. A4+0x1A carries the
 * accumulated Y motion; the target Y (A4+0x16) decides the direction tested by
 * 0x0BD516, and when the object has reached it the step is cleared and the
 * object re-aims from the 0x0CEB12 two-word bounds table. */
static void s_cea7a(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];
    uint32_t d0, d1;
    uint16_t lo, hi, v;

    if (rd16(m, a4 + 0x04u) == 0u)                  /* 0x0CEA7A tst.w/beq */
        goto L_CEADC;

    /* 0x0CEA82 */
    d0 = set_word(r->d[0], rd16(m, a4 + 0x22u));
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0x1Eu)));
    r->d[0] = d0;
    wr16(m, a4 + 0x22u, 0u);                        /* 0x0CEA8A clr.w */
    wr16(m, a4 + 0x1Au, (uint16_t)d0);              /* 0x0CEA8E */
    if ((int16_t)(uint16_t)d0 < 0)                  /* 0x0CEA92 bmi */
        goto L_CEAAE;

    /* 0x0CEA94 d1 = 0x3A + word A4+0x10 ; d0 = word A4+0x0C */
    d1 = set_word(r->d[1], 0x003Au);
    d0 = set_word(d0, rd16(m, a4 + 0x0Cu));
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + rd16(m, a4 + 0x10u)));
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] -= 4u;                                  /* 0x0CEA9E jsr $bd516 */
    wr32(m, r->a[7], 0x0CEAA4u);
    (void)Ea_0BD516(m, r);
    if ((uint16_t)r->d[0] == 0u)                    /* 0x0CEAA4 beq */
        goto L_CEAC8;
    wr16(m, a4 + 0x0Au, 0xFFFFu);                   /* 0x0CEAA6 */
    goto L_CEADC;                                   /* 0x0CEAAC */

L_CEAAE:
    /* 0x0CEAAE d1 = 7 + word A4+0x10 ; d0 = word A4+0x0C */
    d1 = set_word(r->d[1], 0x0007u);
    d0 = set_word(r->d[0], rd16(m, a4 + 0x0Cu));
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + rd16(m, a4 + 0x10u)));
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] -= 4u;                                  /* 0x0CEAB8 jsr $bd516 */
    wr32(m, r->a[7], 0x0CEABEu);
    (void)Ea_0BD516(m, r);
    if ((uint16_t)r->d[0] == 0u)                    /* 0x0CEABE beq */
        goto L_CEAC8;
    wr16(m, a4 + 0x0Au, 0x0001u);                   /* 0x0CEAC0 */
    goto L_CEADC;                                   /* 0x0CEAC6 */

L_CEAC8:
    d0 = set_word(r->d[0], rd16(m, a4 + 0x10u));    /* 0x0CEAC8 */
    if ((uint16_t)d0 == rd16(m, a4 + 0x16u))        /* 0x0CEACC cmp/beq */
        goto L_CEADC;
    d0 = set_word(r->d[0], rd16(m, a4 + 0x1Au));    /* 0x0CEAD2 */
    wr16(m, a4 + 0x10u,                             /* 0x0CEAD6 add.w d0,$10(a4) */
         (uint16_t)(rd16(m, a4 + 0x10u) + (uint16_t)d0));
    r->d[0] = d0;
    r->a[7] += 4u;                                  /* 0x0CEADA rts */
    return;

L_CEADC:
    wr16(m, a4 + 0x1Eu, 0u);                        /* 0x0CEADC */
    wr16(m, a4 + 0x1Au, 0u);                        /* 0x0CEAE0 */
    wr16(m, a4 + 0x04u, 0u);                        /* 0x0CEAE4 */
    wr16(m, a4 + 0x06u, 0x0080u);                   /* 0x0CEAE8 */
    d0 = set_word(r->d[0], rd16(m, a4 + 0x10u));    /* 0x0CEAEE */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BCAu)));
    r->d[0] = d0;                                   /* 0x0CEAF2 */
    /* 0x0CEAF6 cmp2.w $CEB12(pc),d0: bounds (0xFFFF, 0x0000) are inverted, so
     * C is always set and the 0x0CEAFC bcc always goes to the rts. */
    lo = rd16(m, 0x0CEB12u);
    hi = rd16(m, 0x0CEB14u);
    v = (uint16_t)d0;
    if (!((v < lo) || (v > hi))) {                  /* 0x0CEAFC bcc */
        wr16(m, a4 + 0x0Au, 0x0001u);               /* 0x0CEAFE */
        if ((uint16_t)d0 < hi)                      /* 0x0CEB04 cmp/blt */
            goto L_CEB10;
        wr16(m, a4 + 0x0Au, 0xFFFFu);               /* 0x0CEB0A */
    }
L_CEB10:
    r->a[7] += 4u;                                  /* 0x0CEB10 rts */
}

/* 0x0CE028: object state dispatch -- A4+0x04 selects the moving (> 0), the
 * zero and the falling (< 0) branch. Returns -1 when the zero-state branch
 * would have to enter the two tracked objects' 0x0CEC04 jump table. */
static int s_ce028(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];
    int16_t st = (int16_t)rd16(m, a4 + 0x04u);

    if (st < 0) {                                   /* 0x0CE030 bmi */
        s_cea7a(m, r);                              /* 0x0CEA7A */
        return 0;
    }
    if (st > 0) {                                   /* 0x0CE034 bra $cea66 */
        r->a[7] -= 4u;                              /* 0x0CEA66 bsr $ce834 */
        wr32(m, r->a[7], 0x0CEA6Au);
        (void)Ea_0CE834(m, r);
        r->a[7] -= 4u;                              /* 0x0CEA6A bsr $cea7a */
        wr32(m, r->a[7], 0x0CEA6Eu);
        s_cea7a(m, r);
        r->a[7] += 4u;                              /* 0x0CEA6E rts: pops the
                                                     * 0x0CEA66 return address */
        return 0;
    }

    /* 0x0CEBD8: zero state -- count the step timer down, then either leave or
     * hand the object to 0x0CEDF6. */
    wr16(m, a4 + 0x06u, (uint16_t)(rd16(m, a4 + 0x06u) - 1u));
    if ((int16_t)rd16(m, a4 + 0x06u) > 0) {         /* 0x0CEBDC bgt */
        r->a[7] += 4u;                              /* 0x0CEC02 rts */
        return 0;
    }
    /* 0x0CEBE6 cmpa.l $42(a0),a4 with a0 = A5-0x842 ;
     * 0x0CEBEC cmpa.l $42(a1),a4 with a1 = A5+0x9A */
    if (a4 == rd32(m, a5 - 0x0842u + 0x42u)
        || a4 == rd32(m, a5 + 0x009Au + 0x42u)) {
        /* 0x0CEC04: the two tracked objects' jump table (not decompiled) */
        return -1;
    }
    push_word(m, r, rd16(m, a4 + 0x0Au));           /* 0x0CEBF2 move.w $a(a4),-(a7) */
    push_word(m, r, 0xFFFFu);                       /* 0x0CEBF6 move.w #$ffff,-(a7) */
    r->a[7] -= 4u;                                  /* 0x0CEBFC bsr $cedf6 */
    wr32(m, r->a[7], 0x0CEC00u);
    (void)Ea_0CEDF6(m, r);
    r->a[7] += 4u;                                  /* 0x0CEC00 addq.w #$4,a7 */
    r->a[7] += 4u;                                  /* 0x0CEC02 rts */
    return 0;
}

int Ea_0CDE96(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t sp = r->a[7];
    int rc;

    push_word(m, r, rd16(m, a4 + 0x0004u));         /* 0x0CDE96 move.w $4(a4),-(a7) */
    r->a[7] -= 4u;                                  /* 0x0CDE9A bsr.w $ce028 */
    wr32(m, r->a[7], 0x0CDE9Eu);
    rc = s_ce028(m, r);
    if (rc < 0) {
        r->a[7] += 2u;                              /* unwind the saved word */
        r->a[7] = sp + 4u;                          /* 0x0CDEAC rts */
        return -1;
    }
    r->a[7] -= 4u;                                  /* 0x0CDE9E bsr.w $cd892 */
    wr32(m, r->a[7], 0x0CDEA2u);
    s_cd892(m, r);
    wr16(m, a4 + 0x4Au, rd16(m, r->a[7]));          /* 0x0CDEA2 move.w (a7)+,$4a(a4) */
    r->a[7] += 2u;
    wr32(m, a4, 0x0CDEAEu);                         /* 0x0CDEA6 move.l #$cdeae,(a4) */
    r->a[7] = sp + 4u;                              /* 0x0CDEAC rts */
    return 0;
}
