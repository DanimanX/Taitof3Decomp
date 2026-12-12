/* ROM 0x08622A: Run the wing firing sequences and update damage, drawing and collision. */
#include "gl_auto.h"

/* 0x03A51A (no capture reaches it yet, not counted): take a free 0x80-byte slot from 0x418A08 forward or 0x419A08
 * backward (bit 7 of the byte NOTed at A5+0x620A), store type D3.w, the
 * handler 0x039434[D3], D0-D2 at +8, D4 at +0x40 and clear the counters.
 * A1 = the slot or 0. D7 is saved/restored on the stack like the ROM. */
static int s03A51A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint8_t nb;
    uint16_t d7;

    r->a[7] -= 4u;                                 /* 0x03A51A move.l d7,-(a7) */
    wr32(m, r->a[7], r->d[7]);
    nb = (uint8_t)~rd8(m, a5 + 0x620Au);           /* 0x03A51C not.b $620a(a5) */
    wr8(m, a5 + 0x620Au, nb);

    if ((nb & 0x80u) != 0u) {                      /* 0x03A520 bmi.b $3a540 */
        a1 = 0x00419A08u;                          /* 0x03A540 lea.l $419a08.l,a1 */
        d7 = 0x001Fu;                              /* 0x03A546 move.w #$1f,d7 */
        for (;;) {
            a1 -= 0x80u;                           /* 0x03A54A lea.l -$80(a1),a1 */
            if (rd16(m, a1) == 0u)                 /* 0x03A54E tst.w (a1) */
                goto found;
            d7 = (uint16_t)(d7 - 1u);              /* 0x03A552 dbra d7,$3a54a */
            if (d7 == 0xFFFFu) {
                r->d[7] = rd32(m, r->a[7]);        /* 0x03A556 move.l (a7)+,d7 */
                r->a[7] += 4u;
                r->a[1] = 0u;                      /* 0x03A558 suba.l a1,a1 */
                r->a[7] += 4u;                     /* 0x03A55C rts */
                return 0;
            }
        }
    }

    a1 = 0x00418A08u;                              /* 0x03A522 lea.l $418a08.l,a1 */
    d7 = 0x001Fu;                                  /* 0x03A528 move.w #$1f,d7 */
    for (;;) {
        if (rd16(m, a1) == 0u)                     /* 0x03A52C tst.w (a1) */
            goto found;
        a1 += 0x80u;                               /* 0x03A530 lea.l $80(a1),a1 */
        d7 = (uint16_t)(d7 - 1u);                  /* 0x03A534 dbra d7,$3a52c */
        if (d7 == 0xFFFFu) {
            r->d[7] = rd32(m, r->a[7]);            /* 0x03A538 move.l (a7)+,d7 */
            r->a[7] += 4u;
            r->a[1] = 0u;                          /* 0x03A53A suba.l a1,a1 */
            r->a[7] += 4u;                         /* 0x03A53E rts */
            return 0;
        }
    }

found:
    wr16(m, a1, (uint16_t)r->d[3]);                /* 0x03A55E move.w d3,(a1) */
    wr32(m, a1 + 0x04u, rd32(m, 0x00039434u +   /* 0x03A560 move.l $eed2(...),$4(a1) */
        (uint32_t)(int16_t)(uint16_t)r->d[3] * 4u));
    wr32(m, a1 + 0x08u, r->d[0]);                  /* 0x03A568 movem.l d0-d2,$8(a1) */
    wr32(m, a1 + 0x0Cu, r->d[1]);
    wr32(m, a1 + 0x10u, r->d[2]);
    wr32(m, a1 + 0x40u, r->d[4]);                  /* 0x03A56E move.l d4,$40(a1) */
    wr32(m, a1 + 0x3Cu, 0u);                       /* 0x03A572 clr.l $3c(a1) */
    wr16(m, a1 + 0x34u, 0u);                       /* 0x03A576 clr.w $34(a1) */
    wr16(m, a1 + 0x3Au, 0u);                       /* 0x03A57A clr.w $3a(a1) */
    wr16(m, a1 + 0x24u, 0x07FFu);                  /* 0x03A57E move.w #$7ff,$24(a1) */
    wr16(m, a1 + 0x26u, 0x07FFu);                  /* 0x03A584 move.w #$7ff,$26(a1) */
    r->d[7] = rd32(m, r->a[7]);                    /* 0x03A58A move.l (a7)+,d7 */
    r->a[7] += 4u;
    r->a[1] = a1;
    r->a[7] += 4u;                                 /* 0x03A58E rts */
    return 0;
}

