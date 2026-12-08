/* ROM 0x04E968: drafted by Strata (scripts/strata_game.py), bit-exact on its capture. */
/* ROM 0x04EA98: object state 0 — gravity/entry step: advance the vertical
 * position A4+0x0C by A4+0x1C; once it passes 0x9000 (still falling) switch to
 * sub-state 1 (A4+0x70) and arm the ground-impact flag A4+0x86 with the
 * landing animation table (0x47DEA, set 3/6), then continue in the shared
 * state-0 tick 0x4ECEC. */
#include "gl_auto.h"

/* 0x047DEA: initialise the 0x170(A4) animation record: frame counter -1,
 * script handler from the long table at 0x47ECC (D1.w), animation data
 * pointer from 0x47EEC (D0.w). */
static int sub_047DEA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3], a0;

    wr16(m, a3, 0xFFFFu);                   /* 0x047DEA move.w #$ffff,(a3) */
    wr32(m, a3 + 0x0Cu, rd32(m, 0x0047ECCu
           + (uint32_t)(int32_t)(int16_t)(r->d[1] & 0xFFFFu) * 4u)); /* 0x047DEE */
    a0 = rd32(m, 0x0047EECu
           + (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu) * 4u);  /* 0x047DF6 */
    r->a[0] = a0;
    wr32(m, a3 + 8u, rd32(m, a0));          /* 0x047DFC move.l (a0)+,$8(a3) */
    a0 += 4u;
    wr16(m, a3 + 2u, rd16(m, a0));          /* 0x047E00 move.w (a0)+,$2(a3) */
    a0 += 2u;
    wr32(m, a3 + 4u, a0);                   /* 0x047E04 move.l a0,$4(a3) */
    r->a[0] = a0;
    r->a[7] += 4u;                          /* 0x047E08 rts */
    return 0;
}

/* 0x0308A4: set the sprite slot byte of every bit in D0 (D2 slots, stride 0x1C0). */
static void sub_0308A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint16_t d1 = 0;
    uint16_t d2 = (uint16_t)r->d[2];

    for (;;) {
        if (((r->d[0] >> (d1 & 31u)) & 1u) != 0u)   /* 0x0308A6 btst.l d1,d0 */
            wr8(m, a1, 0xFFu);                      /* 0x0308AA st.b (a1) */
        a1 += 0x1C0u;                               /* 0x0308AC lea.l $1c0(a1),a1 */
        d1 = (uint16_t)(d1 + 1u);                   /* 0x0308B0 addq.w #$1,d1 */
        if (d1 >= d2)                               /* 0x0308B2 cmp.w d2,d1 ; bcs */
            break;
    }
    r->a[1] = a1;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->a[7] += 4u;                                  /* 0x0308B6 rts */
}

/* 0x030880: release the object's collision layers and zero A4+0x3C. */
static int sub_030880(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[4] + 0x3Cu;
    uint8_t d0;

    r->a[0] = a0;                                   /* 0x030880 lea.l $3c(a4),a0 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 8u;         /* 0x030884 moveq #$8,d2 */
    d0 = rd8(m, a0);                                /* 0x030886 move.b (a0),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
    if (d0 != 0u) {
        r->a[1] = a5 + 0x464Au;                     /* 0x03088A lea.l $464a(a5),a1 */
        push_long(m, r, 0x030892u);                 /* 0x03088E jsr $308a4(pc) */
        sub_0308A4(m, r);
    }
    d0 = rd8(m, a0 + 2u);                           /* 0x030892 move.b $2(a0),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
    if (d0 != 0u) {
        r->a[1] = a5 + 0x544Au;                     /* 0x030898 lea.l $544a(a5),a1 */
        push_long(m, r, 0x0308A0u);                 /* 0x03089C jsr $308a4(pc) */
        sub_0308A4(m, r);
    }
    wr32(m, a0, 0u);                                /* 0x0308A0 clr.l (a0) */
    r->a[7] += 4u;                                  /* 0x0308A2 rts */
    return 0;
}

/* 0x025B6A: probe the 2x2 tilemap cells at 0x616000 for (D0,D1). Returns
 * non-zero when the final probe hits a solid tile (the Z flag of the ROM's
 * closing tst.w), which is what the caller's bne tests. */
