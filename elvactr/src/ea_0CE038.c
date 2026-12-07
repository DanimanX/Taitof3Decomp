/* ROM 0x0CE038: per-frame dispatcher of the elevator-door object at A4 on the
 * A4+4 state word: 0 runs 0x0CEBD8 (the countdown + platform contact), a
 * negative value runs the platform-cell step 0x0CEB18, anything else runs
 * 0x0CEA70 (0x0CE944 then 0x0CEB18). 0x0CEB18 puts the platform x at
 * A4+0x1A into motion, probes the pixel plane / strip table (0x0BD516,
 * 0x0BD5D8) and latches the direction word A4+0xA. 0x0CE944 decides whether
 * the ride may start, writing the scroll speed at A5+0x1BDC / A5+0x1BE0. */
#include "ea_auto.h"

/* bftst (a0){d0:1} at 0x0BD538: the bit offset is the column in D0 (dynamic), counted from the MSB of (a0). */
#define EA_MAP_BIT(m, a0, col) (rd8((m), (a0) + ((uint32_t)(uint16_t)(col) >> 3)) & (0x80u >> ((uint16_t)(col) & 7u)))

/* Low word of a data register: .w operations leave the upper half alone. */
static uint16_t w_of(uint32_t v)
{
    return (uint16_t)v;
}

/* 0x0BD516: 2x1 pixel-plane probe. D0.W = x, D1.W = y; D0.W becomes 0xFFFF
 * when the bit at (x,y) is set, else 0. A0 = the plane pointer. */
static void s_bd516(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->d[0] = set_word(r->d[0], (uint16_t)(w_of(r->d[0]) - rd16(m, a5 + 0x0998u)));
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)w_of(r->d[0]) >> 2)); /* 0x0BD51A asr.w */
    if (w_of(r->d[0]) >= rd16(m, a5 + 0x099Cu))          /* 0x0BD51C bcc.b $bd542 */
        goto L_BD542;
    r->d[1] = set_word(r->d[1], (uint16_t)(w_of(r->d[1]) - rd16(m, a5 + 0x099Au)));
    r->d[1] = set_word(r->d[1], (uint16_t)((int16_t)w_of(r->d[1]) >> 1)); /* 0x0BD526 asr.w */
    if (w_of(r->d[1]) >= rd16(m, a5 + 0x099Eu))          /* 0x0BD528 bcc.b $bd542 */
        goto L_BD542;
    {
        /* 0x0BD52E ext.l d0 ; 0x0BD530 movea.l $994(a5),a0 ;
         * 0x0BD534 adda.w (a0,d1.w*2),a0 */
        uint32_t a0 = rd32(m, a5 + 0x0994u);

        r->d[0] = (uint32_t)(int32_t)(int16_t)w_of(r->d[0]);
        a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0
              + (uint32_t)(int32_t)(int16_t)w_of(r->d[1]) * 2u);
        r->a[0] = a0;
        /* 0x0BD538 bftst (a0){0:1} ; 0x0BD53C sne.b d0 ; 0x0BD53E ext.w d0 */
        r->d[0] = set_word(r->d[0], (uint16_t)((EA_MAP_BIT(m, a0, r->d[0])) ? 0xFFFFu : 0x0000u));
    }
    r->a[7] += 4u;                                       /* 0x0BD540 rts */
    return;

L_BD542:
    r->d[0] = 0u;                                        /* 0x0BD542 moveq #$0,d0 */
    r->a[7] += 4u;                                       /* 0x0BD544 rts */
}

/* 0x0BD5F8: descend the strip table in A0 with the D0.W row index, stepping
 * forward while the record key is above D1.W (blt loop). Leaves D0.W = the row
 * key and A0 = the row record. */