int Gl_08622A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t *a = r->a, *d = r->d;
    switch (r->pc) {
    case 0x086230u: goto L086230;
    case 0x08624Eu: goto L08624E;
    case 0x0862E6u: goto L0862E6;
    case 0x086308u: goto L086308;
    case 0x08636Eu: goto L08636E;
    default: break;
    }
    /* Direct injection at the displacement of MOVE.L A0,$94(A4) decodes
     * as ORI.L. The state table at 0x0861B2 starts at 0x086230. */
    wr32(m, a[4], rd32(m, a[4]) | 0x60000140u);            /* 0x08622A */

L086230:
    wr32(m, a[4] + 0x84u, 0x8624Eu);                       /* 0x086230 */
    wr16(m, a[4] + 0x80u, 0);                              /* 0x086238 */
    d[0] = set_word(d[0], rd16(m, a[5] - 0x5CF0u));        /* 0x08623C */
    d[0] = set_word(d[0], d[0] + 2u);                      /* 0x086240 */
    d[0] = set_word(d[0], (uint16_t)d[0] >> 2u);           /* 0x086242 */
    d[0] = set_word(d[0], d[0] + 5u);                      /* 0x086244 */
    d[0] = set_word(d[0], d[0] & 0xFEu);                   /* 0x086246 */
    wr16(m, a[4] + 0x82u, d[0]);                           /* 0x08624A */

L08624E:
    /* 0x08624E tst.b -$34ef(a5) */
    if ((uint8_t)rd8(m, a[5] - 0x34EFu) == 0) goto L0861C0; /* 0x086252 */
    wr16(m, a[4] + 0x80u, rd16(m, a[4] + 0x80u) - 1u);     /* 0x086256 */
    if ((int16_t)rd16(m, a[4] + 0x80u) >= 0) goto L08636E; /* 0x08625A */
    wr16(m, a[4] + 0x82u, rd16(m, a[4] + 0x82u) - 1u);     /* 0x08625E */
    if ((int16_t)rd16(m, a[4] + 0x82u) < 0) goto L0861C0;  /* 0x086262 */
    d[0] = set_word(d[0], rd16(m, a[5] - 0x5CF0u));        /* 0x086266 */
    d[0] = set_word(d[0], d[0] + 2u);                      /* 0x08626A */
    d[0] = set_word(d[0], (uint16_t)d[0] >> 2u);           /* 0x08626C */
    d[0] = set_word(d[0], 0u - d[0]);                      /* 0x08626E */
    d[0] = set_word(d[0], d[0] + 0xAu);                    /* 0x086270 */
    d[1] = (d[1] & ~255u) | (uint8_t)(rd8(m, a[5] - 0x7F08u)); /* 0x086274 */
    d[1] = set_word(d[1], d[1] & 3u);                      /* 0x086278 */
    d[0] = set_word(d[0], d[0] + d[1]);                    /* 0x08627C */
    wr16(m, a[4] + 0x80u, d[0]);                           /* 0x08627E */
    d[0] = rd32(m, a[4] + 8u + 0u);                        /* 0x086282 */
    d[1] = rd32(m, a[4] + 8u + 4u);
    d[5] = (d[5] & ~255u) | (uint8_t)(rd8(m, a[5] - 0x7F08u)); /* 0x086288 */
    d[5] = (d[5] & ~255u) | (uint8_t)((int8_t)d[5] >> 4u); /* 0x08628C */
    /* 0x08628E btst.b #$0, $83(a4) */
    if ((uint32_t)(rd8(m, a[4] + 0x83u) & 1u) != 0) goto L0862BE; /* 0x086294 */
    d[0] = d[0] - 0x4A00u;                                 /* 0x086296 */
    d[1] = d[1] - 0x2A00u;                                 /* 0x08629C */
    d[4] = 0x5002Au;                                       /* 0x0862A2 */
    d[4] = set_word(d[4], d[4] + rd16(m, a[5] - 0x5CF0u)); /* 0x0862A8 */
    d[5] = (d[5] & ~255u) | (uint8_t)(d[5] + 0xDAu);       /* 0x0862AC */
    a[0] = a[4] + 8u;                                      /* 0x0862B0 */
    push_long(m, r, 0x0862BAu);                            /* 0x0862B4 */
    if (Gl_03C886(m, r)) return -1;
    goto L08636E;                                          /* 0x0862BA */