static int sub_025B6A_bne(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t scale_b;
    uint16_t d0w, d1w, d2w;
    int nz;

    scale_b = rd8(m, a5 - 0x7F2Eu);                 /* 0x025B6A move.b -$7f2e(a5),d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | scale_b;
    if (scale_b != 0u) {                            /* 0x025B6C beq.b $25b82 */
        int16_t f = (int16_t)(0x100 - (int16_t)scale_b);
        r->d[2] = set_word(r->d[2], (uint16_t)f);
        r->d[0] = (uint32_t)(((int32_t)(int16_t)r->d[0] * (int32_t)f) >> 8);
        r->d[1] = (uint32_t)(((int32_t)(int16_t)r->d[1] * (int32_t)f) >> 8);
    }

    d0w = (uint16_t)r->d[0] + 0x68u;                /* 0x025B82..0x025B92 */
    d1w = (uint16_t)r->d[1] + 0x98u;
    d0w = (uint16_t)(((d0w + rd16(m, a5 - 0x40F2u)) << 4) & 0x1F00u);
    d1w = (uint16_t)((((int16_t)(d1w + rd16(m, a5 - 0x40F0u))) >> 2) & 0x00FCu);

    r->a[2] = 0x616000u;                            /* 0x025B9E lea.l $616000.l,a2 */

    d2w = (uint16_t)(d0w + d1w);                    /* 0x025BA6 add.w d1,d2 */
    if (rd16(m, r->a[2] + 2u + (int32_t)(int16_t)d2w) == 0u)
        goto done;                                  /* 0x025BAC beq.b $25bdc */
    d1w = (uint16_t)((d1w + 4u) & 0x00FCu);         /* 0x025BAE..0x025BB4 */
    d2w = (uint16_t)(d0w + d1w);
    if (rd16(m, r->a[2] + 2u + (int32_t)(int16_t)d2w) == 0u)
        goto done;
    d0w = (uint16_t)((d0w + 0x100u) & 0x1F00u);     /* 0x025BBE..0x025BC6 */
    d2w = (uint16_t)(d0w + d1w);
    if (rd16(m, r->a[2] + 2u + (int32_t)(int16_t)d2w) == 0u)
        goto done;
    d1w = (uint16_t)((d1w - 4u) & 0x00FCu);         /* 0x025BD0..0x025BD6 */
    d0w = (uint16_t)(d0w + d1w);
    /* 0x025BD8 tst.w $2(a2,d0.w) */
    if (rd16(m, r->a[2] + 2u + (int32_t)(int16_t)d0w) != 0u) {
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], d1w);
        r->d[2] = set_word(r->d[2], d2w);
        r->a[7] += 4u;                              /* 0x025BDC rts */
        return 1;
    }
done:
    nz = 0;
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->a[7] += 4u;                                  /* 0x025BDC rts */
    return nz;
}

