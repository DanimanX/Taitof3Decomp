/* ROM 0x04EAD0: object state 1 — homing approach: steer the angle A4+0x74
 * toward 0x49/0x300, integrate the two velocity words A4+0x1C/A4+0x20 into
 * the position, draw through 0x47E10, and once the height reaches 0x100 lock
 * the target from 0x3A8EA and fall through to the state-0 tick 0x4ECEC. */
#include "gl_auto.h"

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

/* 0x009E4E: lea.l $9EF6(pc),A0 ; D0 = ext.l(table1[D0 & 0xFF]) ; rts */
static void sub_009E4E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t idx = r->d[0] & 0xFFu;
    int16_t v = (int16_t)rd16(m, 0x009EF6u + idx * 2u);

    r->a[0] = 0x009EF6u;
    r->d[0] = (uint32_t)(int32_t)v;
    r->a[7] += 4u;
}

/* 0x009E5E: lea.l $9F76(pc),A0 ; D0 = ext.l(table2[D0 & 0xFF]) ; rts */
static void sub_009E5E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t idx = r->d[0] & 0xFFu;
    int16_t v = (int16_t)rd16(m, 0x009F76u + idx * 2u);

    r->a[0] = 0x009F76u;
    r->d[0] = (uint32_t)(int32_t)v;
    r->a[7] += 4u;
}

/* 0x047E10: draw the object's sprite: X/Y from (A4+8/A4+C) + D0/D1, depth
 * A4+0x10, priority A4+0x46, walk the animation script at A3 (0x170(A4))
 * and tail-jump to the script's handler (0x29BD8 for this object type). */
