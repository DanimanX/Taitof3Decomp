/* ROM 0x0946F4: initialize and tick 12-petal orbital ring boss/enemy at A4+0xA0 */
#include "gl_auto.h"

/* ROM 0x009E4E: sine table lookup (angle byte D0 -> signed 32-bit in D0, A0 = 0x009EF6) */
static void sub_009E4E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx;
    int16_t val;

    r->a[0] = 0x00009EF6u;                         /* 0x009E4E lea.l $9ef6(pc),a0 */
    idx = (uint16_t)(r->d[0] & 0x00FFu);           /* 0x009E52 andi.w #$ff,d0 */
    val = (int16_t)rd16(m, r->a[0] + ((uint32_t)idx << 1)); /* 0x009E56 move.w (a0,d0.w*2),d0 */
    r->d[0] = (uint32_t)(int32_t)val;              /* 0x009E5A ext.l d0 */
    r->a[7] += 4u;                                 /* 0x009E5C rts */
}

/* ROM 0x009E5E: cosine table lookup (angle byte D0 -> signed 32-bit in D0, A0 = 0x009F76) */
static void sub_009E5E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx;
    int16_t val;

    r->a[0] = 0x00009F76u;                         /* 0x009E5E lea.l $9f76(pc),a0 */
    idx = (uint16_t)(r->d[0] & 0x00FFu);           /* 0x009E62 andi.w #$ff,d0 */
    val = (int16_t)rd16(m, r->a[0] + ((uint32_t)idx << 1)); /* 0x009E66 move.w (a0,d0.w*2),d0 */
    r->d[0] = (uint32_t)(int32_t)val;              /* 0x009E6A ext.l d0 */
    r->a[7] += 4u;                                 /* 0x009E6C rts */
}

/* ROM 0x025676: bounding-box player-shot collision probe (0x0256AA + 0x025930) */
static int sub_025676(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0002567Au);                  /* 0x025676 jsr $256aa(pc) */
    if (Gl_0256AA(m, r) < 0) {
        return -1;
    }
    return Gl_025930(m, r);                        /* 0x02567A bra.w $25930 */
}

/* ROM 0x029E7E: queue unsorted 3D sprite/effect entry (0x03247C) into -$2918/-$2914(A5) */
static void sub_029E7E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d6w = rd16(m, a5 - 0x291Au);         /* 0x029E7E move.w -$291a(a5),d6 */
    int16_t d2w;
    uint32_t a1;

    r->d[6] = set_word(r->d[6], d6w);
    if ((int16_t)d6w >= 0x7F) {                    /* 0x029E82 cmpi.w #$7f,d6 ; bge $29ece */
        goto L_029ECE;
    }
    r->d[2] = (uint32_t)((int32_t)r->d[2] >> 8);   /* 0x029E8A asr.l #$8,d2 */
    d2w = (int16_t)((uint16_t)r->d[2] + 0x0100u);  /* 0x029E8C addi.w #$100,d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)d2w);
    if (d2w <= 0) {                                /* 0x029E90 bmi $29ece ; 0x029E92 beq $29ece */
        goto L_029ECE;
    }

    r->d[0] -= rd32(m, a5 - 0x2968u);              /* 0x029E94 sub.l -$2968(a5),d0 */
    {
        int32_t num = (int32_t)r->d[0];
        int32_t q = num / (int32_t)d2w;
        int32_t rem = num % (int32_t)d2w;
        if (q >= -32768 && q <= 32767) {           /* 0x029E98 divs.w d2,d0 */
            r->d[0] = (((uint32_t)(uint16_t)rem) << 16) | (uint16_t)q;
        }
    }
    {
        int32_t num = (int32_t)r->d[1];
        int32_t q = num / (int32_t)d2w;
        int32_t rem = num % (int32_t)d2w;
        if (q >= -32768 && q <= 32767) {           /* 0x029E9A divs.w d2,d1 */
            r->d[1] = (((uint32_t)(uint16_t)rem) << 16) | (uint16_t)q;
        }
    }

    d6w = (uint16_t)(d6w + 1u);                    /* 0x029E9C addq.w #$1,d6 */
    r->d[6] = set_word(r->d[6], d6w);
    wr16(m, a5 - 0x291Au, d6w);                    /* 0x029E9E move.w d6,-$291a(a5) */

    a1 = rd32(m, a5 - 0x2918u);                    /* 0x029EA2 movea.l -$2918(a5),a1 */
    wr16(m, a1, d6w);                              /* 0x029EA6 move.w d6,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)d2w);                    /* 0x029EA8 move.w d2,(a1)+ */
    a1 += 2u;
    wr32(m, a5 - 0x2918u, a1);                     /* 0x029EAA move.l a1,-$2918(a5) */

    a1 = rd32(m, a5 - 0x2914u);                    /* 0x029EAE movea.l -$2914(a5),a1 */
    wr16(m, a1, 0u);                               /* 0x029EB2 clr.w (a1)+ */
    a1 += 2u;
    r->d[4] = 0u;                                  /* 0x029EB4 moveq #$0,d4 */
    wr16(m, a1, 0u);                               /* 0x029EB6 move.w d4,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[3]);                /* 0x029EB8 move.w d3,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]);                /* 0x029EBA move.w d0,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[1]);                /* 0x029EBC move.w d1,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);                /* 0x029EBE move.w d5,(a1)+ */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                          /* 0x029EC0 move.l a0,(a1)+ */
    a1 += 4u;
    wr32(m, a1, 0x0003247Cu);                      /* 0x029EC2 move.l #$3247c,(a1)+ */
    a1 += 4u;
    r->a[1] = a1;
    wr32(m, a5 - 0x2914u, a1);                     /* 0x029EC8 move.l a1,-$2914(a5) */
    r->a[7] += 4u;                                 /* 0x029ECC rts */
    return;