static int sub_04ECEC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    /* 0x04ECEC move.w #$22,d0 ; 0x04ECF0 cmpi.l #$10000,$10(a4) ; ble.b $4ecfe */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0022u;
    if ((int32_t)rd32(m, a4 + 0x10u) > 0x00010000) {
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((r->d[0] & 0xFFFFu) + 0x80u);
    }
    wr16(m, a4 + 0x46u, (uint16_t)r->d[0]);         /* 0x04ECFE move.w d0,$46(a4) */

    push_long(m, r, 0x04ED08u);                     /* 0x04ED02 jsr $30798.l */
    Gl_030798(m, r);
    /* 0x04ED08 tst.w d1 ; beq.b $4ed26 */
    if ((r->d[1] & 0xFFFFu) != 0u) {
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu);  /* 0x04ED0C move.w d1,d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | ((r->d[0] & 0xFFFFu) & 0x3FFFu); /* 0x04ED0E */
        w = (uint16_t)(rd16(m, a4 + 0x36u) - (r->d[0] & 0xFFFFu));          /* 0x04ED12 */
        wr16(m, a4 + 0x36u, w);
        if ((int16_t)w < 0)                         /* 0x04ED16 bmi.w $4edb6 */
            return -1;                              /* teardown path (0x308B8/0x3AF2A) not modelled */
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0)       /* 0x04ED1A tst.w $3a(a4) ; bpl.b $4ed26 */
            wr16(m, a4 + 0x3Au, 1u);                /* 0x04ED20 move.w #$1,$3a(a4) */
    }

    /* 0x04ED26 move.w $46(a4),d3
     * 0x04ED2A tst.w $3a(a4) ; bmi.b $4ed38
     * 0x04ED30 subq.w #$1,$3a(a4) ; bmi.b $4ed38 ; 0x04ED36 moveq #$2,d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);
    if ((int16_t)rd16(m, a4 + 0x3Au) >= 0) {
        w = (uint16_t)(rd16(m, a4 + 0x3Au) - 1u);
        wr16(m, a4 + 0x3Au, w);
        if ((int16_t)w >= 0)
            r->d[3] = 2u;
    }

    /* 0x04ED38 lea.l $c1ac8.l,a0 ; 0x04ED3E movem.l $8(a4),d0-d2
     * 0x04ED44 moveq #$0,d5 ; 0x04ED46 move.b $74(a4),d5
     * 0x04ED4A addq.b #$8,d5 ; 0x04ED4C lsr.b #$4,d5 */
    r->a[0] = 0x000C1AC8u;
    r->d[0] = rd32(m, a4 + 8u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[5] = (uint32_t)(uint8_t)(rd8(m, a4 + 0x74u) + 8u) & 0xFFu;   /* move.b/addq.b */
    r->d[5] = (r->d[5] >> 4) & 0x0Fu;                                  /* lsr.b #$4 */
    push_long(m, r, 0x04ED54u);                     /* 0x04ED4E jsr $29bd8.l */
    Gl_029BD8(m, r);
    /* 0x04ED54 move.w d0,$24(a4) ; 0x04ED58 move.w d1,$26(a4) ; 0x04ED5C move.w d4,$44(a4) */
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    wr16(m, a4 + 0x44u, (uint16_t)r->d[4]);

    /* 0x04ED60 move.l $8(a4),d0 ; 0x04ED64 move.l $c(a4),d1 */
    r->d[0] = rd32(m, a4 + 8u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    push_long(m, r, 0x04ED6Cu);                     /* 0x04ED68 jsr $4eeb0(pc) */
    Gl_04EEB0(m, r);
    if ((r->d[0] & 0xFFFFu) != 0u) {                /* 0x04ED6C bne.w $4edce */
        push_long(m, r, 0x04EDD4u);                 /* 0x04EDCE jsr $30880.l */
        sub_030880(m, r);
        wr16(m, a4, 0u);                            /* 0x04EDD4 clr.w (a4) */
        r->a[7] += 4u;                              /* 0x04EDD6 rts */
        return 0;
    }

    /* 0x04ED70 cmpi.l #$10000,$10(a4) ; ble.b $4ed8a */
    if ((int32_t)rd32(m, a4 + 0x10u) > 0x00010000) {
        /* 0x04ED7A move.w $24(a4),d0 ; 0x04ED7E move.w $26(a4),d1 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x24u);
        r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x26u);
        push_long(m, r, 0x04ED88u);                 /* 0x04ED82 jsr $25b6a.l */
        if (sub_025B6A_bne(m, r) != 0)
            { r->a[7] += 4u; return 0; }            /* 0x04ED88 bne.b $4edb4 ; rts */
    }

    /* 0x04ED8A move.w $24(a4),d0 ; 0x04ED8E move.w $26(a4),d1
     * 0x04ED92 move.w #$4,d2 ; 0x04ED96 move.w $44(a4),d4 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x24u);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x26u);
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 4u;
    r->d[4] = (r->d[4] & 0xFFFF0000u) | rd16(m, a4 + 0x44u);
    push_long(m, r, 0x04EDA0u);                     /* 0x04ED9A jsr $3058a.l */
    Gl_03058A(m, r);
    /* 0x04EDA0 move.l $3c(a4),d0 ; 0x04EDA4 andi.l #$ff00ff00,d0 ; 0x04EDAA tst.l d0 */
    r->d[0] = rd32(m, a4 + 0x3Cu) & 0xFF00FF00u;
    if (r->d[0] != 0u) {
        wr16(m, a4 + 0x84u, 1u);                    /* 0x04EDAE move.w #$1,$84(a4) */
    }
    r->a[7] += 4u;                                  /* 0x04EDB4 rts */
    return 0;
}

static int sub_04EA98(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x04EA98 move.l $1c(a4),d0 ; 0x04EA9C add.l d0,$c(a4) */
    r->d[0] = rd32(m, a4 + 0x1Cu);
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]);

    /* 0x04EAA0 cmpi.l #$9000,$c(a4) ; bgt.b $4eac2 */
    if ((int32_t)rd32(m, a4 + 0x0Cu) <= 0x00009000) {
        /* 0x04EAAA addq.w #$1,$70(a4) */
        wr16(m, a4 + 0x70u, (uint16_t)(rd16(m, a4 + 0x70u) + 1u));
        /* 0x04EAAE move.w #$1,$86(a4) */
        wr16(m, a4 + 0x86u, 1u);
        /* 0x04EAB4 moveq #$3,d0 ; 0x04EAB6 moveq #$6,d1 ; 0x04EAB8 lea.l $170(a4),a3 */
        r->d[0] = 3u;
        r->d[1] = 6u;
        r->a[3] = a4 + 0x170u;
        push_long(m, r, 0x04EAC2u);                 /* 0x04EABC jsr $47dea.l */
        if (sub_047DEA(m, r) != 0)
            return -1;
    }

    /* 0x04EAC2 bra.w $4ecec */
    return sub_04ECEC(m, r);
}