static int sub_047E10(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a3 = r->a[3], a0;
    uint32_t tgt;
    uint16_t w;

    /* 0x047E10 add.l $8(a4),d0 ; 0x047E14 add.l $c(a4),d1
     * 0x047E18 move.l $10(a4),d2 ; 0x047E1C move.w $46(a4),d3
     * 0x047E20 bra.b $47e32 */
    r->d[0] += rd32(m, a4 + 8u);
    r->d[1] += rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);
    /* 0x047E32 addi.l #$100,d2 */
    r->d[2] += 0x00000100u;
    /* 0x047E38 movea.l $4(a3),a0 ; 0x047E3C addq.w #$1,(a3) ; 0x047E3E move.w (a3),d6 */
    a0 = rd32(m, a3 + 4u);
    r->a[0] = a0;
    w = (uint16_t)(rd16(m, a3) + 1u);
    wr16(m, a3, w);
    r->d[6] = (r->d[6] & 0xFFFF0000u) | w;
    /* 0x047E40 move.w (a0,d6.w*2),d6 */
    w = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)w * 2u);
    r->d[6] = (r->d[6] & 0xFFFF0000u) | w;
    if ((int16_t)w < 0) {                   /* 0x047E44 bpl.b $47e4a */
        r->d[6] = 0u;                       /* 0x047E46 moveq #$0,d6 */
        wr16(m, a3, 0u);                    /* 0x047E48 clr.w (a3) */
    }
    /* 0x047E4A swap d3 ; 0x047E4C move.w $2(a3),d3 ; 0x047E50 jmp ([$47e56,pc,d3.w*4]) */
    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a3 + 2u);
    tgt = rd32(m, 0x0047E56u
          + (uint32_t)(int32_t)(int16_t)(r->d[3] & 0xFFFFu) * 4u);

    switch (tgt) {
    case 0x00047E6Au:                       /* 0x047E6A */
        r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((r->d[6] & 0xFFFFu) << 5);
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((r->d[5] & 0xFFFFu) + 4u);
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (r->d[5] & 0x00FFu);
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((r->d[5] & 0xFFFFu) >> 3);
        break;
    case 0x00047E76u:                       /* 0x047E76 */
        r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((r->d[6] & 0xFFFFu) << 4);
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((r->d[5] & 0xFFFFu) + 8u);
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (r->d[5] & 0x00FFu);
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((r->d[5] & 0xFFFFu) >> 4);
        break;
    case 0x00047E82u:                       /* 0x047E82 */
        w = (uint16_t)r->d[6];
        r->d[3] = (r->d[3] & 0xFFFF0000u) | w;
        r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((r->d[6] & 0xFFFFu) << 3);
        r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((r->d[6] & 0xFFFFu) - w);
        break;
    case 0x00047E8Au:                       /* 0x047E8A */
        w = (uint16_t)r->d[6];
        r->d[3] = (r->d[3] & 0xFFFF0000u) | w;
        r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((r->d[6] & 0xFFFFu) << 3);
        r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((r->d[6] & 0xFFFFu) - w);
        w = (uint16_t)r->d[5];
        r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(w >> 8);
        r->d[3] = (r->d[3] & 0xFFFF0000u) | ((r->d[3] & 0xFFFFu) & 0x00F0u);
        r->d[5] = (r->d[5] & 0xFFFF0000u) | ((r->d[5] & 0xFFFFu) & 0x000Fu);
        r->d[5] = (r->d[5] << 16) | (r->d[5] >> 16);
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (r->d[3] & 0xFFFFu);
        r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((r->d[3] & 0xFFFFu) >> 3);
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((r->d[5] & 0xFFFFu) - (r->d[3] & 0xFFFFu));
        r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((r->d[6] & 0xFFFFu) + (r->d[5] & 0xFFFFu));
        r->d[5] = (r->d[5] << 16) | (r->d[5] >> 16);
        break;
    case 0x00047EAAu:                       /* 0x047EAA exg.l d5,d6 ; add.w d6,d6 */
        w = (uint16_t)r->d[5];
        r->d[5] = r->d[6];
        r->d[6] = (r->d[6] & 0xFFFF0000u) | w;
        r->d[5] = (r->d[5] & 0xFFFF0000u) | w;
        {
            uint32_t t = r->d[5];
            r->d[5] = r->d[6];
            r->d[6] = t;
        }
        r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((r->d[6] & 0xFFFFu) + (r->d[6] & 0xFFFFu));
        break;
    default:
        return -1;
    }

    /* 0x047EAE move.w d6,d3 ; 0x047EB0 lsl.w #$2,d6 ; 0x047EB2 add.w d3,d3
     * 0x047EB4 add.w d3,d6 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (r->d[6] & 0xFFFFu);
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((r->d[6] & 0xFFFFu) << 2);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((r->d[3] & 0xFFFFu) + (r->d[3] & 0xFFFFu));
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((r->d[6] & 0xFFFFu) + (r->d[3] & 0xFFFFu));
    /* 0x047EB6 swap d3 ; 0x047EB8 andi.w #$c0,d3 ; 0x047EBC addi.w #$12,d3 */
    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | ((r->d[3] & 0xFFFFu) & 0x00C0u);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((r->d[3] & 0xFFFFu) + 0x12u);
    /* 0x047EC0 movea.l $8(a3),a0 ; 0x047EC4 adda.w d6,a0
     * 0x047EC6 movea.l $c(a3),a3 ; 0x047ECA jmp (a3) */
    a0 = rd32(m, a3 + 8u) + (uint32_t)(int32_t)(int16_t)(r->d[6] & 0xFFFFu);
    r->a[0] = a0;
    r->a[3] = rd32(m, a3 + 0x0Cu);
    if (r->a[3] == 0x00029BD8u)
        return Gl_029BD8(m, r);
    return -1;
}

/* 0x03A8EA: pick the lock-on target: either A5-0x34EC or A5-0x33EC depending
 * on the player flags A5-0x34EE, keeping the nearer one by distance (0xB7B6). */