L_029ECE:
    r->d[0] = set_word(r->d[0], 0x07FFu);          /* 0x029ECE move.w #$7ff,d0 */
    r->d[1] = set_word(r->d[1], 0x07FFu);          /* 0x029ED2 move.w #$7ff,d1 */
    r->d[2] = set_word(r->d[2], 0xFFFFu);          /* 0x029ED6 move.w #$ffff,d2 */
    r->a[7] += 4u;                                 /* 0x029EDA rts */
}

/* ROM 0x0950AE: queue hub 3D sprite and advance 5-step phase counter A4+0x3A/0x3B */
static void sub_0950AE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    if ((int8_t)rd8(m, a4 + 0x3Au) < 5) {          /* 0x0950AE cmpi.b #$5,$3a(a4) ; bge $950f6 */
        uint8_t d5b;
        r->a[0] = 0x000C467Eu;                     /* 0x0950B6 lea.l $c467e.l,a0 */
        r->d[0] = rd32(m, a4 + 0x08u);             /* 0x0950BC movem.l $8(a4),d0-d2 */
        r->d[1] = rd32(m, a4 + 0x0Cu);
        r->d[2] = rd32(m, a4 + 0x10u) - 0x200u;    /* 0x0950C2 subi.l #$200,d2 */
        r->d[3] = set_word(r->d[3], 0x0024u);      /* 0x0950C8 move.w #$24,d3 */
        d5b = (rd8(m, a4 + 0x41u) != 0u) ? 0xFFu : 0u; /* 0x0950CC..0x0950D0 sne.b d5 */
        r->d[5] = set_word(r->d[5], (uint16_t)(d5b & 5u)); /* 0x0950D2 andi.w #$5,d5 */
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[5] + rd8(m, a4 + 0x3Au)); /* 0x0950D6 */
        push_long(m, r, 0x000950E0u);              /* 0x0950DA jsr $29e7e.l */
        sub_029E7E(m, r);
        if (rd8(m, a4 + 0x3Bu) == 0u) {            /* 0x0950E0 tst.b $3b(a4) ; bne $950f6 */
            uint8_t idx = rd8(m, a4 + 0x3Au);      /* 0x0950E6..0x0950E8 */
            r->d[5] = (uint32_t)idx;
            wr8(m, a4 + 0x3Bu, rd8(m, 0x000950FCu + (uint32_t)idx)); /* 0x0950EC */
            wr8(m, a4 + 0x3Au, (uint8_t)(idx + 1u)); /* 0x0950F2 addq.b #$1,$3a(a4) */
        }
    }
    wr8(m, a4 + 0x3Bu, (uint8_t)(rd8(m, a4 + 0x3Bu) - 1u)); /* 0x0950F6 subq.b #$1,$3b(a4) */
    r->a[7] += 4u;                                 /* 0x0950FA rts */
}