/* 0x03A3B8: allocate a 0x180-byte effect-pool slot (0x414208 forward /
 * 0x418A08 backward, toggled by A5+0x6209) from the handler table at
 * 0x3904C indexed by D3.w; A1 = slot or 0. D7 saved. */
static int sub_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t d7;
    uint8_t nb;

    push_long(m, r, r->d[7]);               /* 0x03A3B8 move.l d7,-(a7) */
    nb = (uint8_t)~rd8(m, a5 + 0x6209u);    /* 0x03A3BA not.b $6209(a5) */
    wr8(m, a5 + 0x6209u, nb);
    if ((nb & 0x80u) != 0u) {               /* 0x03A3BE bmi.b $3a3de */
        a1 = 0x00418A08u;
        d7 = 0x2Fu;
        for (;;) {
            a1 -= 0x180u;
            if (rd16(m, a1) == 0u)
                goto alloc;
            d7 = (uint16_t)(d7 - 1u);
            if (d7 == 0xFFFFu)
                break;
        }
    } else {
        a1 = 0x00414208u;
        d7 = 0x2Fu;
        for (;;) {
            if (rd16(m, a1) == 0u)
                goto alloc;
            a1 += 0x180u;
            d7 = (uint16_t)(d7 - 1u);
            if (d7 == 0xFFFFu)
                break;
        }
    }
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[1] = 0u;
    r->a[7] += 4u;
    return 0;
alloc:
    wr16(m, a1, (uint16_t)r->d[3]);         /* 0x03A3FC move.w d3,(a1) */
    wr32(m, a1 + 4u, rd32(m, 0x003904Cu
                            + (uint32_t)(int32_t)(int16_t)(r->d[3] & 0xFFFFu) * 4u)); /* 0x03A3FE */
    wr32(m, a1 + 8u, r->d[0]);              /* 0x03A406 movem.l d0-d2,$8(a1) */
    wr32(m, a1 + 0x0Cu, r->d[1]);
    wr32(m, a1 + 0x10u, r->d[2]);
    wr32(m, a1 + 0x40u, r->d[4]);           /* 0x03A40C move.l d4,$40(a1) */
    wr32(m, a1 + 0x3Cu, 0u);                /* 0x03A410 clr.l $3c(a1) */
    wr16(m, a1 + 0x34u, 0u);                /* 0x03A414 clr.w $34(a1) */
    wr16(m, a1 + 0x3Au, 0u);                /* 0x03A418 clr.w $3a(a1) */
    wr16(m, a1 + 0x24u, 0x07FFu);           /* 0x03A41C */
    wr16(m, a1 + 0x26u, 0x07FFu);           /* 0x03A422 */
    r->d[7] = rd32(m, r->a[7]);             /* 0x03A428 move.l (a7)+,d7 */
    r->a[7] += 4u;
    r->a[1] = a1;
    r->a[7] += 4u;                          /* 0x03A42C rts */
    return 0;
}