static int sub_03A8EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t d4;
    uint16_t w;

    /* 0x03A8EA movem.l $8(a4),d0-d1 ; 0x03A8F0 move.b -$34ee(a5),d4 ; 0x03A8F4 beq.b $3a92a */
    r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 0x0Cu);
    d4 = rd8(m, a5 - 0x34EEu);
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4;
    if (d4 == 0u)
        goto near_slot;                     /* 0x03A92A */
    if ((d4 & 0x02u) == 0u)                 /* 0x03A8F6 btst.b #$1,d4 ; beq.b $3a92a */
        goto near_slot;
    if ((d4 & 0x01u) == 0u)                 /* 0x03A8FC btst.b #$0,d4 ; beq.b $3a930 */
        goto player_slot;                   /* 0x03A930 */

    /* 0x03A902 movem.l d0-d1,-(a7) */
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    /* 0x03A906 movem.l -$34e4(a5),d2-d3 */
    r->d[2] = rd32(m, a5 - 0x34E4u);
    r->d[3] = rd32(m, a5 - 0x34E0u);
    push_long(m, r, 0x03A912u);             /* 0x03A90C jsr $b7b6.l */
    Gl_00B7B6(m, r);
    /* 0x03A912 move.w d1,d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu);
    /* 0x03A914 movem.l (a7)+,d0-d1 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    /* 0x03A918 movem.l -$33e4(a5),d2-d3 */
    r->d[2] = rd32(m, a5 - 0x33E4u);
    r->d[3] = rd32(m, a5 - 0x33E0u);
    push_long(m, r, 0x03A924u);             /* 0x03A91E jsr $b7b6.l */
    Gl_00B7B6(m, r);
    /* 0x03A924 cmp.w d4,d1 ; 0x03A926 bls.b $3a930 (unsigned d1 <= d4) */
    w = (uint16_t)r->d[1];
    if (w <= (uint16_t)(r->d[4] & 0xFFFFu))
        goto player_slot;
    /* 0x03A928 move.w d4,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (r->d[4] & 0xFFFFu);

near_slot:
    r->a[1] = a5 - 0x34ECu;                 /* 0x03A92A lea.l -$34ec(a5),a1 */
    r->a[7] += 4u;                          /* 0x03A92E rts */
    return 0;
player_slot:
    r->a[1] = a5 - 0x33ECu;                 /* 0x03A930 lea.l -$33ec(a5),a1 */
    r->a[7] += 4u;                          /* 0x03A934 rts */
    return 0;
}

int Gl_04EAD0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    /* 0x04EAD0 cmpi.l #$3600,$10(a4) ; ble.w $4eb7e */
    if ((int32_t)rd32(m, a4 + 0x10u) > 0x00003600) {
        /* 0x04EADC cmpi.b #$49,$74(a4) ; bge.b $4eb3c */
        if (rd8(m, a4 + 0x74u) >= 0x49u)
            goto angle_grow;
        /* 0x04EAE4 move.w $74(a4),d0 ; 0x04EAE8 move.w #$300,d1 ; 0x04EAEC move.w #$50,d2 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x74u);
        r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0300u;
        r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x0050u;
        push_long(m, r, 0x04EAF6u);         /* 0x04EAF0 jsr $3a982.l */
        Gl_03A982(m, r);
        wr16(m, a4 + 0x74u, (uint16_t)r->d[0]);         /* 0x04EAF6 move.w d0,$74(a4) */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((r->d[0] & 0xFFFFu) >> 8); /* 0x04EAFA lsr.w #$8,d0 */
        r->d[4] = (r->d[4] & 0xFFFFFF00u) | (r->d[0] & 0xFFu);  /* 0x04EAFC move.b d0,d4 */
        goto steer;
    }
    /* 0x04EB7E move.w $74(a4),d0 ; 0x04EB82 move.w #$300,d1 ; 0x04EB86 move.w #$0,d2 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x74u);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0300u;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x0000u;
    push_long(m, r, 0x04EB90u);             /* 0x04EB8A jsr $3a982.l */
    Gl_03A982(m, r);
    wr16(m, a4 + 0x74u, (uint16_t)r->d[0]);             /* 0x04EB90 move.w d0,$74(a4) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((r->d[0] & 0xFFFFu) >> 8);
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (r->d[0] & 0xFFu);
    /* 0x04EB98 jsr $9e5e.l */
    push_long(m, r, 0x04EB9Eu);
    sub_009E5E(m, r);
    /* 0x04EB9E neg.l d0 ; 0x04EBA0 asr.l #$4,d0 ; 0x04EBA2 sub.l $1c(a4),d0
     * 0x04EBA6 asr.l #$4,d0 ; 0x04EBA8 add.l d0,$1c(a4) */
    r->d[0] = 0u - r->d[0];
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);
    r->d[0] -= rd32(m, a4 + 0x1Cu);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + r->d[0]);
    /* 0x04EBAC move.l $1c(a4),d0 ; 0x04EBB0 add.l d0,$c(a4) */
    r->d[0] = rd32(m, a4 + 0x1Cu);
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]);
    /* 0x04EBB4 move.b d4,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[4] & 0xFFu);
    push_long(m, r, 0x04EBBEu);             /* 0x04EBB6 jsr $9e4e.l */
    sub_009E4E(m, r);
    r->d[0] = 0u - r->d[0];                 /* 0x04EBBC neg.l d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5);        /* 0x04EBBE asr.l #$5 */
    r->d[0] -= rd32(m, a4 + 0x20u);         /* 0x04EBC0 sub.l $20(a4),d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);        /* 0x04EBC4 asr.l #$4 */
    wr32(m, a4 + 0x20u, rd32(m, a4 + 0x20u) + r->d[0]); /* 0x04EBC6 */
    /* 0x04EBCA move.l $20(a4),d0 ; 0x04EBCE add.l d0,$10(a4) */
    r->d[0] = rd32(m, a4 + 0x20u);
    wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) + r->d[0]);
    goto draw;

