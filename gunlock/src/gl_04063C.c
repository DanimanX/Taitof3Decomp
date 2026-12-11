/* ROM 0x04063C: per-frame state dispatch for the "sine drift" object -- advance
 * the frame byte at A4+0x6A; below 0x80 run the two 0x009E4E/0x009E5E table
 * lookups and integrate into A4+0x0C/0x10, then the 0x040A8C tail (collision
 * 0x030798, frame step 0x040DBC + projection 0x02B310, 0x03058A).  Above it,
 * switch to the 0x040572 velocity path or step the 0x0405D4 timer block, both
 * of which land in 0x0409BA. */
#include "gl_auto.h"

/* ROM 0x009E4E: sine table lookup -- D0.b indexes the word table at ROM
 * 0x009EF6, result sign-extended into D0, A0 = table base. */
static int sGl_009E4E(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x0009EF6u;                                          /* 0x009E4E lea */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0xFFu);         /* 0x009E52 andi.w #$ff */
    r->d[0] = (r->d[0] & 0xFFFF0000u) |
              rd16(m, 0x0009EF6u + 2u * (r->d[0] & 0xFFu));         /* 0x009E56 move.w (a0,d0.w*2) */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu);     /* 0x009E5A ext.l */
    r->a[7] += 4u;                                                 /* 0x009E5C rts */
    return 0;
}

/* ROM 0x009E5E: cosine table lookup -- same as 0x009E4E, table ROM 0x009F76. */
static int sGl_009E5E(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x0009F76u;                                          /* 0x009E5E lea */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0xFFu);         /* 0x009E62 andi.w #$ff */
    r->d[0] = (r->d[0] & 0xFFFF0000u) |
              rd16(m, 0x0009F76u + 2u * (r->d[0] & 0xFFu));         /* 0x009E66 move.w (a0,d0.w*2) */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu);     /* 0x009E6A ext.l */
    r->a[7] += 4u;                                                 /* 0x009E6C rts */
    return 0;
}

/* ROM 0x040572: set the 0xB0/0xBC velocity pair from the two sine tables scaled
 * by A4+0x64, arm the 0x62 frame counter, then ease A4+0x18/0x1C toward them
 * and fall into 0x040852 and 0x0409BA. */
static int sGl_040572(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int32_t d0, d2;
    int16_t mw;

    d2 = (int32_t)rd32(m, a4 + 0x64u);                             /* 0x040572 move.l $64(a4),d2 */
    mw = (int16_t)d2;
    push_long(m, r, 0x04057Cu);                                    /* 0x040576 jsr 0x009E5E */
    if (sGl_009E5E(m, r) < 0) return -1;
    d0 = (int32_t)r->d[0] >> 8;                                    /* 0x04057C asr.l #$8,d0 */
    d0 = (int32_t)(int16_t)((uint32_t)d0 & 0xFFFFu) * (int32_t)mw; /* 0x04057E muls.w d2,d0 */
    d0 >>= 6;                                                      /* 0x040580 asr.l #$6,d0 */
    wr32(m, a4 + 0xB0u, (uint32_t)d0);                             /* 0x040582 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu);       /* 0x040586 move.w d1,d0 */
    push_long(m, r, 0x04058Eu);                                    /* 0x040588 jsr 0x009E4E */
    if (sGl_009E4E(m, r) < 0) return -1;
    d0 = (int32_t)r->d[0] >> 8;                                    /* 0x04058E asr.l #$8,d0 */
    d0 = (int32_t)(int16_t)((uint32_t)d0 & 0xFFFFu) * (int32_t)mw; /* 0x040590 muls.w d2,d0 */
    d0 >>= 6;                                                      /* 0x040592 asr.l #$6,d0 */
    wr32(m, a4 + 0xBCu, (uint32_t)d0);                             /* 0x040594 */
    wr16(m, a4 + 0x62u, 3u);                                       /* 0x040598 */
    wr8(m, a4 + 0x8Au, 0xFFu);                                     /* 0x04059E st.b $8a(a4) */
    wr32(m, a4 + 0x04u, 0x000405AAu);                              /* 0x0405A2 */

    /* ---- 0x0405AA ---- */
    d0 = (int32_t)rd32(m, a4 + 0xB0u) - (int32_t)rd32(m, a4 + 0x18u); /* 0x0405AA */
    d0 >>= 7;                                                      /* 0x0405B2 asr.l #$7 */
    r->d[1] = (uint32_t)(d0 >> 1);                                 /* 0x0405B4 move.l d0,d1 ; asr.l #1 */
    d0 += (int32_t)r->d[1];                                        /* 0x0405B8 add.l d1,d0 */
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + (uint32_t)d0);       /* 0x0405BA */
    d0 = (int32_t)rd32(m, a4 + 0xBCu) - (int32_t)rd32(m, a4 + 0x1Cu); /* 0x0405BE */
    d0 >>= 4;                                                      /* 0x0405C6 asr.l #$4 */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + (uint32_t)d0);       /* 0x0405C8 */
    push_long(m, r, 0x0405D2u);                                    /* 0x0405CC jsr 0x040852 */
    if (Gl_040852(m, r) < 0) return -1;
    return Gl_0409BA(m, r);                                        /* 0x0405D0 jmp 0x0409BA */
}

