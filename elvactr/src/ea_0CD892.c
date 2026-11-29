/* ROM 0x0CD892: refresh the object's floor-probe corners through 0x0CD73A,
 * then, if the object's biased screen position is inside the 0x140 x 0xE8
 * playfield and its shape words accept it, stage a 16-byte record (or two, when
 * the second slot is armed) on the descending queues at A5+0x1D14 / A5+0x1D04.
 * The queued position is tile-snapped through the 16-pixel grid and the sprite
 * id is looked up in the ROM table at 0x0CD954 with the index at A5-0x6104. */
#include "ea_auto.h"

/* 0x0BD642: same scroll bias and range checks as 0x0BD516, then walk the row
 * list at A5+0x988: the row offset word is read with D0.w, negated, and added
 * to the list base; the record is then the first 4-byte step whose limit word
 * is not below D1. D0 = the record's first word, A0 = the record after the
 * `adda.w (a0),a0` hop. Out of range: D0 = 0x7FFF and A0 = the 0x0BD5AE
 * sentinel. D2 is scratch and is restored. */
static void s0BD642(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t a0;
    uint16_t d0 = (uint16_t)r->d[0];
    uint16_t d1 = (uint16_t)r->d[1];
    uint16_t d2;

    push_word(m, r, (uint16_t)r->d[2]);             /* 0x0BD642 move.w d2,-(a7) */

    d0 = (uint16_t)(d0 - rd16(m, a5 + 0x0998u));    /* 0x0BD644 sub.w $998(a5),d0 */
    d0 = (uint16_t)((int16_t)d0 >> 2);              /* 0x0BD648 asr.w #2,d0 */
    if (d0 >= rd16(m, a5 + 0x099Cu))                /* 0x0BD64A cmp.w ; bcc */
        goto fail;

    d2 = (uint16_t)(d1 - rd16(m, a5 + 0x099Au));    /* 0x0BD650/0x0BD652 */
    d2 = (uint16_t)((int16_t)d2 >> 1);              /* 0x0BD656 asr.w #1,d2 */
    if (d2 >= rd16(m, a5 + 0x099Eu))                /* 0x0BD658 cmp.w ; bcc */
        goto fail;

    a0 = rd32(m, a5 + 0x0988u);                     /* 0x0BD65E movea.l $988(a5),a0 */
    d0 = rd16(m, a0 + 2u * (uint32_t)(int32_t)      /* 0x0BD662 move.w (a0,d0.w*2),d0 */
                     (int16_t)d0);
    d0 = (uint16_t)(0u - d0);                       /* 0x0BD666 neg.w d0 */
    a0 = a0 + (uint32_t)(int32_t)(int16_t)          /* 0x0BD668 adda.w -2(a0,d0.w*2),a0 */
         rd16(m, a0 - 2u + 2u * (uint32_t)(int32_t)(int16_t)d0);
    a0 -= 4u;                                       /* 0x0BD66C subq.w #4,a0 */
    do {
        a0 += 4u;                                   /* 0x0BD66E addq.w #4,a0 */
    } while ((int16_t)d1 > (int16_t)rd16(m, a0));   /* 0x0BD670 cmp.w (a0),d1 ; bgt */
    d0 = rd16(m, a0);                               /* 0x0BD674 move.w (a0)+,d0 */
    a0 += 2u;
    a0 = a0 + (uint32_t)(int32_t)(int16_t)rd16(m, a0); /* 0x0BD676 adda.w (a0),a0 */

    r->d[0] = set_word(r->d[0], d0);
    r->a[7] += 2u;                                  /* 0x0BD678 move.w (a7)+,d2 */
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x0BD67A rts */
    return;

fail:                                               /* 0x0BD67C */
    r->d[0] = set_word(r->d[0], 0x7FFFu);           /* 0x0BD67C move.w #$7fff,d0 */
    r->a[0] = 0x000BD5AEu;                          /* 0x0BD680 movea.l #$bd5ae,a0 */
    r->a[7] += 2u;                                  /* 0x0BD686 move.w (a7)+,d2 */
    r->a[7] += 4u;                                  /* 0x0BD688 rts */
}

/* One corner of 0x0CD73A. The first probe uses D1 = word(d1_off) - 1; when that
 * cell is solid the status word at flag_off becomes -1 and the corner is done.
 * A free cell clears flag_off and the ROM re-probes the same column one pixel
 * lower (D1 = word(d1_off), no -1); if that is free too the corner is done,
 * otherwise the floor record at the second point is fetched through 0x0BD642
 * and its two words replace the corner/status pair. */