static void bd_walk_below(const f3mem_t *m, f3regs_t *r, uint32_t a0)
{
    uint16_t d0w = (uint16_t)(0u - rd16(m, a0 + (uint32_t)(int32_t)(int16_t)w_of(r->d[0]) * 2u));

    r->d[0] = set_word(r->d[0], d0w);                    /* 0x0BD5F8 move.w ; neg.w */
    /* 0x0BD5FE adda.w -$2(a0,d0.w),a0 ; 0x0BD602 subq.w #$4,a0 */
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0
          + (uint32_t)(int32_t)(int16_t)d0w * 2u - 2u);
    a0 -= 4u;
    do {                                                 /* 0x0BD604 addq.w #$4,a0 */
        a0 += 4u;
    } while ((int16_t)w_of(r->d[1]) < (int16_t)rd16(m, a0)); /* 0x0BD606 blt.b */
    r->d[0] = set_word(r->d[0], rd16(m, a0));            /* 0x0BD60A move.w (a0)+,d0 */
    a0 += 2u;
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0);       /* 0x0BD60C adda.w (a0),a0 */
    r->a[0] = a0;
}

/* 0x0BD60E / 0x0BD678: pop the saved D2 word and return from the probe. */
static void bd_exit_pop(const f3mem_t *m, f3regs_t *r)
{
    r->d[2] = (r->d[2] & 0xFFFF0000u) | w_of(rd16(m, r->a[7]));
    r->a[7] += 2u;
    r->a[7] += 4u;                                       /* rts */
}

/* 0x0BD5D8: the swapped probe against strip table A5+0x984. */
static void s_bd5d8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    push_word(m, r, w_of(r->d[2]));                      /* 0x0BD5D8 move.w d2,-(a7) */
    r->d[0] = set_word(r->d[0], (uint16_t)(w_of(r->d[0]) - rd16(m, a5 + 0x0998u)));
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)w_of(r->d[0]) >> 2));
    if (w_of(r->d[0]) >= rd16(m, a5 + 0x099Cu))
        goto L_BD612;
    r->d[2] = set_word(r->d[2], w_of(r->d[1]));          /* 0x0BD5E6 move.w d1,d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)(w_of(r->d[2]) - rd16(m, a5 + 0x099Au)));
    r->d[2] = set_word(r->d[2], (uint16_t)((int16_t)w_of(r->d[2]) >> 1));
    if (w_of(r->d[2]) >= rd16(m, a5 + 0x099Eu))
        goto L_BD612;
    bd_walk_below(m, r, rd32(m, a5 + 0x0984u));          /* 0x0BD5F4 movea.l $984(a5),a0 */
    bd_exit_pop(m, r);                                   /* 0x0BD60E */
    return;

L_BD612:
    r->d[0] = set_word(r->d[0], 0x8000u);                /* 0x0BD612 move.w #$8000,d0 */
    r->a[0] = 0x000BD5AEu;                               /* 0x0BD616 */
    bd_exit_pop(m, r);                                   /* 0x0BD60E */
}


/* cmp2.w (addr),Dn: 1 when Dn is inside the SIGNED, inclusive {lo, hi} pair at
 * addr. The bounds of a PC-relative cmp2 sit after the instruction (see the
 * tables at 0xCE828 / 0xCE830 / 0xCE940 and 0xCEBD4). */
static int cmp2_inside(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea);
    int16_t hi = (int16_t)rd16(m, ea + 2u);

    return (int16_t)v >= lo && (int16_t)v <= hi;
}

/* 0x0CE944: platform ride gate. A4+0x1A/Z still armed ends the frame; D0 =
 * A4+0x16 - A5+0x1BCA selects the approach band. While A4+8 is positive the
 * routine probes the pixel plane (rising platform) or the strip table with
 * 0x0BD5D8 (0x38 and 0x3E ahead) to decide whether the ride may start, then
 * writes the scroll pair A5+0x1BDC/A5+0x1BE0. */