angle_grow:
    /* 0x04EB3C move.b $74(a4),d0 ; 0x04EB40 move.b d0,d4 ; 0x04EB42 jsr $9e5e.l */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x74u);
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (r->d[0] & 0xFFu);
    push_long(m, r, 0x04EB48u);
    sub_009E5E(m, r);
    r->d[0] = 0u - r->d[0];                 /* 0x04EB48 neg.l d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5);        /* 0x04EB4A */
    r->d[0] -= rd32(m, a4 + 0x1Cu);         /* 0x04EB4C */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);        /* 0x04EB50 */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + r->d[0]);
    r->d[0] = rd32(m, a4 + 0x1Cu);          /* 0x04EB56 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]); /* 0x04EB5A */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[4] & 0xFFu); /* 0x04EB5E */
    push_long(m, r, 0x04EB66u);             /* 0x04EB60 jsr $9e4e.l */
    sub_009E4E(m, r);
    r->d[0] = 0u - r->d[0];                 /* 0x04EB66 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5);        /* 0x04EB68 */
    r->d[0] -= rd32(m, a4 + 0x20u);         /* 0x04EB6A */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);        /* 0x04EB6E */
    wr32(m, a4 + 0x20u, rd32(m, a4 + 0x20u) + r->d[0]);
    r->d[0] = rd32(m, a4 + 0x20u);          /* 0x04EB74 */
    wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) + r->d[0]); /* 0x04EB78 */
    goto draw;

steer:
    /* 0x04EAFE jsr $9e5e.l */
    push_long(m, r, 0x04EB04u);
    sub_009E5E(m, r);
    /* 0x04EB04 neg.l d0 ; 0x04EB06 asr.l #$5 ; 0x04EB08 sub.l $1c(a4),d0
     * 0x04EB0C asr.l #$4 ; 0x04EB0E add.l d0,$1c(a4) */
    r->d[0] = 0u - r->d[0];
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5);
    r->d[0] -= rd32(m, a4 + 0x1Cu);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + r->d[0]);
    /* 0x04EB12 move.l $1c(a4),d0 ; 0x04EB16 add.l d0,$c(a4) */
    r->d[0] = rd32(m, a4 + 0x1Cu);
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]);
    /* 0x04EB1A move.b d4,d0 ; 0x04EB1C jsr $9e4e.l */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[4] & 0xFFu);
    push_long(m, r, 0x04EB22u);
    sub_009E4E(m, r);
    r->d[0] = 0u - r->d[0];                 /* 0x04EB22 neg.l d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5);        /* 0x04EB24 */
    r->d[0] -= rd32(m, a4 + 0x20u);         /* 0x04EB26 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);        /* 0x04EB2A */
    wr32(m, a4 + 0x20u, rd32(m, a4 + 0x20u) + r->d[0]);
    r->d[0] = rd32(m, a4 + 0x20u);          /* 0x04EB30 */
    wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) + r->d[0]); /* 0x04EB34 */