static void sProbeCorner(const f3mem_t *m, f3regs_t *r, uint32_t a4,
                         uint32_t ret1, uint32_t ret2, uint32_t ret3,
                         uint16_t d0_off, int d0_add, uint16_t d1_off,
                         uint16_t flag_off,
                         uint16_t rec1_src, uint16_t rec1_dst,
                         uint16_t rec2_src, uint16_t rec2_dst)
{
    /* 0x0CD754..0x0CD766: D1 = word(d1_off)-1, D0 = word(d0_off)+add */
    r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, a4 + d1_off) - 1u));
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + d0_off) +
                                          (uint16_t)(int16_t)d0_add));
    push_long(m, r, ret1);                          /* jsr 0x0BD516 */
    Ea_0BD516(m, r);
    if ((uint16_t)r->d[0] != 0u) {                  /* beq not taken: solid */
        wr16(m, a4 + flag_off, 0xFFFFu);            /* move.w #$ffff,flag */
        return;                                     /* bra to the next corner */
    }

    wr16(m, a4 + flag_off, 0u);                     /* 0x0CD770 clr.w flag */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + d1_off)); /* D1 = word(d1_off) */
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + d0_off) +
                                          (uint16_t)(int16_t)d0_add));
    push_long(m, r, ret2);                          /* jsr 0x0BD516 again */
    Ea_0BD516(m, r);
    if ((uint16_t)r->d[0] == 0u)                    /* beq: still free */
        return;

    r->d[1] = set_word(r->d[1], rd16(m, a4 + d1_off));
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + d0_off) +
                                          (uint16_t)(int16_t)d0_add));
    push_long(m, r, ret3);                          /* jsr 0x0BD642 */
    s0BD642(m, r);
    wr16(m, a4 + rec1_dst, rd16(m, r->a[0] + rec1_src));
    wr16(m, a4 + rec2_dst, rd16(m, r->a[0] + rec2_src));
}

/* 0x0CD73A: rebuild the object's box at A4+0x24..+0x3C from the template at
 * A4+0x44 (0x0CD6EA) and floor-probe all four corners, unless the object has
 * both A4+0x4A and A4+0x4 words zero. */
static void s0CD73A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];

    if (rd16(m, a4 + 0x004Au) == 0u &&             /* 0x0CD73A tst.w $4a(a4) */
        rd16(m, a4 + 0x0004u) == 0u)               /* 0x0CD742 tst.w $4(a4) ; beq */
        goto done;

    push_long(m, r, 0x0CD74Cu);                    /* 0x0CD74A bsr.b 0x0CD6EA */
    Ea_0CD6EA(m, r);

    if (rd32(m, a4 + 0x0024u) != 0u)               /* 0x0CD74C tst.l $24(a4) ; beq */
        sProbeCorner(m, r, a4, 0x0CD766u, 0x0CD784u, 0x0CD796u,
                     0x0024u, -1, 0x002Cu, 0x0028u,
                     0x0000u, 0x0024u, 0x0004u, 0x0028u);

    sProbeCorner(m, r, a4, 0x0CD7B2u, 0x0CD7D0u, 0x0CD7E2u,   /* 0x0CD7A0 */
                 0x0034u, -1, 0x003Cu, 0x0038u,
                 0x0000u, 0x0034u, 0x0004u, 0x0038u);

    if (rd32(m, a4 + 0x0024u) != 0u)               /* 0x0CD7EC tst.l ; beq */
        sProbeCorner(m, r, a4, 0x0CD806u, 0x0CD824u, 0x0CD836u,
                     0x0026u, 1, 0x002Cu, 0x002Au,
                     0x0002u, 0x0026u, 0x0006u, 0x002Au);

    sProbeCorner(m, r, a4, 0x0CD854u, 0x0CD872u, 0x0CD884u,   /* 0x0CD842 */
                 0x0036u, 1, 0x003Cu, 0x003Au,
                 0x0002u, 0x0036u, 0x0006u, 0x003Au);

done:                                              /* 0x0CD890 rts */
    r->a[7] += 4u;
}