/* 0x04EED0: spawn the periodic shadow sprite (see gl_04EED0.c). */
static int sub_04EED0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d4;
    uint16_t d2;

    if (rd8(m, a4 + 0x8Bu) != 0u) {         /* 0x04EED0 tst.b $8b(a4) ; beq */
        wr8(m, a4 + 0x8Bu, (uint8_t)(rd8(m, a4 + 0x8Bu) - 1u)); /* 0x04EED6 subq.b */
        r->a[7] += 4u;                      /* 0x04EF4A rts */
        return 0;
    }
    wr8(m, a4 + 0x8Bu, rd8(m, a4 + 0x8Cu)); /* 0x04EEDE move.b $8c(a4),$8b(a4) */
    d2 = 0;                                 /* 0x04EEE4 moveq #$0,d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a5 - 0x7F0Au); /* 0x04EEE6 */
    for (;;) {
        r->d[1] = (r->d[1] >> 3) | (r->d[1] << 29);          /* 0x04EEEA ror.l #3,d1 */
        d4 = (r->d[1] & 0xFFFF0000u)
           | (uint16_t)((r->d[1] & 0xFFFFu) + rd16(m, a4 + 2u)); /* 0x04EEEC..0x04EEEE */
        d4 &= 0x0000007Fu;                  /* 0x04EEF2 andi.l #$7f,d4 */
        r->d[4] = d4;
        r->d[0] = (r->d[0] & 0xFFFFFF00u)
                | (uint8_t)(rd8(m, a4 + 0x8Au) - (d4 & 0xFFu)); /* 0x04EEF8..0x04EEFC */
        if ((r->d[0] & 0x80u) != 0u) {      /* 0x04EEFE bpl */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(0u - (r->d[0] & 0xFFu)); /* 0x04EF00 */
        }
        if ((uint8_t)r->d[0] >= 0x15u)      /* 0x04EF02 cmpi.b #$15 ; bge */
            break;
        d2 = (uint16_t)(d2 + 1u);           /* 0x04EF08 addq.w #1,d2 */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
        if ((int16_t)d2 >= 4)               /* 0x04EF0A cmpi.w #4,d2 ; bge */
            break;
    }
    d4 = r->d[4] & 0x7Fu;
    wr8(m, a4 + 0x8Au, (uint8_t)d4);        /* 0x04EF12 move.b d4,$8a(a4) */
    d4 = (d4 & 0xFFFF0000u) | (uint16_t)(int16_t)(int8_t)d4;      /* 0x04EF16 ext.w d4 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (d4 & 0xFFFFu);           /* 0x04EF18 */
    d4 = (d4 & 0xFFFF0000u) | (uint16_t)((d4 & 0xFFFFu) + (d4 & 0xFFFFu)); /* 0x04EF1A */
    d4 = (d4 & 0xFFFF0000u) | (uint16_t)((d4 & 0xFFFFu) + (r->d[3] & 0xFFFFu)); /* 0x04EF1C */
    d4 = (d4 & 0xFFFF0000u) | (uint16_t)((int16_t)(d4 & 0xFFFFu) >> 2); /* 0x04EF1E */
    d4 = (d4 & 0xFFFFFF00u) | (uint8_t)((d4 & 0xFFu) - 0x2Fu);    /* 0x04EF20 */
    d4 = (d4 & 0xFFFFFF00u) | (uint8_t)((d4 & 0xFFu) + 0x40u);    /* 0x04EF24 */
    d4 = (d4 << 16) | (d4 >> 16);                                 /* 0x04EF28 swap d4 */
    d4 = (d4 & 0xFFFFFF00u) | 0x04u;                              /* 0x04EF2A */
    r->d[4] = d4;
    r->d[0] = rd32(m, a4 + 8u);             /* 0x04EF2E movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[0] += 0u;                          /* 0x04EF34 addi.l #$0,d0 */
    r->d[1] += 0x00000E00u;                 /* 0x04EF3A addi.l #$e00,d1 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x002Au; /* 0x04EF40 move.w #$2a,d3 */
    push_long(m, r, 0x04EF4Au);             /* 0x04EF44 jsr $3a3b8 */
    (void)sub_03A3B8(m, r);
    r->a[7] += 4u;                          /* 0x04EF4A rts */
    return 0;
}

/* 0x04EDD8: shared "walking" block: refresh the collision height, pick the
 * sprite frame, draw it and tear the object down when it leaves the screen. */
