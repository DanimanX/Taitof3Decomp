/* ROM 0x0D0076: one step of a 16-frame-progress animation driver for the
 * object at A4. It walks the counter A4+0x10 up or down (in the "phase 0x20"
 * case), then calls one of two blit-list builders with a bit-mask in D7:
 * 0x0D01AC (ascending phase, one or two 0x30/0x0A descriptors per row) or
 * 0x0D0276 (one descriptor per row from the sprite tables), and finally
 * decrements A4+0x0E and re-arms the task slot A4+4 with 0x0D0076 or
 * 0x0D00F0 depending on whether the timer is still >= 0x3C. */
#include "ea_auto.h"

/* 0x0D01AC: for the 5 rows of the 16-byte record table at 0x0D0434 (record
 * selected by (A4+0x10 >> 2) & 0xF), read the signed span (a3[2]-a3[0]) and
 * turn it into sprite sizes through the table at 0x0D03F0; D7's bits gate
 * which rows emit an 18-byte descriptor (0x30 = main, 0x0A = overlay with the
 * fixed long 0x3FE4A). */
static void call_0D01AC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a0 = r->a[0], a1 = r->a[1], a2, a3;
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d4 = r->d[4], d5 = r->d[5], d6 = r->d[6], d7 = r->d[7];
    uint16_t t;

    t = (uint16_t)(rd16(m, a4 + 0x10u) >> 2);       /* 0D01AC move.w 10(a4),d0 */
    d0 = (d0 & 0xFFFF0000u) | t;                    /* 0D01B0 lsr.w #2 */
    d5 = (d5 & 0xFFFF0000u) | t;                    /* 0D01B2 move.w d0,d5 */
    t &= 0x000Fu;                                   /* 0D01B4 andi.w #$f */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(t << 4);   /* 0D01B8 lsl.w #4 */
    a3 = 0x000D0434u + (uint32_t)(t << 4);          /* 0D01BA lea $d0434(pc) */
    t = (uint16_t)((d5 & 0xFFFFu) >> 4);            /* 0D01C0 lsr.w #4,d5 */
    d5 = (d5 & 0xFFFF0000u) | (uint16_t)(t + 2u);   /* 0D01C2 addq.w #2,d5 */
    a2 = 0x000D03F0u;                               /* 0D01C4 lea $d03f0(pc) */
    d6 = (d6 & 0xFFFF0000u) | 4u;                   /* 0D01C8 moveq #4,d6 */

    for (;;) {
        d2 = (d2 & 0xFFFF0000u) | rd16(m, a3 + 2u); /* 0D01CA move.w 2(a3),d2 */
        d1 = (d1 & 0xFFFF0000u) | rd16(m, a3);      /* 0D01CE move.w (a3),d1 */
        d2 = (d2 & 0xFFFF0000u) |                   /* 0D01D0 sub.w d1,d2 */
             (uint16_t)((d2 & 0xFFFFu) - (d1 & 0xFFFFu));
        if ((int16_t)(d2 & 0xFFFFu) > 0) {          /* 0D01D2 ble.w */
            uint16_t span = (uint16_t)d2;
            uint32_t off = (uint32_t)(int32_t)(int16_t)span * 4;

            d3 = (d3 & 0xFFFF0000u) | rd16(m, a2 + off + 2u); /* 0D01D6 */
            d2 = (d2 & 0xFFFF0000u) | rd16(m, a2 + off);      /* 0D01DA */
            d4 = (d4 & 0xFFFF0000u) |                         /* 0D01DE..E0 */
                 (uint16_t)((d2 & 0xFFFFu) >> 5);
            d5 = (d5 & 0xFFFF0000u) | (uint16_t)((d5 & 0xFFFFu) & 7u); /* 0D01E2 */
            {   /* 0D01E6 move.w ([$12,a4],d5.w*2),d0: full-format I/IS = 0101,
                 * memory-indirect POST-indexed, word base displacement, no
                 * outer displacement -> word at (long)[A4+0x12] + D5.w*2 */
                uint16_t idx = (uint16_t)rd16(
                    m, rd32(m, a4 + 0x12u) +
                       (uint32_t)(int32_t)(int16_t)(d5 & 0xFFFFu) * 2);
                d0 = (d0 & 0xFFFF0000u) | idx;
                /* 0D01EC movea.l $386(a16,d0.w*4),a1 -> table at 0x0D0574 */
                a1 = rd32(m, 0x000D0574u +
                          (uint32_t)(int32_t)(int16_t)idx * 4);
            }
            d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x0Au);  /* 0D01F4 */
            d1 = (d1 & 0xFFFF0000u) |                       /* 0D01F8 add.w c(a4) */
                 (uint16_t)((d1 & 0xFFFFu) + rd16(m, a4 + 0x0Cu));
            d0 = (d0 & 0xFFFF0000u) | (uint16_t)((d0 & 0xFFFFu) - 8u); /* 0D01FC */
            d0 = (d0 & 0xFFFF0000u) |                       /* 0D01FE add.w d4,d0 */
                 (uint16_t)((d0 & 0xFFFFu) + (d4 & 0xFFFFu));
            d0 = (d0 & 0xFFFF0000u) |                       /* 0D0200 sub 1bc4(a5) */
                 (uint16_t)((d0 & 0xFFFFu) - rd16(m, a5 + 0x1BC4u));
            d1 = (d1 & 0xFFFF0000u) |                       /* 0D0204 sub 1bc6(a5) */
                 (uint16_t)((d1 & 0xFFFFu) - rd16(m, a5 + 0x1BC6u));

            if ((int16_t)(d7 & 0xFFFFu) < 0 &&           /* 0D0208 tst.w / bpl */
                rd16(m, a5 + 0x1CF0u) != 0) {            /* 0D020C */
                a0 = rd32(m, a5 + 0x1D00u);              /* 0D0212 movea.l */
                a0 -= 2u; wr16(m, a0, 0u);               /* 0D0216 */
                a0 -= 2u; wr16(m, a0, 0u);               /* 0D021A */
                a0 -= 2u; wr16(m, a0, 0x0030u);          /* 0D021E */
                a0 -= 2u; wr16(m, a0, (uint16_t)d1);     /* 0D0222 */
                a0 -= 2u; wr16(m, a0, (uint16_t)d0);     /* 0D0224 */
                a0 -= 2u; wr16(m, a0, (uint16_t)d2);     /* 0D0226 */
                a0 -= 2u; wr16(m, a0, (uint16_t)d3);     /* 0D0228 */
                a0 -= 4u; wr32(m, a0, a1);               /* 0D022A */
                wr16(m, a5 + 0x1CF0u,                    /* 0D022C subq.w #1 */
                     (uint16_t)(rd16(m, a5 + 0x1CF0u) - 1u));
                wr32(m, a5 + 0x1D00u, a0);               /* 0D0230 */
            }

            d0 = (d0 & 0xFFFF0000u) | (uint16_t)((d0 & 0xFFFFu) - 8u); /* 0D0234 */
            d0 = (d0 & 0xFFFF0000u) |                       /* 0D0236 add.w d4,d0 */
                 (uint16_t)((d0 & 0xFFFFu) + (d4 & 0xFFFFu));

            if (((d7 >> 14) & 1u) &&                        /* 0D0238 btst #$e,d7 */
                rd16(m, a5 + 0x1CF0u) != 0) {                /* 0D023E */
                a0 = rd32(m, a5 + 0x1D00u);                  /* 0D0244 */
                a0 -= 2u; wr16(m, a0, 0u);                   /* 0D0248 */
                a0 -= 2u; wr16(m, a0, 0u);                   /* 0D024C */
                a0 -= 2u; wr16(m, a0, 0x000Au);              /* 0D0250 */
                a0 -= 2u; wr16(m, a0, (uint16_t)d1);         /* 0D0254 */
                a0 -= 2u; wr16(m, a0, (uint16_t)d0);         /* 0D0256 */
                a0 -= 2u; wr16(m, a0, (uint16_t)d2);         /* 0D0258 */
                a0 -= 2u; wr16(m, a0, (uint16_t)d3);         /* 0D025A */
                a0 -= 4u; wr32(m, a0, 0x0003FE4Au);          /* 0D025C */
                wr16(m, a5 + 0x1CF0u,                        /* 0D0262 */
                     (uint16_t)(rd16(m, a5 + 0x1CF0u) - 1u));
                wr32(m, a5 + 0x1D00u, a0);                   /* 0D0266 */
            }
        }

        a3 += 2u;                                       /* 0D026A addq.w #2,a3 */
        d5 = (d5 & 0xFFFF0000u) |                       /* 0D026C subq.w #1,d5 */
             (uint16_t)((d5 & 0xFFFFu) - 1u);
        d7 = (d7 & 0xFFFF0000u) |                       /* 0D026E lsl.w #$2,d7 */
             (uint16_t)((d7 & 0xFFFFu) << 2);
        d6 = (d6 & 0xFFFF0000u) |                       /* 0D0270 dbra d6 */
             (uint16_t)((d6 & 0xFFFFu) - 1u);
        if ((uint16_t)d6 == 0xFFFFu)
            break;                                      /* 0D0274 rts */
    }

    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
    r->d[4] = d4; r->d[5] = d5; r->d[6] = d6; r->d[7] = d7;
    r->a[0] = a0; r->a[1] = a1; r->a[2] = a2; r->a[3] = a3;
    r->a[7] += 4u;
}