int Ea_0CD892(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4, a5, a1, p, a0;
    int16_t idx;

    push_long(m, r, 0x0CD896u);                    /* 0x0CD892 bsr.w 0x0CD73A */
    s0CD73A(m, r);

    a4 = r->a[4];
    a5 = r->a[5];

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x000Cu));  /* 0x0CD896 move.w $c(a4),d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x0010u));  /* 0x0CD89A move.w $10(a4),d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] -
                                           rd16(m, a5 + 0x1BC4u))); /* 0x0CD89E */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] -
                                           rd16(m, a5 + 0x1BC6u))); /* 0x0CD8A2 */

    if ((int16_t)(uint16_t)r->d[0] >= 0x140)       /* 0x0CD8A6 cmpi.w #$140 ; bge */
        goto done;
    if ((int16_t)(uint16_t)r->d[1] >= 0xE8)        /* 0x0CD8AE cmpi.w #$e8 ; bge */
        goto done;

    /* 0x0CD8B6 movea.l ([$44,a4],$4),a1: the shape pointer is read from
     * A4+0x44, then the operand itself at pointer+4 */
    p = rd32(m, a4 + 0x0044u);
    a1 = rd32(m, p + 4u);
    r->a[1] = a1;

    r->d[2] = set_word(r->d[2],                     /* 0x0CD8BE..0x0CD8C4 */
                       (uint16_t)(((uint16_t)(rd16(m, a1 + 2u) + 1u)) << 4));
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] +
                                           (uint16_t)r->d[0])); /* 0x0CD8C6 */
    if ((int16_t)(uint16_t)r->d[2] <= 0)            /* 0x0CD8C8 ble.w */
        goto done;

    r->d[2] = set_word(r->d[2],                     /* 0x0CD8CC..0x0CD8D0 */
                       (uint16_t)(((uint16_t)(rd16(m, a1) + 1u)) << 4));
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] +
                                           (uint16_t)r->d[1])); /* 0x0CD8D2 */
    if ((int16_t)(uint16_t)r->d[2] <= 0)            /* 0x0CD8D4 ble.b */
        goto done;

    if (rd16(m, a5 + 0x1CFAu) != 0u) {              /* 0x0CD8D6 tst.w $1cfa(a5) */
        a0 = rd32(m, a5 + 0x1D14u);                 /* 0x0CD8DC movea.l $1d14(a5),a0 */
        a0 -= 2u; wr16(m, a0, 0u);                  /* 0x0CD8E0 move.w #0,-(a0) */
        a0 -= 2u; wr16(m, a0, 0u);                  /* 0x0CD8E4 */
        a0 -= 2u; wr16(m, a0, rd16(m, a4 + 0x004Cu)); /* 0x0CD8E8 */
        a0 -= 2u; wr16(m, a0, (uint16_t)r->d[1]);   /* 0x0CD8EC move.w d1,-(a0) */
        a0 -= 2u; wr16(m, a0, (uint16_t)r->d[0]);   /* 0x0CD8EE move.w d0,-(a0) */
        a0 -= 2u; wr16(m, a0, 0u);                  /* 0x0CD8F0 */
        a0 -= 2u; wr16(m, a0, 0u);                  /* 0x0CD8F4 */
        a0 -= 4u; wr32(m, a0, a1);                  /* 0x0CD8F8 move.l a1,-(a0) */
        wr16(m, a5 + 0x1CFAu,                       /* 0x0CD8FA subq.w #1,$1cfa(a5) */
             (uint16_t)(rd16(m, a5 + 0x1CFAu) - 1u));
        wr32(m, a5 + 0x1D14u, a0);                  /* 0x0CD8FE move.l a0,$1d14(a5) */
        r->a[0] = a0;
    }

    /* 0x0CD902 move.l ([$44,a4],$fffc),d2 */
    r->d[2] = rd32(m, p - 4u);
    if ((int32_t)r->d[2] <= 0)                      /* 0x0CD90A ble.b */
        goto done;

    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] +
                                           rd16(m, p - 8u))); /* 0x0CD90C */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] +
                                           rd16(m, p - 6u))); /* 0x0CD914 */

    r->d[3] = set_word(r->d[3], rd16(m, a5 - 0x6104u)); /* 0x0CD91C */
    idx = (int16_t)(uint16_t)r->d[3];                    /* index * 2 */
    r->d[3] = set_word(r->d[3],                         /* 0x0CD920 */
                       rd16(m, 0xCD954u + (uint32_t)idx * 2u));
    /* 0x0CD924, 0x0CD926 nop */

    if (rd16(m, a5 + 0x1CF2u) != 0u) {              /* 0x0CD928 tst.w $1cf2(a5) */
        a0 = rd32(m, a5 + 0x1D04u);                 /* 0x0CD92E movea.l $1d04(a5),a0 */
        a0 -= 2u; wr16(m, a0, 0u);                  /* 0x0CD932 */
        a0 -= 2u; wr16(m, a0, 0u);                  /* 0x0CD936 */
        a0 -= 2u; wr16(m, a0, (uint16_t)r->d[3]);   /* 0x0CD93A move.w d3,-(a0) */
        a0 -= 2u; wr16(m, a0, (uint16_t)r->d[1]);   /* 0x0CD93C move.w d1,-(a0) */
        a0 -= 2u; wr16(m, a0, (uint16_t)r->d[0]);   /* 0x0CD93E move.w d0,-(a0) */
        a0 -= 2u; wr16(m, a0, 0u);                  /* 0x0CD940 */
        a0 -= 2u; wr16(m, a0, 0u);                  /* 0x0CD944 */
        a0 -= 4u; wr32(m, a0, r->d[2]);             /* 0x0CD948 move.l d2,-(a0) */
        wr16(m, a5 + 0x1CF2u,                       /* 0x0CD94A subq.w #1,$1cf2(a5) */
             (uint16_t)(rd16(m, a5 + 0x1CF2u) - 1u));
        wr32(m, a5 + 0x1D04u, a0);                  /* 0x0CD94E move.l a0,$1d04(a5) */
        r->a[0] = a0;
    }

done:                                              /* 0x0CD952 rts */
    r->a[7] += 4u;
    return 0;
}