static int sub_04EDD8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a0;
    uint16_t w;

    /* 0x04EDD8 move.w #$1c,$46(a4) */
    wr16(m, a4 + 0x46u, 0x001Cu);
    push_long(m, r, 0x04EDE4u);             /* 0x04EDDE jsr $25632.l */
    Gl_025632(m, r);
    /* 0x04EDE4 move.w d1,d0 ; beq.b $4ee02 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu);
    if ((r->d[0] & 0xFFFFu) != 0u) {
        /* 0x04EDE8 andi.w #$3fff,d0 ; 0x04EDEC sub.w d0,$36(a4) */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | ((r->d[0] & 0xFFFFu) & 0x3FFFu);
        w = (uint16_t)(rd16(m, a4 + 0x36u) - (r->d[0] & 0xFFFFu));
        wr16(m, a4 + 0x36u, w);
        if ((int16_t)w < 0)                 /* 0x04EDF0 bmi.w $4ee88 */
            return -1;                      /* destroy path uses 0x3AD4A (not translated) */
        /* 0x04EDF4 tst.w $3a(a4) ; bpl.b $4ee22 */
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0) {
            wr16(m, a4 + 0x3Au, 1u);        /* 0x04EDFA move.w #$1,$3a(a4) */
        }
    } else {
        push_long(m, r, 0x04EE08u);         /* 0x04EE02 jsr $30798.l */
        Gl_030798(m, r);
        /* 0x04EE08 move.w d1,d0 ; beq.b $4ee22 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu);
        if ((r->d[0] & 0xFFFFu) != 0u) {
            /* 0x04EE0C andi.w #$3fff,d0 ; 0x04EE10 sub.w d0,$36(a4) */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | ((r->d[0] & 0xFFFFu) & 0x3FFFu);
            w = (uint16_t)(rd16(m, a4 + 0x36u) - (r->d[0] & 0xFFFFu));
            wr16(m, a4 + 0x36u, w);
            if ((int16_t)w < 0)             /* 0x04EE14 bmi.b $4edb6 */
                return -1;                  /* destroy path (0x4EDB6) not modelled here */
            /* 0x04EE16 tst.w $3a(a4) ; bpl.b $4ee22 */
            if ((int16_t)rd16(m, a4 + 0x3Au) < 0) {
                wr16(m, a4 + 0x3Au, 1u);    /* 0x04EE1C move.w #$1,$3a(a4) */
            }
        }
    }

    /* 0x04EE22 move.w $46(a4),d3 ; 0x04EE26 tst.w $3a(a4) ; bmi.b $4ee34 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);
    if ((int16_t)rd16(m, a4 + 0x3Au) >= 0) {
        w = (uint16_t)(rd16(m, a4 + 0x3Au) - 1u);   /* 0x04EE2C subq.w #$1,$3a(a4) */
        wr16(m, a4 + 0x3Au, w);
        if ((int16_t)w < 0)                 /* 0x04EE30 bmi.b $4ee34 */
            goto frame;
        r->d[3] = 2u;                       /* 0x04EE32 moveq #$2,d3 */
    }
frame:
    /* 0x04EE34 lea.l $c1aba.l,a0 */
    a0 = 0x000C1ABAu;
    r->a[0] = a0;
    /* 0x04EE3A movem.l $8(a4),d0-d2 */
    r->d[0] = rd32(m, a4 + 8u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    /* 0x04EE40 moveq #$0,d5 ; 0x04EE42 move.b $78(a4),d5 */
    r->d[5] = rd8(m, a4 + 0x78u);
    push_long(m, r, 0x04EE4Cu);             /* 0x04EE46 jsr $2da84.l */
    Gl_02DA84(m, r);
    /* 0x04EE4C move.w d0,$24(a4) ; 0x04EE50 move.w d1,$26(a4) ; 0x04EE54 move.w d4,$44(a4) */
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    wr16(m, a4 + 0x44u, (uint16_t)r->d[4]);
    /* 0x04EE58 addi.w #$80,d0 ; 0x04EE5C cmpi.w #$100,d0 ; bhi.w $4eea6 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((r->d[0] & 0xFFFFu) + 0x80u);
    if ((uint16_t)r->d[0] > 0x0100u) {
        push_long(m, r, 0x04EEACu);         /* 0x04EEA6 jsr $30880.l */
        sub_030880(m, r);
        wr16(m, a4, 0u);                    /* 0x04EEAC clr.w (a4) */
        r->a[7] += 4u;                      /* 0x04EEAE rts */
        return 0;
    }
    /* 0x04EE64 addi.w #$b8,d1 ; 0x04EE68 cmpi.w #$170,d1 ; bhi.w $4eea6 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((r->d[1] & 0xFFFFu) + 0x00B8u);
    if ((uint16_t)r->d[1] > 0x0170u) {
        push_long(m, r, 0x04EEACu);         /* 0x04EEA6 jsr $30880.l */
        sub_030880(m, r);
        wr16(m, a4, 0u);                    /* 0x04EEAC clr.w (a4) */
        r->a[7] += 4u;                      /* 0x04EEAE rts */
        return 0;
    }
    /* 0x04EE70 move.w $24(a4),d0 ; 0x04EE74 move.w $26(a4),d1
     * 0x04EE78 move.w #$4,d2 ; 0x04EE7C move.w $44(a4),d4 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x24u);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x26u);
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 4u;
    r->d[4] = (r->d[4] & 0xFFFF0000u) | rd16(m, a4 + 0x44u);
    push_long(m, r, 0x04EE86u);             /* 0x04EE80 jsr $30738.l */
    Gl_030738(m, r);
    r->a[7] += 4u;                          /* 0x04EE86 rts */
    return 0;
}