/* ROM 0x095040: update parent-relative position A4+0x8/0xC and eased ring center A4+0x6C/0x70 */
static void sub_095040(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a1 = rd32(m, a4 + 0x60u);             /* 0x095040 movea.l $60(a4),a1 */
    uint32_t d0 = rd32(m, a1 + 0x08u);             /* 0x095044 move.l $8(a1),d0 */
    uint32_t d1 = rd32(m, a1 + 0x0Cu);             /* 0x095048 move.l $c(a1),d1 */
    int32_t d2 = (int32_t)d0;                      /* 0x09504C move.l d0,d2 */
    int32_t d3 = (int32_t)d1;                      /* 0x09504E move.l d1,d3 */

    r->a[1] = a1;
    d0 += rd32(m, a4 + 0x64u);                     /* 0x095050 add.l $64(a4),d0 */
    d1 += rd32(m, a4 + 0x68u);                     /* 0x095054 add.l $68(a4),d1 */
    wr32(m, a4 + 0x08u, d0);                       /* 0x095058 move.l d0,$8(a4) */
    wr32(m, a4 + 0x0Cu, d1);                       /* 0x09505C move.l d1,$c(a4) */

    d2 = (int32_t)((uint32_t)d2 - rd32(m, a4 + 0x6Cu));            /* 0x095060 sub.l $6c(a4),d2 */
    d3 = (int32_t)((uint32_t)d3 - rd32(m, a4 + 0x70u));            /* 0x095064 sub.l $70(a4),d3 */
    d2 >>= 4;                                      /* 0x095068 asr.l #$4,d2 */
    d3 >>= 4;                                      /* 0x09506A asr.l #$4,d3 */
    wr32(m, a4 + 0x6Cu, rd32(m, a4 + 0x6Cu) + (uint32_t)d2); /* 0x09506C add.l d2,$6c(a4) */
    wr32(m, a4 + 0x70u, rd32(m, a4 + 0x70u) + (uint32_t)d3); /* 0x095070 add.l d3,$70(a4) */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = (uint32_t)d2;
    r->d[3] = (uint32_t)d3;
    r->a[7] += 4u;                                 /* 0x095074 rts */
}

static int run_petal_hit_check(const f3mem_t *m, f3regs_t *r, uint32_t a4, uint32_t a5,
                               uint32_t a3, uint32_t d0, uint32_t d1,
                               uint32_t ret_25676, uint32_t ret_1f24)
{
    uint16_t st = rd16(m, a3);

    if (st == 4u) {                                /* cmpi.w #$4,(a3) ; beq */
        if ((int16_t)rd16(m, a3 + 0x1Cu) < 0x00F0) {
            wr16(m, a3 + 0x1Cu, (uint16_t)(rd16(m, a3 + 0x1Cu) + 0x10u));
        } else {
            wr16(m, a3, 0xFFFFu);
        }
        return 0;
    }

    r->d[2] = d0 + 0xFFFFFC00u;
    r->d[3] = d0 + 0x00000400u;
    r->d[4] = d1 + 0xFFFFFC00u;
    r->d[5] = d1 + 0x00000400u;
    push_long(m, r, ret_25676);                    /* jsr $25676.l */
    if (sub_025676(m, r) < 0) {
        return -1;
    }
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);
    if ((uint16_t)r->d[0] != 0u) {
        uint16_t dmg = (uint16_t)(r->d[0] & 0x3FFFu);
        int16_t hp;
        r->d[0] = set_word(r->d[0], dmg);
        hp = (int16_t)(rd16(m, a3 + 0x18u) - dmg);
        wr16(m, a3 + 0x18u, (uint16_t)hp);
        if (hp < 0) {
            r->d[0] = 0x00000500u;
            push_long(m, r, ret_1f24);             /* jsr $1f24.l */
            if (Gl_001F24(m, r) < 0) return -1;
            wr16(m, a5 - 0x4732u, (uint16_t)(rd16(m, a5 - 0x4732u) + 3u));
            wr16(m, a3, 4u);
        }
        if ((int16_t)rd16(m, a3 + 0x1Au) < 0) {
            wr16(m, a3 + 0x1Au, 1u);
        }
    }
    (void)a4;
    return 0;
}