/* ROM 0x0405D4: decrement the A4+0x88 timer (0x04060A refreshes the 0x76 frame
 * counter every 8 ticks while it runs), then ease A4+0x1C toward A4+0x64 and
 * hand over to 0x0409BA. */
static int sGl_0405D4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;
    int32_t d0;

    w = (uint16_t)(rd16(m, a4 + 0x88u) - 1u);                      /* 0x0405D4 subq.w */
    wr16(m, a4 + 0x88u, w);
    if (w == 0u) {                                                 /* 0x0405D8 bhi */
        wr32(m, a4 + 0x04u, 0x000405E8u);                          /* 0x0405DA */
        wr16(m, a4 + 0x76u, 3u);                                   /* 0x0405E2 */
    } else {
        /* ---- 0x04060A (unlisted block) ---- */
        if ((rd16(m, a4 + 0x88u) & 7u) == 0u)                      /* 0x04060A/0x04060E */
            wr16(m, a4 + 0x76u, (uint16_t)(rd16(m, a4 + 0x76u) + 1u)); /* 0x040614/0x04061A */
    }
    /* ---- 0x0405E8 ---- */
    d0 = (int32_t)rd32(m, a4 + 0x64u);                             /* 0x0405E8 */
    if (rd8(m, a4 + 0xD2u) == 0u) d0 = -d0;                        /* 0x0405EC/0x0405F2 */
    d0 -= (int32_t)rd32(m, a4 + 0x1Cu);                            /* 0x0405F4 */
    d0 >>= 5;                                                      /* 0x0405F8 asr.l #$5 */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + (uint32_t)d0);       /* 0x0405FA */
    d0 = (int32_t)rd32(m, a4 + 0x1Cu);                             /* 0x0405FE */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + (uint32_t)d0);       /* 0x040602 */
    return Gl_0409BA(m, r);                                        /* 0x040606 jmp 0x0409BA */
}

/* ROM 0x040A8C: alternate 0x0409BA-style tail -- collision test 0x030798,
 * frame advance via 0x040DBC (with D3-D6/A0 preserved), 0x02B310 projection,
 * 0x03058A, then the on-screen Z flag at A4+0xD0. */