static void s_ce944(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t d0, d1;

    if (rd16(m, a4 + 0x1Au) != 0u)                   /* 0x0CE944 tst.w ; bne.w */
        goto L_A64;
    d0 = (uint16_t)(rd16(m, a4 + 0x16u) - rd16(m, a5 + 0x1BCAu)); /* 0x0CE94C/0x0CE950 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if ((int16_t)rd16(m, a4 + 0x08u) <= 0)           /* 0x0CE954 tst.w ; ble */
        goto L_9C2;
    if ((int16_t)rd16(m, a4 + 0x1Eu) >= 0) {         /* 0x0CE95A tst.w ; bmi */
        if (!cmp2_inside(m, 0x000CE940u, d0))        /* 0x0CE960 cmp2.w ; bcs */
            goto L_9CA;
        d1 = 0x003Au;                                /* 0x0CE968 moveq #$3a,d1 */
        d0 = rd16(m, a4 + 0x0Cu);                    /* 0x0CE96A */
        d1 = (uint16_t)(d1 + rd16(m, a4 + 0x10u));   /* 0x0CE96E */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        push_long(m, r, 0x0CE978u);                  /* 0x0CE972 jsr $bd516 */
        s_bd516(m, r);
        if (w_of(r->d[0]) != 0u)                     /* 0x0CE978 bne */
            goto L_9CA;
        goto L_A2C;                                  /* 0x0CE97A bra.w */
    }
    if (!cmp2_inside(m, 0x000CE830u, d0))            /* 0x0CE97E bcs */
        goto L_9CA;
    d1 = rd16(m, a4 + 0x10u);                        /* 0x0CE986 */
    d0 = rd16(m, a4 + 0x0Cu);                        /* 0x0CE98A */
    d1 = (uint16_t)(d1 + 0x0038u);                   /* 0x0CE98E addi.w #$38 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    push_long(m, r, 0x0CE998u);                      /* 0x0CE992 jsr $bd5d8 */
    s_bd5d8(m, r);
    if (w_of(r->d[0]) != 0x8000u)                    /* 0x0CE998 cmpi.w ; bne */
        goto L_9BA;
    d1 = rd16(m, a4 + 0x10u);                        /* 0x0CE99E */
    d0 = (uint16_t)(rd16(m, a4 + 0x0Cu) - 1u);       /* 0x0CE9A2/0x0CE9A6 */
    d1 = (uint16_t)(d1 + 0x003Eu);                   /* 0x0CE9A8 addi.w #$3e */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    push_long(m, r, 0x0CE9B2u);                      /* 0x0CE9AC jsr $bd5d8 */
    s_bd5d8(m, r);
    if (w_of(r->d[0]) == 0x8000u)                    /* 0x0CE9B2 cmpi.w ; beq */
        goto L_9CA;
    goto L_9C2;                                      /* 0x0CE9B8 bra */

L_9BA:
    d0 = (uint16_t)(w_of(r->d[0]) - 7u);             /* 0x0CE9BA subq.w #$7,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if (d0 == rd16(m, a4 + 0x10u))                   /* 0x0CE9BC cmp.w ; beq */
        goto L_9CA;

L_9C2:
    if (!cmp2_inside(m, 0x000CE828u, d0))            /* 0x0CE9C2 cmp2.w ; bcc */
        goto L_9E0;

L_9CA:
    wr16(m, a4 + 0x16u, rd16(m, a4 + 0x10u));        /* 0x0CE9CA move.w $10(a4),$16(a4) */
    wr16(m, a4 + 0x1Au, 0u);                         /* 0x0CE9D0 clr.w */
    wr16(m, a4 + 0x1Eu, 0u);                         /* 0x0CE9D4 clr.w */
    wr16(m, a4 + 0x22u, 0u);                         /* 0x0CE9D8 clr.w */
    goto L_A64;                                      /* 0x0CE9DC bra.w */

L_9E0:
    if ((int16_t)rd16(m, a4 + 0x1Eu) >= 0)           /* 0x0CE9E0 tst.w ; bpl.w */
        goto L_A64;
    if (!cmp2_inside(m, 0x000CE830u, d0))            /* 0x0CE9E8 bcs */
        goto L_9CA;
    d1 = rd16(m, a4 + 0x10u);                        /* 0x0CE9F0 */
    d0 = rd16(m, a4 + 0x0Cu);                        /* 0x0CE9F4 */
    d1 = (uint16_t)(d1 + 0x0038u);                   /* 0x0CE9F8 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    push_long(m, r, 0x0CEA02u);                      /* 0x0CE9FC jsr $bd5d8 */
    s_bd5d8(m, r);
    if (w_of(r->d[0]) != 0x8000u)                    /* 0x0CEA02 bne */
        goto L_A24;
    d1 = rd16(m, a4 + 0x10u);                        /* 0x0CEA08 */
    d0 = (uint16_t)(rd16(m, a4 + 0x0Cu) - 1u);       /* 0x0CEA0C/0x0CEA10 */
    d1 = (uint16_t)(d1 + 0x003Eu);                   /* 0x0CEA12 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    push_long(m, r, 0x0CEA1Cu);                      /* 0x0CEA16 jsr $bd5d8 */
    s_bd5d8(m, r);
    if (w_of(r->d[0]) == 0x8000u)                    /* 0x0CEA1C beq */
        goto L_9CA;
    goto L_A2C;                                      /* 0x0CEA22 bra */

L_A24:
    d0 = (uint16_t)(w_of(r->d[0]) - 7u);             /* 0x0CEA24 subq.w #$7,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if (d0 == rd16(m, a4 + 0x10u))                   /* 0x0CEA26 cmp.w ; beq */
        goto L_9CA;

L_A2C:
    if ((int16_t)rd16(m, a4 + 0x08u) <= 0)           /* 0x0CEA2C tst.w ; ble */
        goto L_A64;
    wr32(m, a5 + 0x1BDCu, 0x00380000u);              /* 0x0CEA32 */
    wr32(m, a5 + 0x1BE0u, 0x00010000u);              /* 0x0CEA3A */
    /* 0x0CEA42 tst.w $1e(a4) ; 0x0CEA46 spl.b d0 ; 0x0CEA48 andi.w #$1,d0 */
    d0 = (uint16_t)(((int16_t)rd16(m, a4 + 0x1Eu) >= 0) ? 0x00FFu : 0x0000u);
    d0 &= 0x0001u;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    d1 = rd16(m, a5 + 0x1BD4u);                      /* 0x0CEA4C */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    if (((r->d[1] >> d0) & 1u) != 0u)                /* 0x0CEA50 btst.l d0,d1 ; bne */
        goto L_A64;
    wr32(m, a5 + 0x1BDCu, 0xFFC80000u);              /* 0x0CEA54 */
    wr32(m, a5 + 0x1BE0u, 0xFFFF0000u);              /* 0x0CEA5C */

L_A64:
    r->a[7] += 4u;                                   /* 0x0CEA64 rts */
}