int Gl_0946F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t d6w, d7w;
    uint32_t phase, ret;
    switch (r->pc) {
    case 0x09476Eu: goto formation;
    case 0x09496Au: goto hold;
    case 0x094AB4u: goto resize;
    case 0x094C16u: goto slow;
    case 0x094D74u: goto release;
    }
    /* DATA 0x09470C-0x09471F: default parent record selected by 0x094702.
       0x09470A jumps over the record. */

    if ((int16_t)rd16(m, a5 - 0x5CE4u) != 0) {     /* 0x0946F4..0x0946F8 tst.w -$5ce4(a5) ; bne $94958 */
        wr16(m, a4, 0u);                           /* 0x094958 clr.w (a4) */
        r->pc = rd32(m, r->a[7]);
        r->a[7] += 4u;                             /* 0x09495A rts */
        return 0;
    }
    if (rd8(m, a4 + 0x40u) != 0u) {                /* 0x0946FC..0x094700 tst.b $40(a4) ; beq $94720 */
        wr32(m, a4 + 0x60u, 0x0009470Cu);          /* 0x094702 move.l #$9470c,$60(a4) */
    }
    a1 = rd32(m, a4 + 0x60u);                      /* 0x094720 movea.l $60(a4),a1 */
    r->a[1] = a1;
    r->d[0] = rd32(m, a4 + 0x08u) - rd32(m, a1 + 0x08u); /* 0x094724..0x094728 */
    wr32(m, a4 + 0x64u, r->d[0]);                  /* 0x09472C */
    r->d[0] = rd32(m, a4 + 0x0Cu) - rd32(m, a1 + 0x0Cu); /* 0x094730..0x094734 */
    wr32(m, a4 + 0x68u, r->d[0]);                  /* 0x094738 */
    wr32(m, a4 + 0x6Cu, rd32(m, a1 + 0x08u));      /* 0x09473C */
    wr32(m, a4 + 0x70u, rd32(m, a1 + 0x0Cu));      /* 0x094742 */
    wr16(m, a4 + 0x7Au, 0x000Bu);                  /* 0x094748 move.w #$b,$7a(a4) */
    wr16(m, a4 + 0x7Cu, 0u);                       /* 0x09474E clr.w $7c(a4) */
    wr16(m, a4 + 0x8Cu, 0u);                       /* 0x094752 clr.w $8c(a4) */
    wr16(m, a4 + 0x86u, 0x02D0u);                  /* 0x094756 move.w #$2d0,$86(a4) */
    wr16(m, a4 + 0x90u, 0x0032u);                  /* 0x09475C move.w #$32,$90(a4) */

    push_long(m, r, 0x00094766u);                  /* 0x094762 jsr $9538c(pc) */
    if (Gl_09538C(m, r) < 0) return -1;
    wr32(m, a4 + 0x04u, 0x0009476Eu);              /* 0x094766 move.l #$9476e,$4(a4) */