static int sGl_040A8C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;
    uint8_t b;

    push_long(m, r, 0x040A92u);                                    /* 0x040A8C jsr 0x030798 */
    if (Gl_030798(m, r) < 0) return -1;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu);       /* 0x040A92 move.w d1,d0 */
    if ((r->d[1] & 0xFFFFu) != 0u) {                               /* 0x040A94 beq */
        w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[1]);   /* 0x040A96 sub.w */
        wr16(m, a4 + 0x36u, w);
        if ((int16_t)w < 0) return -1;                             /* 0x040A9A -> 0x040D74 */
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0)                      /* 0x040A9E/0x040AA2 */
            wr16(m, a4 + 0x3Au, 1u);                               /* 0x040AA4 */
    }
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);       /* 0x040AAA */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x3Au);       /* 0x040AAE */
    if ((int16_t)(r->d[0] & 0xFFFFu) >= 0) {                       /* 0x040AB2 bmi */
        r->d[0] = (r->d[0] & 0xFFFF0000u) |
                  (uint16_t)((r->d[0] & 0xFFFFu) - 1u);            /* 0x040AB4 subq.w */
        wr16(m, a4 + 0x3Au, (uint16_t)r->d[0]);                    /* 0x040AB6 */
        if ((int16_t)(r->d[0] & 0xFFFFu) >= 0)                     /* 0x040ABA bmi */
            r->d[3] = 2u;                                          /* 0x040ABC moveq #2 */
    }
    b = (uint8_t)(rd8(m, a4 + 0x6Au) + 8u);                        /* 0x040ABE/0x040AC2 */
    w = (uint16_t)((r->d[5] & 0xFF00u) | b);
    w = (uint16_t)((int16_t)w >> 4);                               /* 0x040AC4 asr.w #$4 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(w & 0x000Fu);   /* 0x040AC6 andi.w #$f */
    r->d[0] = rd32(m, a4 + 0x08u);                                 /* 0x040ACA */
    r->d[1] = rd32(m, a4 + 0x0Cu);                                 /* 0x040ACE */
    r->d[2] = rd32(m, a4 + 0x10u);                                 /* 0x040AD2 */
    r->a[0] = 0x000C0EA4u;                                         /* 0x040AD6 lea */

    /* ---- 0x040ADC (also a standalone ROM entry) ---- */
    push_long(m, r, 0x040AE2u);                                    /* 0x040ADC jsr 0x029BD8 */
    if (Gl_029BD8(m, r) < 0) return -1;
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);                        /* 0x040AE2 */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);                        /* 0x040AE6 */
    push_long(m, r, r->a[0]);                                      /* 0x040AEA movem.l d3-d6/a0,-(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);
    push_long(m, r, 0x040AF2u);                                    /* 0x040AEE jsr 0x040DBC */
    if (Gl_040DBC(m, r) < 0) return -1;
    r->d[3] = rd32(m, r->a[7] + 0u);                               /* 0x040AF2 movem.l (a7)+ */
    r->d[4] = rd32(m, r->a[7] + 4u);
    r->d[5] = rd32(m, r->a[7] + 8u);
    r->d[6] = rd32(m, r->a[7] + 12u);
    r->a[0] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | (r->d[4] & 0xFFu);         /* 0x040AF6 move.b d4,d7 */
    r->d[0] = rd32(m, a4 + 0x08u);                                 /* 0x040AF8 */
    r->d[1] = rd32(m, a4 + 0x0Cu);                                 /* 0x040AFC */
    r->d[2] = rd32(m, a4 + 0x10u);                                 /* 0x040B00 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);       /* 0x040B04 */
    push_long(m, r, 0x040B0Eu);                                    /* 0x040B08 jsr 0x02B310 */
    if (Gl_02B310(m, r) < 0) return -1;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x24u);       /* 0x040B0E */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x26u);       /* 0x040B12 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (r->d[7] & 0xFFu);         /* 0x040B16 move.b d7,d4 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 6u;                        /* 0x040B18 move.w #6,d2 */
    push_long(m, r, 0x040B22u);                                    /* 0x040B1C jsr 0x03058A */
    if (Gl_03058A(m, r) < 0) return -1;
    r->d[0] = rd32(m, a4 + 0x3Cu);                                 /* 0x040B22 */
    r->d[0] = r->d[0] & 0xFF00FF00u;                               /* 0x040B26 andi.l */
    wr8(m, a4 + 0xD0u, (r->d[0] == 0u) ? 0x00u : 0xFFu);           /* 0x040B2C sne.b */
    r->a[7] += 4u;                                                 /* 0x040B30 rts */
    return 0;
}