L0862BE:
    d[0] = d[0] - 0x4200u;                                 /* 0x0862BE */
    d[1] = d[1] - 0x2400u;                                 /* 0x0862C4 */
    d[4] = 0x50020u;                                       /* 0x0862CA */
    d[4] = set_word(d[4], d[4] + rd16(m, a[5] - 0x5CF0u)); /* 0x0862D0 */
    d[5] = (d[5] & ~255u) | (uint8_t)(d[5] + 0xF2u);       /* 0x0862D4 */
    a[0] = a[4] + 8u;                                      /* 0x0862D8 */
    push_long(m, r, 0x0862E2u);                            /* 0x0862DC */
    if (Gl_03C886(m, r)) return -1;
    goto L08636E;                                          /* 0x0862E2 */

L0862E6:
    wr32(m, a[4] + 0x84u, 0x86308u);                       /* 0x0862E6 */
    d[0] = set_word(d[0], rd16(m, a[5] - 0x5CF0u));        /* 0x0862EE */
    d[0] = set_word(d[0], (uint16_t)d[0] >> 1u);           /* 0x0862F2 */
    d[0] = set_word(d[0], 0u - d[0]);                      /* 0x0862F4 */
    d[0] = set_word(d[0], d[0] + 0x40u);                   /* 0x0862F6 */
    wr16(m, a[4] + 0x80u, d[0]);                           /* 0x0862FA */
    a[3] = a[4] + 0x98u;                                   /* 0x0862FE */
    push_long(m, r, 0x086308u);                            /* 0x086302 */
    wr8(m, a[3], 0); /* 0x049E5C..0x049E66 */
    wr8(m, a[3]+1, d[0]);
    wr16(m, a[3]+2, 0);
    a[7] += 4;

L086308:
    /* 0x086308 tst.b -$34ef(a5) */
    if ((uint8_t)rd8(m, a[5] - 0x34EFu) == 0) goto L0861C0; /* 0x08630C */
    wr16(m, a[4] + 0x80u, rd16(m, a[4] + 0x80u) - 1u);     /* 0x086310 */
    if ((int16_t)rd16(m, a[4] + 0x80u) < 0) goto L086336;  /* 0x086314 */
    d[0] = rd32(m, a[4] + 8u + 0u);                        /* 0x086316 */
    d[1] = rd32(m, a[4] + 8u + 4u);
    d[0] = d[0] - 0x2200u;                                 /* 0x08631C */
    d[1] = d[1] - 0x3800u;                                 /* 0x086322 */
    a[3] = a[4] + 0x98u;                                   /* 0x086328 */
    push_long(m, r, 0x086332u);                            /* 0x08632C */
    if (Gl_049E7C(m, r)) return -1;
    goto L08636E;                                          /* 0x086332 */

L086336:
    d[0] = rd32(m, a[4] + 8u + 0u);                        /* 0x086336 */
    d[1] = rd32(m, a[4] + 8u + 4u);
    d[0] = d[0] - 0x2200u;                                 /* 0x08633C */
    d[1] = d[1] - 0x3800u;                                 /* 0x086342 */
    d[3] = 0xCu;                                           /* 0x086348 */
    d[4] = 0x1000010u;                                     /* 0x08634A */
    push_long(m, r, 0x086356u);                            /* 0x086350 */
    if (s03A51A(m, r)) return -1;
    if (!a[1]) goto L0861C0;                               /* 0x086356 */
    a[0] = a[4] + 8u;                                      /* 0x08635A */
    wr32(m, a[1] + 0x60u, a[0]);                           /* 0x08635E */
    a[0] = a[4] + 0x8Eu;                                   /* 0x086362 */
    wr32(m, a[1] + 0x3Cu, a[0]);                           /* 0x086366 */
    goto L0861C0;                                          /* 0x08636A */