formation:
    if ((int16_t)rd16(m, a5 - 0x5CE4u) != 0) {     /* 0x09476E..0x094772 tst.w -$5ce4(a5) ; bne $94958 */
        wr16(m, a4, 0u);                           /* 0x094958 */
        r->pc = rd32(m, r->a[7]);
        r->a[7] += 4u;
        return 0;
    }
    push_long(m, r, 0x0009477Au);                  /* 0x094776 jsr $95092(pc) */
    if (Gl_095092(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) {                 /* 0x09477A beq $94958 */
        wr16(m, a4, 0u);
        r->pc = rd32(m, r->a[7]);
        r->a[7] += 4u;
        return 0;
    }
    push_long(m, r, 0x00094782u);                  /* 0x09477E jsr $95076(pc) */
    /* 0x095076..0x095090 counts all twelve states equal to 2.
       The standalone helper currently scans only eleven. */
    for (unsigned i = 0; i < 12; ++i)
        if (rd16(m, a4 + 0xA0u + 30u * i) == 2u)
            r->d[0] = set_word(r->d[0], r->d[0] - 1u);
    r->a[7] += 4u;
    if ((uint16_t)r->d[0] == 0u) {                 /* 0x094782 beq $9495c */
        goto L_09495C;
    }
    push_long(m, r, 0x0009478Au);                  /* 0x094786 jsr $95040(pc) */
    sub_095040(m, r);

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x7Eu)); /* 0x09478A */
    wr16(m, a4 + 0x38u, (uint16_t)((rd16(m, a4 + 0x38u) + (uint16_t)r->d[0]) & 0x3FFFu)); /* 0x09478E..0x094792 */
    if ((int16_t)rd16(m, a4 + 0x7Au) >= 0) {       /* 0x094798..0x09479C tst.w $7a(a4) ; bmi $947b2 */
        int16_t c7c = (int16_t)(rd16(m, a4 + 0x7Cu) - 1u); /* 0x09479E subq.w #$1,$7c(a4) */
        wr16(m, a4 + 0x7Cu, (uint16_t)c7c);
        if (c7c < 0) {                             /* 0x0947A2 bpl $947b2 */
            push_long(m, r, 0x000947A8u);          /* 0x0947A4 jsr $95102(pc) */
            if (Gl_095102(m, r) < 0) return -1;
            wr16(m, a4 + 0x7Au, (uint16_t)(rd16(m, a4 + 0x7Au) - 1u)); /* 0x0947A8 */
            wr16(m, a4 + 0x7Cu, rd16(m, a4 + 0x84u)); /* 0x0947AC */
        }
    }

    r->a[3] = a4 + 0xA0u;                          /* 0x0947B2 lea.l $a0(a4),a3 */
    d6w = rd16(m, a4 + 0x38u);                     /* 0x0947B6 move.w $38(a4),d6 */
    d7w = 0x000Bu;                                 /* 0x0947BA move.w #$b,d7 */
    do {
        uint32_t a3 = r->a[3];
        r->d[6] = set_word(r->d[6], d6w);
        r->d[7] = set_word(r->d[7], d7w);
        if ((int16_t)rd16(m, a3) > 0) {            /* 0x0947BE..0x0947C0 tst.w (a3) ; ble $94934 */
            int32_t radius = (int32_t)rd32(m, a4 + 0x74u) >> 8;
            int16_t d2w = (int16_t)radius; /* 0x0947C4..0x0947C8 */
            uint16_t ang = d6w >> 4;               /* 0x0947CA..0x0947CE */
            int32_t x, y;
            uint32_t d0, d1;

            r->d[2] = (uint32_t)radius;
            r->d[0] = set_word(r->d[0], ang);
            r->d[1] = set_word(r->d[1], ang);
            push_long(m, r, 0x000947D6u);          /* 0x0947D0 jsr $a454.l */
            if (Gl_00A454(m, r) < 0) return -1;
            x = ((int32_t)(int16_t)r->d[0] * (int32_t)d2w) >> 14; /* 0x0947D6..0x0947DA */
            r->d[3] = (uint32_t)x;                 /* 0x0947DC move.l d0,d3 */

            r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]); /* 0x0947DE move.w d1,d0 */
            push_long(m, r, 0x000947E6u);          /* 0x0947E0 jsr $a3f6.l */
            if (Gl_00A3F6(m, r) < 0) return -1;
            y = ((int32_t)(int16_t)r->d[0] * (int32_t)d2w) >> 14; /* 0x0947E6..0x0947EA */

            d0 = (uint32_t)x + rd32(m, a4 + 0x6Cu); /* 0x0947EC add.l $6c(a4),d3 */
            d1 = (uint32_t)y + rd32(m, a4 + 0x70u); /* 0x0947F0 add.l $70(a4),d0 */
            r->d[0] = d0;                         /* 0x0947F4..0x0947F6 */
            r->d[1] = d1;
            r->d[3] = d0;

            {
                uint16_t rot = (uint16_t)((d6w + 0x1000u) & 0x3FFFu) >> 6; /* 0x0947F8..0x094802 */
                r->d[2] = set_word(r->d[2], rot);
                wr8(m, a3 + 0x02u, (uint8_t)rot);  /* 0x094804 move.b d2,$2(a3) */
            }

            if (rd16(m, a3) == 1u) {               /* 0x094808..0x09480C cmpi.w #$1,(a3) ; bne $948a2 */
                push_long(m, r, d1);               /* 0x094810 movem.l d0-d1,-(a7) */
                push_long(m, r, d0);
                r->d[2] = rd32(m, a3 + 0x04u);     /* 0x094814 */
                r->d[3] = rd32(m, a3 + 0x08u);     /* 0x094818 */
                push_long(m, r, 0x00094822u);      /* 0x09481C jsr $a6c2.l */
                if (Gl_00A6C2(m, r) < 0) return -1;
                r->d[4] = set_word(r->d[4], (uint16_t)r->d[1]); /* 0x094822 move.w d1,d4 */
                if ((int16_t)r->d[1] <= 2) {       /* 0x094824..0x094828 cmpi.w #$2,d1 ; ble $9489a */
                    d0 = rd32(m, r->a[7]);         /* 0x09489A movem.l (a7)+,d0-d1 */
                    r->a[7] += 4u;
                    d1 = rd32(m, r->a[7]);
                    r->a[7] += 4u;
                    r->d[0] = d0;
                    r->d[1] = d1;
                    wr16(m, a3, 2u);               /* 0x09489E move.w #$2,(a3) */
                } else {
                    uint8_t tgt = (uint8_t)((uint8_t)r->d[0] + 0x80u); /* 0x09482C */
                    uint8_t cur;                       /* 0x094830..0x09483A */
                    r->d[2] = (r->d[2] & 0xFFFFFF00u) | tgt;
                    r->d[1] = set_word(r->d[1], 0x0800u);
                    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)rd8(m, a3 + 0x03u) << 8));
                    push_long(m, r, 0x00094842u);  /* 0x09483C jsr $3a982.l */
                    if (Gl_03A982(m, r) < 0) return -1;
                    cur = (uint8_t)((uint16_t)r->d[0] >> 8); /* 0x094842 lsr.w #$8,d0 */
                    r->d[0] = set_word(r->d[0], cur);
                    if ((int16_t)r->d[4] > 0x18) { /* 0x094844..0x094848 cmpi.w #$18,d4 ; ble $9484e */
                        wr8(m, a3 + 0x02u, cur);   /* 0x09484A move.b d0,$2(a3) */
                    }
                    wr8(m, a3 + 0x03u, cur);       /* 0x09484E move.b d0,$3(a3) */
                    r->d[1] = (r->d[1] & 0xFFFFFF00u) | cur; /* 0x094852 move.b d0,d1 */
                    push_long(m, r, 0x0009485Au);  /* 0x094854 jsr $9e5e.l */
                    sub_009E5E(m, r);
                    {
                        /* 0x09485A..0x09486C */
                        int32_t vx = ((int32_t)(int16_t)r->d[0] * (int16_t)rd16(m, a4 + 0x82u)) >> 14;
                        vx = (int32_t)((uint32_t)vx - rd32(m, a3 + 0x10u)) >> 3;
                        wr32(m, a3 + 0x10u, rd32(m, a3 + 0x10u) + (uint32_t)vx);
                    }
                    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[1] & 0xFFu);
                    push_long(m, r, 0x00094874u);  /* 0x09486E jsr $9e4e.l */
                    sub_009E4E(m, r);
                    {
                        /* 0x094874..0x094882 */
                        int32_t vy = ((int32_t)(int16_t)r->d[0] * (int16_t)rd16(m, a4 + 0x82u)) >> 14;
                        vy = (int32_t)((uint32_t)vy - rd32(m, a3 + 0x14u)) >> 3;
                        wr32(m, a3 + 0x14u, rd32(m, a3 + 0x14u) + (uint32_t)vy);
                    }
                    d0 = rd32(m, a3 + 0x10u) + rd32(m, a3 + 0x04u); /* 0x094886..0x09488E */
                    d1 = rd32(m, a3 + 0x14u) + rd32(m, a3 + 0x08u); /* 0x09488A..0x094892 */
                    r->d[0] = d0;
                    r->d[1] = d1;
                    r->a[7] += 8u;                 /* 0x094896..0x094898 addq.l #$8,a7 */
                }
            }

            wr32(m, a3 + 0x04u, d0);               /* 0x0948A2 move.l d0,$4(a3) */
            wr32(m, a3 + 0x08u, d1);               /* 0x0948A6 move.l d1,$8(a3) */
            if (rd32(m, a3 + 0x0Cu) != 0u) {       /* 0x0948AA..0x0948AE tst.l $c(a3) ; beq $948be */
                uint32_t z = rd32(m, a3 + 0x0Cu) - 0x200u; /* 0x0948B0 subi.l #$200,$c(a3) */
                wr32(m, a3 + 0x0Cu, z);
                if (!z) wr32(m, a3 + 0x0Cu, 0);    /* 0x0948B8..0x0948BA */
            }
            if (rd32(m, a3 + 0x0Cu) == 0u) {       /* 0x0948BE tst.l $c(a3) ; bne $94934 */
                /* 0x0948C2..0x094930: damage, flash and removal */
                if (run_petal_hit_check(m, r, a4, a5, a3, d0, d1, 0x000948F0u, 0x0009490Au) < 0) {
                    return -1;
                }
            }
        }
        d6w = (uint16_t)((d6w + rd16(m, a4 + 0x78u)) & 0x3FFFu); /* 0x094934..0x094938 */
        r->a[3] += 0x1Eu;                          /* 0x09493C lea.l $1e(a3),a3 */
        d7w = (uint16_t)(d7w - 1u);                /* 0x094940 dbra d7,$947be */
    } while (d7w != 0xFFFFu);

    r->d[6] = set_word(r->d[6], d6w);
    r->d[7] = set_word(r->d[7], d7w);
    push_long(m, r, 0x00094948u);                  /* 0x094944 jsr $950ae(pc) */
    sub_0950AE(m, r);
    if (rd16(m, a4 + 0x86u) != 0u) {               /* 0x094948..0x09494C tst.w $86(a4) ; beq $95176 */
        wr16(m, a4 + 0x86u, (uint16_t)(rd16(m, a4 + 0x86u) - 1u)); /* 0x094950 subq.w #$1,$86(a4) */
    }
    r->pc = rd32(m, r->a[7]);
    return Gl_095176(m, r);                        /* 0x094954 bra.w $95176 */