int Gl_04063C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int32_t d0, d2, d3;
    uint16_t w, d1w;

    wr8(m, a4 + 0xD4u, 0xFFu);                                     /* 0x04063C st.b $d4(a4) */
    wr32(m, a4 + 0x04u, 0x00040648u);                              /* 0x040640 */
    r->d[0] = 0u;                                                  /* 0x040648 moveq #0,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x6Au);        /* 0x04064A move.b */
    w = (uint16_t)((r->d[0] & 0x00FFu) + 1u);                      /* 0x04064E addq.b #1 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(w & 0x00FFu);
    if ((w & 0x0080u) == 0u) goto body;                            /* 0x040650 bpl */

    /* ---- frame byte overflowed 0x7F: drift re-init path, 0x040652 ---- */
    wr8(m, a4 + 0x6Au, 0x00u);                                     /* 0x040652 sf.b */
    wr16(m, a4 + 0x60u, 0xC000u);                                  /* 0x040656 */
    wr16(m, a4 + 0x38u, 0xC000u);                                  /* 0x04065C */
    d2 = (int32_t)rd32(m, a4 + 0x80u);                             /* 0x040662 */
    d3 = d2 >> 2;                                                  /* 0x040668 asr.l #$2 */
    d2 = d2 + d3;                                                  /* 0x04066A add.l */
    d2 = -d2;                                                      /* 0x04066C neg.l */
    wr32(m, a4 + 0x1Cu, (uint32_t)d2);                             /* 0x04066E */
    wr8(m, a4 + 0xD2u, 0x00u);                                     /* 0x040672 sf.b */
    d0 = (int32_t)(uint16_t)(rd16(m, r->a[5] - 0x7F08u) & 0x000Fu);/* 0x040676/0x04067A */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)d0;
    d1w = rd16(m, 0x0004061Cu + 2u * (uint16_t)d0);                /* 0x04067E */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
    if (d1w != 0xC000u)                                            /* 0x040682/0x040686 */
        return sGl_040572(m, r);
    wr32(m, a4 + 0x04u, 0x000405D4u);                              /* 0x04068A */
    wr16(m, a4 + 0x88u, 0x0018u);                                  /* 0x040692 */
    return sGl_0405D4(m, r);                                       /* 0x040698 jmp 0x0405D4 */

body:
    /* ---- 0x04069C: table lookups and position integration ---- */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (r->d[0] & 0xFFu);         /* 0x04069C move.b d0,d1 */
    wr8(m, a4 + 0x6Au, (uint8_t)(r->d[0] & 0xFFu));                /* 0x04069E */
    push_long(m, r, 0x0406A8u);                                    /* 0x0406A2 jsr 0x009E4E */
    if (sGl_009E4E(m, r) < 0) return -1;
    d0 = (int32_t)r->d[0] >> 7;                                    /* 0x0406A8 asr.l #$7 */
    d0 = -d0;                                                      /* 0x0406AA neg.l */
    wr32(m, a4 + 0x20u, (uint32_t)d0);                             /* 0x0406AC */
    wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) + (uint32_t)d0);       /* 0x0406B0 add.l */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[1] & 0xFFu);         /* 0x0406B4 move.b d1,d0 */
    push_long(m, r, 0x0406BCu);                                    /* 0x0406B6 jsr 0x009E5E */
    if (sGl_009E5E(m, r) < 0) return -1;
    d0 = (int32_t)r->d[0] >> 8;                                    /* 0x0406BC asr.l #$8 */
    d0 = (int32_t)(int16_t)((uint32_t)d0 & 0xFFFFu) *
         (int32_t)(int16_t)rd16(m, a4 + 0x66u);                    /* 0x0406BE muls.w */
    d0 >>= 6;                                                      /* 0x0406C2 asr.l #$6 */
    wr32(m, a4 + 0x1Cu, (uint32_t)d0);                             /* 0x0406C4 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + (uint32_t)d0);       /* 0x0406C8 add.l */
    return sGl_040A8C(m, r);                                       /* 0x0406CC jmp 0x040A8C */
}