static int sub_04EC82(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x04EC82 cmpi.w #$1,$72(a4) ; beq.b $4ecb8 */
    if ((uint16_t)rd16(m, a4 + 0x72u) == 1u) {
        push_long(m, r, 0x04ECBCu);         /* 0x04ECB8 jsr $4eed0(pc) */
        if (sub_04EED0(m, r) != 0)
            return -1;
        /* 0x04ECBC addq.w #$1,$7a(a4) ; 0x04ECC0 cmpi.w #$32,$7a(a4) ; bne.b $4ece0 */
        uint16_t w = (uint16_t)(rd16(m, a4 + 0x7Au) + 1u);
        wr16(m, a4 + 0x7Au, w);
        if (w == 0x0032u)
            wr16(m, a4 + 0x72u, (uint16_t)(rd16(m, a4 + 0x72u) + 1u)); /* 0x04ECC8 addq.w #$1,$72(a4) */
    } else if ((uint16_t)rd16(m, a4 + 0x72u) == 2u) {
        /* 0x04ECCE subi.w #$30,$78(a4) ; 0x04ECD4 cmpi.w #$0,$78(a4) ; bne.b $4ece0 */
        uint16_t w = (uint16_t)(rd16(m, a4 + 0x78u) - 0x30u);
        wr16(m, a4 + 0x78u, w);
        if (w == 0u)
            wr16(m, a4 + 0x72u, (uint16_t)(rd16(m, a4 + 0x72u) + 1u)); /* 0x04ECDC addq.w #$1,$72(a4) */
    } else if ((uint16_t)rd16(m, a4 + 0x72u) == 3u) {
        /* 0x04EC92 cmpi.w #$3,$72(a4) ; beq.b $4ece0 */
    } else {
        /* 0x04EC9A cmpi.l #$7000,$c(a4) ; bgt.b $4ece0 */
        if ((int32_t)rd32(m, a4 + 0x0Cu) <= 0x7000) {
            /* 0x04ECA4 addi.w #$60,$78(a4) */
            wr16(m, a4 + 0x78u, (uint16_t)(rd16(m, a4 + 0x78u) + 0x60u));
            /* 0x04ECAA cmpi.b #$2,$78(a4) ; bne.b $4ece0 */
            if (rd8(m, a4 + 0x78u) == 2u)
                wr16(m, a4 + 0x72u, (uint16_t)(rd16(m, a4 + 0x72u) + 1u)); /* 0x04ECB2 addq.w #$1,$72(a4) */
        }
    }

    /* 0x04ECE0 move.l $1c(a4),d0 ; 0x04ECE4 add.l d0,$c(a4) */
    r->d[0] = rd32(m, a4 + 0x1Cu);
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]);
    /* 0x04ECE8 bra.w $4edd8 */
    return sub_04EDD8(m, r);
}