L08636E:
    a[0] = a[4] + 0x88u;                                   /* 0x08636E */
    push_long(m, r, 0x086378u);                            /* 0x086372 */
    if (Gl_0307F8(m, r)) return -1;
    if (!(uint16_t)d[1]) goto L086394;                     /* 0x086378 */
    d[0] = set_word(d[0], d[1]);                           /* 0x08637A */
    d[0] = set_word(d[0], d[0] & 0x3FFFu);                 /* 0x08637C */
    wr16(m, a[4] + 0x8Eu, rd16(m, a[4] + 0x8Eu) - d[0]);   /* 0x086380 */
    if ((int16_t)rd16(m, a[4] + 0x8Eu) < 0) goto L086410;  /* 0x086384 */
    /* 0x086388 tst.w $8c(a4) */
    if ((int16_t)rd16(m, a[4] + 0x8Cu) >= 0) goto L086394; /* 0x08638C */
    wr16(m, a[4] + 0x8Cu, 1u);                             /* 0x08638E */

L086394:
    d[3] = set_word(d[3], rd16(m, a[4] + 0x46u));          /* 0x086394 */
    /* 0x086398 tst.w $8c(a4) */
    if ((int16_t)rd16(m, a[4] + 0x8Cu) < 0) goto L0863A6;  /* 0x08639C */
    wr16(m, a[4] + 0x8Cu, rd16(m, a[4] + 0x8Cu) - 1u);     /* 0x08639E */
    if ((int16_t)rd16(m, a[4] + 0x8Cu) < 0) goto L0863A6;  /* 0x0863A2 */
    d[3] = 2u;                                             /* 0x0863A4 */

L0863A6:
    d[0] = rd32(m, a[4] + 8u + 0u);                        /* 0x0863A6 */
    d[1] = rd32(m, a[4] + 8u + 4u);
    d[0] = d[0] - 0x2000u;                                 /* 0x0863AC */
    d[1] = d[1] - 0x1000u;                                 /* 0x0863B2 */
    d[5] = set_word(d[5], rd16(m, a[4] + 0x92u));          /* 0x0863B8 */
    a[0] = 0x0C40EEu;                                      /* 0x0863BC */
    push_long(m, r, 0x0863C8u);                            /* 0x0863C2 */
    if (Gl_02DE44(m, r)) return -1;
    d[2] = set_word(d[2], rd16(m, a[4] + 0x8Eu));          /* 0x0863C8 */
    if ((int16_t)d[2] < 0) goto L08640E;                   /* 0x0863CC */
    d[0] = set_word(d[0], rd16(m, a[4] + 0x92u));          /* 0x0863CE */
    a[0] = 0x0869BAu + 4*(int16_t)d[0];                    /* 0x0863D2 */
    d[0] = set_word(d[0], rd16(m, a[0]));                  /* 0x0863D8 */
    a[0] += 2;
    d[1] = set_word(d[1], rd16(m, a[0]));                  /* 0x0863DA */
    d[5] = set_word(d[5], d[0]);                           /* 0x0863DC */
    d[6] = set_word(d[6], d[1]);                           /* 0x0863DE */
    d[0] = set_word(d[0], d[0] + rd16(m, a[4] + 0x24u));   /* 0x0863E0 */
    d[1] = set_word(d[1], d[1] + rd16(m, a[4] + 0x26u));   /* 0x0863E4 */
    d[2] = (d[2] << 16) | (d[2] >> 16);                    /* 0x0863E8 */
    d[2] = set_word(d[2], 2u);                             /* 0x0863EA */
    d[3] = 2u;                                             /* 0x0863EE */
    d[4] = 0u;                                             /* 0x0863F0 */
    d[5] = (int16_t)d[5];                                  /* 0x0863F2 */
    d[6] = (int16_t)d[6];                                  /* 0x0863F4 */
    d[5] = d[5] << 8u;                                     /* 0x0863F6 */
    d[6] = d[6] << 8u;                                     /* 0x0863F8 */
    d[5] = d[5] + rd32(m, a[4] + 8u);                      /* 0x0863FA */
    d[6] = d[6] + rd32(m, a[4] + 0xCu);                    /* 0x0863FE */
    d[7] = 0u;                                             /* 0x086402 */
    a[0] = a[4] + 0x88u;                                   /* 0x086404 */
    if (Gl_030446(m, r)) return -1;                        /* 0x086408 */
    r->pc = rd32(m, a[7]-4) & 0xFFFFFFu;
    return 0;

L08640E:
    r->pc = rd32(m, a[7]) & 0xFFFFFFu;                     /* 0x08640E */
    a[7] += 4;
    return 0;

L0861C0:
    r->pc = 0x0861C0u;
    return 0;

L086410:
    r->pc = 0x086410u;
    return 0;
}