draw:
    /* 0x04EBD2 moveq #$0,d0 ; 0x04EBD4 move.b $44(a4),d4
     * 0x04EBD8 move.b $74(a4),d1 ; 0x04EBDC addq.b #$8,d1 ; 0x04EBDE lsr.b #$4,d1
     * 0x04EBE0 ext.w d1 */
    r->d[0] = 0u;
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x44u);
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a4 + 0x74u);
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((r->d[1] & 0xFFu) + 8u);
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((r->d[1] & 0xFFu) >> 4);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(int16_t)(int8_t)(r->d[1] & 0xFFu);
    /* 0x04EBE2 move.w $4ec5e(pc,d1.w),d5 (base 0x04EC5E) */
    w = rd16(m, 0x0004EC5Eu + (uint32_t)(int32_t)(int16_t)(r->d[1] & 0xFFFFu) * 2u);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | w;
    /* 0x04EBE8 move.w $86(a16,d1.w*2),d1 (base 0x04EC70) ; 0x04EBEE ext.l d1 */
    w = rd16(m, 0x0004EC70u + (uint32_t)(int32_t)(int16_t)(r->d[1] & 0xFFFFu) * 2u);
    r->d[1] = (uint32_t)(int32_t)(int16_t)w;
    /* 0x04EBF0 lea.l $170(a4),a3 ; 0x04EBF4 jsr $47e10.l */
    r->a[3] = a4 + 0x170u;
    push_long(m, r, 0x04EBFAu);
    if (sub_047E10(m, r) != 0)
        return -1;

    /* 0x04EBFA cmpi.l #$100,$10(a4) ; bgt.b $4ec50 */
    if ((int32_t)rd32(m, a4 + 0x10u) <= 0x00000100) {
        wr32(m, a4 + 0x10u, 0u);            /* 0x04EC04 move.l #$0,$10(a4) */
        push_long(m, r, 0x04EC12u);         /* 0x04EC0C jsr $3a8ea.l */
        if (sub_03A8EA(m, r) != 0)
            return -1;
        /* 0x04EC12 move.l a1,$7c(a4) */
        wr32(m, a4 + 0x7Cu, r->a[1]);
        /* 0x04EC16 move.l $8(a1),$68(a4) */
        wr32(m, a4 + 0x68u, rd32(m, r->a[1] + 8u));
        /* 0x04EC1C move.l $c(a1),d0 ; 0x04EC20 addi.l #$6000,d0 */
        r->d[0] = rd32(m, r->a[1] + 0x0Cu) + 0x00006000u;
        /* 0x04EC26 cmpi.l #$4000,d0 ; ble.b $4ec34 */
        if ((int32_t)r->d[0] > 0x00004000)
            r->d[0] = 0x00004000u;          /* 0x04EC2E move.l #$4000,d0 */
        /* 0x04EC34 move.l d0,$6c(a4) ; 0x04EC38 clr.w $76(a4) */
        wr32(m, a4 + 0x6Cu, r->d[0]);
        wr16(m, a4 + 0x76u, 0u);
        /* 0x04EC3C cmp.l $c(a4),d0 ; ble.b $4ec48 */
        if (r->d[0] > rd32(m, a4 + 0x0Cu))
            wr16(m, a4 + 0x76u, 1u);        /* 0x04EC42 move.w #$1,$76(a4) */
        wr16(m, a4 + 0x86u, 0u);            /* 0x04EC48 clr.w $86(a4) */
        wr16(m, a4 + 0x70u, (uint16_t)(rd16(m, a4 + 0x70u) + 1u)); /* 0x04EC4C */
    }
    /* 0x04EC50 bra.w $4ecec */
    return sub_04ECEC(m, r);
}