/* 0x0D0276: the same 5-row walk, but each row emits one descriptor chosen by
 * the byte table at 0x0D05A4 (negative = no sprite) through the pointer table
 * at 0x0D05B0, or, when D7 is non-negative, through 0x0D0574 directly. */
static void call_0D0276(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a0 = r->a[0], a1 = r->a[1], a2, a3;
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d4 = r->d[4], d5 = r->d[5], d6 = r->d[6], d7 = r->d[7];
    uint16_t t;

    t = (uint16_t)(rd16(m, a4 + 0x10u) >> 2);       /* 0D0276 */
    d0 = (d0 & 0xFFFF0000u) | t;
    d5 = (d5 & 0xFFFF0000u) | t;                    /* 0D027C */
    t &= 0x000Fu;                                   /* 0D027E */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(t << 4);   /* 0D0282 */
    a3 = 0x000D0434u + (uint32_t)(t << 4);          /* 0D0284 */
    t = (uint16_t)((d5 & 0xFFFFu) >> 4);            /* 0D028A */
    d5 = (d5 & 0xFFFF0000u) | (uint16_t)(t + 2u);   /* 0D028C */
    a2 = 0x000D03F0u;                               /* 0D028E */
    d6 = (d6 & 0xFFFF0000u) | 4u;                   /* 0D0292 */

    for (;;) {
        d2 = (d2 & 0xFFFF0000u) | rd16(m, a3 + 2u); /* 0D0294 */
        d1 = (d1 & 0xFFFF0000u) | rd16(m, a3);      /* 0D0298 */
        d2 = (d2 & 0xFFFF0000u) |                   /* 0D029A sub.w d1,d2 */
             (uint16_t)((d2 & 0xFFFFu) - (d1 & 0xFFFFu));
        if ((int16_t)(d2 & 0xFFFFu) > 0) {          /* 0D029C ble.w */
            uint16_t span = (uint16_t)d2;
            uint32_t off = (uint32_t)(int32_t)(int16_t)span * 4;

            d3 = (d3 & 0xFFFF0000u) | rd16(m, a2 + off + 2u); /* 0D02A0 */
            d2 = (d2 & 0xFFFF0000u) | rd16(m, a2 + off);      /* 0D02A4 */
            d4 = (d4 & 0xFFFF0000u) |                         /* 0D02A8..AA */
                 (uint16_t)((d2 & 0xFFFFu) >> 5);
            d5 = (d5 & 0xFFFF0000u) | (uint16_t)((d5 & 0xFFFFu) & 7u); /* 0D02AC */
            {   /* 0D02B0 move.w ([$12,a4],d5.w*2),d0: memory-indirect
                 * post-indexed (I/IS = 0101) -> word at (long)[A4+0x12]+D5.w*2 */
                uint16_t idx = (uint16_t)rd16(
                    m, rd32(m, a4 + 0x12u) +
                       (uint32_t)(int32_t)(int16_t)(d5 & 0xFFFFu) * 2);
                d0 = (d0 & 0xFFFF0000u) | idx;
                d1 = (d1 & 0xFFFF0000u) |                   /* 0D02B6 add.w c(a4) */
                     (uint16_t)((d1 & 0xFFFFu) + rd16(m, a4 + 0x0Cu));
                d1 = (d1 & 0xFFFF0000u) |                   /* 0D02BA */
                     (uint16_t)((d1 & 0xFFFFu) - rd16(m, a5 + 0x1BC6u));

                if ((int32_t)d7 < 0) {                      /* 0D02BE tst.l / bpl */
                    a1 = 0x000D05A4u;                       /* 0D02C2 lea $d05a4 */
                    if ((int8_t)rd8(m, a1 + (idx & 0xFFFFu)) < 0) /* 0D02C6 bmi */
                        goto alt_x;                         /* 0D0324 */
                    d0 = (d0 & 0xFFFF0000u) |               /* 0D02CE move.b (a1,d0) */
                         (uint16_t)(int16_t)(int8_t)rd8(m, a1 + (idx & 0xFFFFu));
                    d0 = (d0 & 0xFFFF0000u) |               /* 0D02D2 ext.w d0 */
                         (uint16_t)(int16_t)(int8_t)(uint8_t)(d0 & 0xFFu);
                    /* 0D02D4 movea.l $2da(a16,d0.w*4),a1 -> table 0x0D05B0 */
                    a1 = rd32(m, 0x000D05B0u +
                              (uint32_t)(int32_t)(int16_t)(d0 & 0xFFFFu) * 4);
                    if (rd8(m, a4 + 0x0Fu) & 2u)            /* 0D02DC btst #1,f(a4) */
                        a1 += 4u;                           /* 0D02E4 addq.w #4,a1 */
                    a1 = rd32(m, a1);                       /* 0D02E6 movea.l (a1),a1 */
                    d0 = (d0 & 0xFFFF0000u) |               /* 0D02E8 */
                         (uint16_t)(rd16(m, a4 + 0x0Au) - 0x10u);
                    d0 = (d0 & 0xFFFF0000u) |               /* 0D02F0 add.w d4,d0 */
                         (uint16_t)((d0 & 0xFFFFu) + (d4 & 0xFFFFu));
                    d0 = (d0 & 0xFFFF0000u) |               /* 0D02F2 */
                         (uint16_t)((d0 & 0xFFFFu) - rd16(m, a5 + 0x1BC4u));
                    if (rd16(m, a5 + 0x1CF0u) != 0) {       /* 0D02F6 */
                        a0 = rd32(m, a5 + 0x1D00u);         /* 0D02FC */
                        a0 -= 2u; wr16(m, a0, 0u);          /* 0D0300 */
                        a0 -= 2u; wr16(m, a0, 0u);          /* 0D0304 */
                        a0 -= 2u; wr16(m, a0, 0x000Au);     /* 0D0308 */
                        a0 -= 2u; wr16(m, a0, (uint16_t)d1);/* 0D030C */
                        a0 -= 2u; wr16(m, a0, (uint16_t)d0);/* 0D030E */
                        a0 -= 2u; wr16(m, a0, (uint16_t)d2);/* 0D0310 */
                        a0 -= 2u; wr16(m, a0, (uint16_t)d3);/* 0D0312 */
                        a0 -= 4u; wr32(m, a0, a1);          /* 0D0314 */
                        wr16(m, a5 + 0x1CF0u,               /* 0D0316 */
                             (uint16_t)(rd16(m, a5 + 0x1CF0u) - 1u));
                        wr32(m, a5 + 0x1D00u, a0);          /* 0D031A */
                    }
                    d0 = (d0 & 0xFFFF0000u) |               /* 0D031E addq.w #8,d0 */
                         (uint16_t)((d0 & 0xFFFFu) + 8u);
                    goto tail;                              /* 0D0320 bra */
                }
                /* 0D0334 movea.l $23e(a16,d0.w*4),a1 -> table 0x0D0574 */
                a1 = rd32(m, 0x000D0574u +
                          (uint32_t)(int32_t)(int16_t)(d0 & 0xFFFFu) * 4);
                d0 = (d0 & 0xFFFF0000u) |                   /* 0D033C */
                     (uint16_t)(rd16(m, a4 + 0x0Au) - 8u);
                d0 = (d0 & 0xFFFF0000u) |                   /* 0D0342 add.w d4,d0 */
                     (uint16_t)((d0 & 0xFFFFu) + (d4 & 0xFFFFu));
                d0 = (d0 & 0xFFFF0000u) |                   /* 0D0344 */
                     (uint16_t)((d0 & 0xFFFFu) - rd16(m, a5 + 0x1BC4u));
                if ((int16_t)(d7 & 0xFFFFu) < 0 &&          /* 0D0348 tst.w/bpl */
                    rd16(m, a5 + 0x1CF0u) != 0) {           /* 0D034C */
                    a0 = rd32(m, a5 + 0x1D00u);             /* 0D0352 */
                    a0 -= 2u; wr16(m, a0, 0u);              /* 0D0356 */
                    a0 -= 2u; wr16(m, a0, 0u);              /* 0D035A */
                    a0 -= 2u; wr16(m, a0, 0x0030u);         /* 0D035E */
                    a0 -= 2u; wr16(m, a0, (uint16_t)d1);    /* 0D0362 */
                    a0 -= 2u; wr16(m, a0, (uint16_t)d0);    /* 0D0364 */
                    a0 -= 2u; wr16(m, a0, (uint16_t)d2);    /* 0D0366 */
                    a0 -= 2u; wr16(m, a0, (uint16_t)d3);    /* 0D0368 */
                    a0 -= 4u; wr32(m, a0, a1);              /* 0D036A */
                    wr16(m, a5 + 0x1CF0u,                   /* 0D036C */
                         (uint16_t)(rd16(m, a5 + 0x1CF0u) - 1u));
                    wr32(m, a5 + 0x1D00u, a0);              /* 0D0370 */
                }
                goto tail;
alt_x:                                                     /* 0D0324 */
                d0 = (d0 & 0xFFFF0000u) |
                     (uint16_t)(rd16(m, a4 + 0x0Au) - 8u);
                d0 = (d0 & 0xFFFF0000u) |
                     (uint16_t)((d0 & 0xFFFFu) + (d4 & 0xFFFFu));
                d0 = (d0 & 0xFFFF0000u) |
                     (uint16_t)((d0 & 0xFFFFu) - rd16(m, a5 + 0x1BC4u));
            }
tail:                                              /* 0D0374 */
            d0 = (d0 & 0xFFFF0000u) | (uint16_t)((d0 & 0xFFFFu) - 8u);
            d0 = (d0 & 0xFFFF0000u) | (uint16_t)((d0 & 0xFFFFu) + (d4 & 0xFFFFu));
            if (((d7 >> 14) & 1u) &&                   /* 0D0378 btst #$e,d7 */
                rd16(m, a5 + 0x1CF0u) != 0) {          /* 0D037E */
                a0 = rd32(m, a5 + 0x1D00u);            /* 0D0384 */
                a0 -= 2u; wr16(m, a0, 0u);             /* 0D0388 */
                a0 -= 2u; wr16(m, a0, 0u);             /* 0D038C */
                a0 -= 2u; wr16(m, a0, 0x000Au);        /* 0D0390 */
                a0 -= 2u; wr16(m, a0, (uint16_t)d1);   /* 0D0394 */
                a0 -= 2u; wr16(m, a0, (uint16_t)d0);   /* 0D0396 */
                a0 -= 2u; wr16(m, a0, (uint16_t)d2);   /* 0D0398 */
                a0 -= 2u; wr16(m, a0, (uint16_t)d3);   /* 0D039A */
                a0 -= 4u; wr32(m, a0, 0x0003FE4Au);    /* 0D039C */
                wr16(m, a5 + 0x1CF0u,                  /* 0D03A2 */
                     (uint16_t)(rd16(m, a5 + 0x1CF0u) - 1u));
                wr32(m, a5 + 0x1D00u, a0);             /* 0D03A6 */
            }
        }

        a3 += 2u;                                      /* 0D03AA addq.w #2,a3 */
        d5 = (d5 & 0xFFFF0000u) |                      /* 0D03AC subq.w #1,d5 */
             (uint16_t)((d5 & 0xFFFFu) - 1u);
        d7 = d7 << 2;                                  /* 0D03AE lsl.l #$2,d7 */
        d6 = (d6 & 0xFFFF0000u) |                      /* 0D03B0 dbra d6 */
             (uint16_t)((d6 & 0xFFFFu) - 1u);
        if ((uint16_t)d6 == 0xFFFFu)
            break;                                     /* 0D03B4 rts */
    }

    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
    r->d[4] = d4; r->d[5] = d5; r->d[6] = d6; r->d[7] = d7;
    r->a[0] = a0; r->a[1] = a1; r->a[2] = a2; r->a[3] = a3;
    r->a[7] += 4u;
}