/* 0x0CEB18: platform-cell step. The pending offset A4+0x22 is added to
 * A4+0x1E, cleared, and latched as the step A4+0x1A; a rising step probes the
 * pixel plane at (A4+0xC, A4+0x10+0x3A), a falling one the strip table 0x38
 * and 0x3E ahead. The direction word A4+0xA becomes 1 or -1, and when the
 * step runs clear the state is disarmed and the scroll speed pair is set from
 * the A4+0x10 band. */
static void s_ceb18(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t d0, d1;

    d0 = (uint16_t)(rd16(m, a4 + 0x22u) + rd16(m, a4 + 0x1Eu)); /* 0x0CEB18/0x0CEB1C */
    wr16(m, a4 + 0x22u, 0u);                         /* 0x0CEB20 clr.w */
    wr16(m, a4 + 0x1Au, d0);                         /* 0x0CEB24 move.w d0,$1a(a4) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if ((int16_t)d0 < 0)                             /* 0x0CEB28 bmi.b */
        goto L_B44;
    d1 = 0x003Au;                                    /* 0x0CEB2A moveq #$3a,d1 */
    d0 = rd16(m, a4 + 0x0Cu);                        /* 0x0CEB2C */
    d1 = (uint16_t)(d1 + rd16(m, a4 + 0x10u));       /* 0x0CEB30 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    push_long(m, r, 0x0CEB3Au);                      /* 0x0CEB34 jsr $bd516 */
    s_bd516(m, r);
    if (w_of(r->d[0]) == 0u)                         /* 0x0CEB3A beq.b */
        goto L_B88;
    wr16(m, a4 + 0x0Au, 0xFFFFu);                    /* 0x0CEB3C */
    goto L_B9C;                                      /* 0x0CEB42 bra.b */

L_B44:
    d1 = rd16(m, a4 + 0x10u);                        /* 0x0CEB44 */
    d0 = rd16(m, a4 + 0x0Cu);                        /* 0x0CEB48 */
    d1 = (uint16_t)(d1 + 0x0038u);                   /* 0x0CEB4C addi.w #$38 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    push_long(m, r, 0x0CEB56u);                      /* 0x0CEB50 jsr $bd5d8 */
    s_bd5d8(m, r);
    if (w_of(r->d[0]) != 0x8000u)                    /* 0x0CEB56 cmpi.w ; bne */
        goto L_B78;
    d1 = rd16(m, a4 + 0x10u);                        /* 0x0CEB5C */
    d0 = (uint16_t)(rd16(m, a4 + 0x0Cu) - 1u);       /* 0x0CEB60/0x0CEB64 */
    d1 = (uint16_t)(d1 + 0x003Eu);                   /* 0x0CEB66 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    push_long(m, r, 0x0CEB70u);                      /* 0x0CEB6A jsr $bd5d8 */
    s_bd5d8(m, r);
    if (w_of(r->d[0]) == 0x8000u)                    /* 0x0CEB70 cmpi.w ; beq */
        goto L_B80;
    goto L_B88;                                      /* 0x0CEB76 bra */

L_B78:
    d0 = (uint16_t)(w_of(r->d[0]) - 7u);             /* 0x0CEB78 subq.w #$7,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if ((int16_t)d0 < (int16_t)rd16(m, a4 + 0x10u))  /* 0x0CEB7A cmp.w ; blt */
        goto L_B88;

L_B80:
    wr16(m, a4 + 0x0Au, 0x0001u);                    /* 0x0CEB80 */
    goto L_B9C;                                      /* 0x0CEB86 bra */

L_B88:
    d0 = rd16(m, a4 + 0x10u);                        /* 0x0CEB88 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if (d0 == rd16(m, a4 + 0x16u))                   /* 0x0CEB8C cmp.w ; beq */
        goto L_B9C;
    d0 = rd16(m, a4 + 0x1Au);                        /* 0x0CEB92 */
    wr16(m, a4 + 0x10u, (uint16_t)(rd16(m, a4 + 0x10u) + d0)); /* 0x0CEB96 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[7] += 4u;                                   /* 0x0CEB9A rts */
    return;

L_B9C:
    wr16(m, a4 + 0x1Eu, 0u);                         /* 0x0CEB9C */
    wr16(m, a4 + 0x1Au, 0u);                         /* 0x0CEBA0 */
    wr16(m, a4 + 0x04u, 0u);                         /* 0x0CEBA4 */
    wr16(m, a4 + 0x06u, 0x0080u);                    /* 0x0CEBA8 */
    d0 = (uint16_t)(rd16(m, a4 + 0x10u) - rd16(m, a5 + 0x1BCAu)); /* 0x0CEBAE/0x0CEBB2 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if (!cmp2_inside(m, 0x000CEBD4u, d0))            /* 0x0CEBB6 cmp2.w ; bcc */
        goto L_BD0;
    wr16(m, a4 + 0x0Au, 0x0001u);                    /* 0x0CEBBE */
    if ((int16_t)d0 < (int16_t)rd16(m, 0x000CEBD4u)) /* 0x0CEBC4 cmp.w ; blt */
        goto L_BD0;
    wr16(m, a4 + 0x0Au, 0xFFFFu);                    /* 0x0CEBCA */

L_BD0:
    r->a[7] += 4u;                                   /* 0x0CEBD0 rts */
}