int Gl_04E968(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0, d1;

    /* 0x04E968 move.w #$22,$46(a4) */
    wr16(m, a4 + 0x46u, 0x0022u);
    /* 0x04E96E move.l #$1000,d0 ; 0x04E974/0x04E978 $28(a4)/$2c(a4) */
    d0 = 0x00001000u;
    wr32(m, a4 + 0x28u, d0);
    wr32(m, a4 + 0x2Cu, d0);
    /* 0x04E97C..0x04E9A8 clear the sub-state words / bytes */
    wr16(m, a4 + 0x70u, 0u);
    wr16(m, a4 + 0x72u, 0u);
    wr16(m, a4 + 0x74u, 0u);
    wr16(m, a4 + 0x78u, 0u);
    wr16(m, a4 + 0x82u, 0xFFFFu);           /* 0x04E98C move.w #$ffff,$82(a4) */
    wr16(m, a4 + 0x7Au, 0u);
    wr16(m, a4 + 0x84u, 0u);
    wr16(m, a4 + 0x86u, 0u);
    wr16(m, a4 + 0x88u, 0u);
    wr8(m, a4 + 0x8Au, 0xC0u);              /* 0x04E9A2 move.b #$c0,$8a(a4) */
    wr8(m, a4 + 0x8Bu, 0u);                 /* 0x04E9A8 clr.b $8b(a4) */
    wr16(m, a4 + 0x38u, 0xC000u);           /* 0x04E9AC move.w #$c000,$38(a4) */

    /* 0x04E9B2 move.l $10(a4),d0 ; 0x04E9B6 asr.l #$8,d0 ; 0x04E9B8 addi.l #$100,d0 */
    d0 = (uint32_t)((int32_t)rd32(m, a4 + 0x10u) >> 8) + 0x00000100u;
    d1 = d0;                                /* 0x04E9BE move.l d0,d1 */
    /* 0x04E9C0 muls.w #$b8,d0 ; 0x04E9C4 asr.l #$8 ; 0x04E9C6 addi.l #$10
     * 0x04E9CC lsl.l #$8 ; 0x04E9CE move.l d0,$60(a4) */
    d0 = (uint32_t)(((int32_t)(int16_t)(d0 & 0xFFFFu) * 0xB8) >> 8) + 0x10u;
    d0 <<= 8;
    wr32(m, a4 + 0x60u, d0);
    /* 0x04E9D2 muls.w #$a0,d1 ; 0x04E9D6 asr.l #$8 ; 0x04E9D8 addi.l #$18
     * 0x04E9DE lsl.l #$8 ; 0x04E9E0/0x04E9E4 $64(a4)/$c(a4) */
    d1 = (uint32_t)(((int32_t)(int16_t)(d1 & 0xFFFFu) * 0xA0) >> 8) + 0x18u;
    d1 <<= 8;
    wr32(m, a4 + 0x64u, d1);
    wr32(m, a4 + 0x0Cu, d1);

    wr32(m, a4 + 0x18u, 0u);                /* 0x04E9E8 clr.l $18(a4) */
    wr32(m, a4 + 0x1Cu, 0xFFFFFC00u);       /* 0x04E9EC move.l #$fffffc00,$1c(a4) */
    wr32(m, a4 + 0x20u, 0u);                /* 0x04E9F4 clr.l $20(a4) */
    wr16(m, a4 + 0x36u, 0x0049u);           /* 0x04E9F8 move.w #$49,$36(a4) */

    /* 0x04E9FE tst.b $41(a4) ; beq.b $4ea1c */
    if (rd8(m, a4 + 0x41u) != 0u) {
        wr16(m, a4 + 0x70u, 2u);            /* 0x04EA04 move.w #$2,$70(a4) */
        /* 0x04EA0A move.w -$5cf0(a5),d0 ; 0x04EA0E move.l $4ea38(pc,d0.w),$1c(a4) */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 - 0x5CF0u);
        wr32(m, a4 + 0x1Cu, rd32(m, 0x0004EA38u
               + (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu) * 4u));
        wr16(m, a4 + 0x36u, 0x0079u);       /* 0x04EA16 move.w #$79,$36(a4) */
    }
    /* 0x04EA1C move.w -$5cf0(a5),d0 ; 0x04EA20 move.b $4ea28(pc,d0.w),$8c(a4) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 - 0x5CF0u);
    wr8(m, a4 + 0x8Cu, rd8(m, 0x0004EA28u
           + (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu)));

    /* 0x04EA78 move.l #$4ea80,$4(a4) ; 0x04EA80 move.w $70(a4),d0
     * 0x04EA84 movea.l $4ea8c(pc,d0.w),a0 ; 0x04EA88 nop ; 0x04EA8A jmp (a0) */
    wr32(m, a4 + 4u, 0x0004EA80u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x70u);
    r->a[0] = rd32(m, 0x0004EA8Cu
           + (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu) * 4u);

    if (r->a[0] == 0x0004EA98u)
        return sub_04EA98(m, r);
    if (r->a[0] == 0x0004EC82u)
        return sub_04EC82(m, r);
    return -1;                              /* state 1 (0x4EAD0) not modelled */
}