int Ea_0D0076(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t d6 = r->d[6], d7 = r->d[7];
    uint16_t v;

    v = rd16(m, a4 + 0x10u);                       /* 0D0076 move.w 10(a4),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | v;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | v;         /* 0D007A move.w d0,d1 */

    if ((v & 0x003Fu) != 0) {                      /* 0D007C andi.w #$3f / beq */
        if (v & 0x0020u) {                         /* 0D0082 btst #5 / beq */
            wr16(m, a4 + 0x10u, (uint16_t)(v + 1u)); /* 0D0088 addq.w #1 */
            d7 = 0x00007540u;                      /* 0D008C move.l #$7540,d7 */
            if ((rd16(m, a4 + 0x10u) & 0x003Fu) != 0) { /* 0D0092..0D009A */
                if (rd16(m, a4 + 0x0Eu) & 1u)      /* 0D009C btst #0 / beq */
                    d7 = 0x00003000u;              /* 0D00A6 */
                push_long(m, r, 0x000D00B0u);      /* 0D00AC bsr $d01ac */
                r->d[7] = d7;
                call_0D01AC(m, r);
                d7 = r->d[7];
                goto tail;
            }
        } else {
            wr16(m, a4 + 0x10u, (uint16_t)(v - 1u)); /* 0D00B2 subq.w #1 */
        }
    }

    d7 = 0x00005D40u;                              /* 0D00B6 move.l #$5d40,d7 */
    if (rd16(m, a4 + 0x0Eu) & 1u)                  /* 0D00BC btst #0 / beq */
        d7 = 0x00000C00u;                          /* 0D00C6 */
    push_long(m, r, 0x000D00D0u);                  /* 0D00CC bsr $d0276 */
    r->d[7] = d7;
    call_0D0276(m, r);
    d7 = r->d[7];

tail:                                              /* 0D00D0 */
    wr16(m, a4 + 0x0Eu, (uint16_t)(rd16(m, a4 + 0x0Eu) - 1u));
    if ((int16_t)rd16(m, a4 + 0x0Eu) >= (int16_t)0x3C) /* 0D00D4 cmpi/blt */
        wr32(m, a4 + 4u, 0x000D0076u);             /* 0D00DC */
    else
        wr32(m, a4 + 4u, 0x000D00F0u);             /* 0D00E6 */

    r->d[7] = d7;                                  /* D6 is the callee's spent dbra counter */
    r->a[7] = sp + 4u;                             /* 0D00EA rts */
    return 0;
}