/* 0x0CEA70: the platform ride, 0x0CE944 gate first. */
static void s_cea70(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0CEA74u);                      /* 0x0CEA70 bsr.w $ce944 */
    s_ce944(m, r);
    push_long(m, r, 0x0CEA78u);                      /* 0x0CEA74 bsr.w $ceb18 */
    s_ceb18(m, r);
    r->a[7] += 4u;                                   /* 0x0CEA78 rts */
}

/* 0x0CEBD8: the A4+6 contact countdown, then 0x0CEDF6 for the platform the
 * object rides. When A4 is one of the two lift objects the contact flags are
 * folded into a computed jump through the pointer table at 0xCEC5E, which is
 * not decompiled. */
static int s_cebd8(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a0, a1;
    uint16_t w;

    w = rd16(m, a4 + 0x06u);
    wr16(m, a4 + 0x06u, (uint16_t)(w - 1u));         /* 0x0CEBD8 subq.w #$1,$6(a4) */
    if ((int16_t)(uint16_t)(w - 1u) > 0)             /* 0x0CEBDC bgt.b */
        goto out;
    a0 = a5 - 0x842u;                                /* 0x0CEBDE lea.l -$842(a5),a0 */
    a1 = a5 + 0x009Au;                               /* 0x0CEBE2 lea.l $9a(a5),a1 */
    if (a4 == rd32(m, a0 + 0x42u))                   /* 0x0CEBE6 cmpa.l ; beq */
        goto L_C04;
    if (a4 == rd32(m, a1 + 0x42u))                   /* 0x0CEBEC cmpa.l ; beq */
        goto L_C04;
    push_word(m, r, rd16(m, a4 + 0x0Au));            /* 0x0CEBF2 move.w $a(a4),-(a7) */
    push_word(m, r, 0xFFFFu);                        /* 0x0CEBF6 move.w #$ffff,-(a7) */
    r->a[0] = a4;                                    /* 0x0CEBFA movea.l a4,a0 */
    push_long(m, r, 0x0CEC00u);                      /* 0x0CEBFC bsr.w $cedf6 */
    Ea_0CEDF6(m, r);
    r->a[7] += 4u;                                   /* 0x0CEC00 addq.w #$4,a7 */

out:
    r->a[7] += 4u;                                   /* 0x0CEC02 rts */
    return 0;

L_C04:
    /* 0x0CEC04..0x0CEC48 only runs when A4 is the lift object itself; it folds
     * the two contact flags into D1 and jumps through the pointer table at
     * 0xCEC5E + D1 (a computed dispatch this file does not decompile). */
    return -1;
}

int Ea_0CE038(const f3mem_t *m, f3regs_t *r)
{
    const uint16_t state = rd16(m, r->a[4] + 0x04u);

    if (state == 0u) {                               /* 0x0CE03C beq.w $cebd8 */
        if (s_cebd8(m, r) < 0)
            return -1;
        return 0;
    }
    if ((int16_t)state < 0) {                        /* 0x0CE040 bmi.w $ceb18 */
        s_ceb18(m, r);
        return 0;
    }
    s_cea70(m, r);                                   /* 0x0CE044 bra.w $cea70 */
    return 0;
}