L_09495C:
    /* 0x09495C: all remaining petals are in state 2. */
    wr16(m, a4 + 0x7Cu, 0x012Cu);                  /* 0x09495C move.w #$12c,$7c(a4) */
    wr32(m, a4 + 0x04u, 0x0009496Au);              /* 0x094962 move.l #$9496a,$4(a4) */

hold:
    phase = 0x09496Au;
    ret = 0x094974u;
    goto check_ring;
resize:
    phase = 0x094AB4u;
    ret = 0x094AC0u;
    goto check_ring;
slow:
    phase = 0x094C16u;
    ret = 0x094C22u;
    goto check_ring;
release:
    phase = 0x094D74u;
    ret = 0x094D80u;
check_ring:
    /* 0x09496A..0x094974, 0x094AB4..0x094AC0,
       0x094C16..0x094C22, 0x094D74..0x094D80 */
    if (!rd16(m, a5 - 0x5CE4u)) {
        push_long(m, r, ret);
        if (Gl_095092(m, r) < 0) return -1;
        if ((uint16_t)r->d[0]) goto active;
    }
    wr16(m, a4, 0);                                  /* 0x094958 */
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4;
    return 0;

active:
    if (phase == 0x09496Au && !rd16(m, a4+0x86)) {  /* 0x094976..0x09497A */
        wr16(m, a4+0x7C, 300);                        /* 0x094A84 */
        int32_t delta = rd32(m, a4+0x74) == 0x780000 ? -0x380000 : 0x380000;
        r->d[0] = (uint32_t)(delta / 299);            /* 0x094A8A..0x094AA0 */
        wr32(m, a4+0x88, r->d[0]);                   /* 0x094AA8 */
        wr32(m, a4+4, 0x094AB4);                     /* 0x094AAC */
        goto resize;
    }
    if (phase == 0x094AB4u && !rd16(m, a4+0x7C)) {  /* 0x094AC4..0x094AC8 */
        wr16(m, a4+0x86, 120);                        /* 0x094BF2 */
        wr16(m, a4+0x7C, 60);                         /* 0x094BF8 */
        int32_t speed = -(int16_t)rd16(m, a4+0x7E);   /* 0x094BFE..0x094C04 */
        r->d[0] = (uint32_t)(speed % 59) << 16 | (uint16_t)(speed / 59);
        wr16(m, a4+0x88, r->d[0]);                   /* 0x094C06..0x094C0A */
        wr32(m, a4+4, 0x094C16);                     /* 0x094C0E */
        goto slow;
    }
    if (phase == 0x094C16u && !rd16(m, a4+0x7C)) {  /* 0x094C26..0x094C2A */
        wr16(m, a4+0x7C, 8);                          /* 0x094D5A */
        int16_t level = rd16(m, a5-0x5CF0);           /* 0x094D60 */
        r->d[0] = set_word(r->d[0], level);
        wr16(m, a4+0x82, rd16(m, 0x09560Eu + 2*level)); /* 0x094D64 */
        wr32(m, a4+4, 0x094D74);                     /* 0x094D6C */
        goto release;
    }

    /* The three orbital phases use identical loops at different PCs.
       Keep their JSR return addresses separate for the stack image. */
    uint32_t trig = phase == 0x09496A ? 0x0949B4 : phase == 0x094AB4 ? 0x094B02 : 0x094C64;
    if (phase != 0x094D74) {
        /* 0x09497E..0x09498A, 0x094ACC..0x094AD8, 0x094C2E..0x094C3A */
        push_long(m, r, trig - 0x32u);
        sub_095040(m, r);
        r->d[0] = set_word(r->d[0], rd16(m, a4+0x7E));
        wr16(m, a4+0x38, (rd16(m, a4+0x38) + r->d[0]) & 0x3FFF);
    }
    /* 0x094990..0x09499E, 0x094ADE..0x094AEC,
       0x094C40..0x094C4E, 0x094D84..0x094D92 */
    r->a[3] = a4 + 0xA0;
    d6w = rd16(m, a4+0x38);
    for (d7w = 11; d7w != 0xFFFF; --d7w) {
        uint32_t p = r->a[3];
        r->d[6] = set_word(r->d[6], d6w);
        r->d[7] = set_word(r->d[7], d7w);
        if ((int16_t)rd16(m, p) >= 0) {
            uint32_t hit = trig + 0x66;
            if (phase == 0x094D74) {
                hit = 0x094E46;
                if (!rd16(m, a4+0x7C)) {             /* 0x094D96..0x094D9A */
                    if (rd16(m, p) < 3) {             /* 0x094D9E..0x094DC2 */
                        wr16(m, p, 3);
                        wr32(m, p+0x10, 0);
                        wr32(m, p+0x14, 0);
                        uint16_t angle = d6w >> 6;
                        if (rd32(m, a4+0x74) != 0x400000) angle ^= 0x80;
                        r->d[0] = set_word(r->d[0], angle);
                        wr8(m, p+3, angle);
                    }
                    /* 0x094DC6..0x094DFA: approach target velocity by 1/32. */
                    int16_t speed = rd16(m, a4+0x82);
                    r->d[2] = set_word(r->d[2], speed);
                    r->d[1] = (r->d[1] & ~255u) | rd8(m, p+3);
                    for (unsigned axis = 0; axis < 2; ++axis) {
                        r->d[0] = (r->d[0] & ~255u) | (uint8_t)r->d[1];
                        push_long(m, r, axis ? 0x094DEE : 0x094DD6);
                        if (axis) sub_009E4E(m, r);
                        else sub_009E5E(m, r);
                        uint32_t vaddr = p+0x10+4*axis;
                        uint32_t v = rd32(m, vaddr);
                        int32_t target = (speed * (int16_t)r->d[0]) >> 14;
                        wr32(m, vaddr, v + ((int32_t)((uint32_t)target - v) >> 5));
                    }
                    /* 0x094DFE..0x094E0E */
                    r->d[0] = rd32(m, p+0x10);
                    r->d[1] = rd32(m, p+0x14);
                    wr32(m, p+4, rd32(m, p+4) + r->d[0]);
                    wr32(m, p+8, rd32(m, p+8) + r->d[1]);
                    wr8(m, p+2, rd8(m, p+2)+8);
                }
            } else {
                /* 0x0949A2..0x0949E6, 0x094AF0..0x094B34, 0x094C52..0x094C96 */
                r->d[2] = (uint32_t)((int32_t)rd32(m, a4+0x74) >> 8);
                int16_t radius = r->d[2];
                r->d[0] = set_word(r->d[0], d6w >> 4);
                r->d[1] = set_word(r->d[1], d6w >> 4);
                push_long(m, r, trig);
                if (Gl_00A454(m, r) < 0) return -1;
                r->d[3] = (uint32_t)(((int16_t)r->d[0] * radius) >> 14);
                r->d[0] = set_word(r->d[0], r->d[1]);
                push_long(m, r, trig + 16);
                if (Gl_00A3F6(m, r) < 0) return -1;
                r->d[0] = (uint32_t)(((int16_t)r->d[0] * radius) >> 14);
                r->d[3] += rd32(m, a4+0x6C);
                r->d[0] += rd32(m, a4+0x70);
                wr32(m, p+4, r->d[3]);
                wr32(m, p+8, r->d[0]);
                r->d[2] = set_word(r->d[2], ((d6w + 0x1000) & 0x3FFF) >> 6);
                wr8(m, p+2, r->d[2]);
            }
            /* 0x0949EA..0x094A5A, 0x094B38..0x094BA8,
               0x094C9A..0x094D0A, 0x094E12..0x094E86 */
            if (rd16(m, p) != 4) {
                r->d[0] = rd32(m, p+4);
                r->d[1] = rd32(m, p+8);
            }
            if (run_petal_hit_check(m,r,a4,a5,p,r->d[0],r->d[1],hit,hit+26) < 0)
                return -1;
        }
        /* 0x094A5E..0x094A6A, 0x094BAC..0x094BB8,
           0x094D0E..0x094D1A, 0x094E8A..0x094E96 */
        d6w = (d6w + rd16(m, a4+0x78)) & 0x3FFF;
        r->a[3] += 30;
    }
    r->d[6] = set_word(r->d[6], d6w);
    r->d[7] = set_word(r->d[7], d7w);

    if (phase == 0x09496A) {                         /* 0x094A6E..0x094A80 */
        uint32_t timer = a4 + ((int16_t)rd16(m, a4+0x86) > 0 ? 0x86 : 0x7C);
        wr16(m, timer, rd16(m, timer)-1);
    } else if (phase == 0x094AB4) {                  /* 0x094BBC..0x094BEE */
        wr16(m, a4+0x7C, rd16(m, a4+0x7C)-1);
        r->d[0] = rd32(m, a4+0x88);
        int32_t radius = rd32(m, a4+0x74) + r->d[0];
        if (radius < 0x400000) radius = 0x400000;
        if (radius > 0x780000) radius = 0x780000;
        wr32(m, a4+0x74, radius);
    } else if (phase == 0x094C16) {
        if (rd16(m, a4+0x86)) {                       /* 0x094D1E..0x094D28 */
            wr16(m, a4+0x86, rd16(m, a4+0x86)-1);
        } else {
            wr16(m, a4+0x7C, rd16(m, a4+0x7C)-1);   /* 0x094D2C..0x094D34 */
            if (rd16(m, a4+0x7E)) {                   /* 0x094D38..0x094D56 */
                uint16_t step = rd16(m, a4+0x88);
                int16_t speed = rd16(m, a4+0x7E) + step;
                wr16(m, a4+0x7E, speed);
                r->d[1] = set_word(r->d[1], step + (speed < 0 ? -speed : speed));
                r->d[0] = set_word(r->d[0], step * 2);
                if ((uint16_t)r->d[1] <= (uint16_t)r->d[0]) wr16(m, a4+0x7E, 0);
            }
        }
    } else {                                         /* 0x094E9A..0x094EB0 */
        if (rd16(m, a4+0x90)) wr16(m, a4+0x90, rd16(m, a4+0x90)-1);
        if (rd16(m, a4+0x7C)) wr16(m, a4+0x7C, rd16(m, a4+0x7C)-1);
    }
    r->pc = rd32(m, r->a[7]);
    return Gl_095218(m, r);
}
