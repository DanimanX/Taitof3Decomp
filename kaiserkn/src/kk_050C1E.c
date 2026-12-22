/* ROM 0x050C1E: fighter pushbox overlap task; checks AABB overlap between P1 (A5+0x31CC) and P2 (A5+0x33CC) via Kk_050D48 every frame, yields with jsr $A86, and resolves pushback on overlap. */
#include "kk_auto.h"

int Kk_050C1E(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x00050C1Eu:
        goto L_050C1E;
    case 0x00050C40u:
        goto L_050C40;
    default:
        return -1;
    }

L_050C1E:
    r->a[7] -= 0x10u;                                              /* 0x050C1E lea.l -$10(a7), a7 */
    r->a[6] = r->a[7];                                             /* 0x050C22 movea.l a7, a6 */
    r->a[2] = r->a[5] + 0x31CCu;                                   /* 0x050C24 lea.l $31cc(a5), a2 */
    r->a[3] = r->a[5] + 0x33CCu;                                   /* 0x050C28 lea.l $33cc(a5), a3 */
    wr32(m, r->a[6] + 0x8u, rd32(m, r->a[2] + 0x4u));              /* 0x050C2C move.l $4(a2), $8(a6) */
    wr32(m, r->a[6] + 0xCu, rd32(m, r->a[3] + 0x4u));              /* 0x050C32 move.l $4(a3), $c(a6) */

L_050C38:
    push_word(m, r, 0x0001u);                                      /* 0x050C38 move.w #$1, -(a7) */
    push_long(m, r, 0x00050C40u);                                  /* 0x050C3C jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;

L_050C40:
    r->a[7] += 2u;                                                 /* 0x050C40 addq.l #$2, a7 */
    wr8(m, r->a[5] + 0x6175u, 0x00u);                              /* 0x050C42 sf.b $6175(a5) */
    {
        uint32_t d2 = rd32(m, r->a[2] + 0x4u);                     /* 0x050C46 move.l $4(a2), d2 */
        uint32_t d3 = rd32(m, r->a[2] + 0x8u);                     /* 0x050C4A move.l $8(a2), d3 */
        uint32_t d4 = rd32(m, r->a[3] + 0x4u);                     /* 0x050C4E move.l $4(a3), d4 */
        uint32_t d5 = rd32(m, r->a[3] + 0x8u);                     /* 0x050C52 move.l $8(a3), d5 */
        r->d[2] = (d2 >> 16) | (d2 << 16);                         /* 0x050C56 swap d2 */
        r->d[3] = (d3 >> 16) | (d3 << 16);                         /* 0x050C58 swap d3 */
        r->d[4] = (d4 >> 16) | (d4 << 16);                         /* 0x050C5A swap d4 */
        r->d[5] = (d5 >> 16) | (d5 << 16);                         /* 0x050C5C swap d5 */
    }
    push_long(m, r, 0x00050C62u);                                  /* 0x050C5E jsr $50d48(pc) */
    if (Kk_050D48(m, r) < 0) {
        return -1;
    }
    if ((r->sr & 0x0001u) == 0u) {                                 /* 0x050C62 bcc.b $50c38 */
        goto L_050C38;
    }

    /* 0x050C64: the boxes overlap */
    {
        uint32_t a2 = r->a[2];
        uint32_t a3 = r->a[3];
        uint32_t d0, d1, d2, d4, d6, d7;

        d2 = (r->d[2] >> 16) | (r->d[2] << 16);                    /* 0x050C64 swap d2 */
        d4 = (r->d[4] >> 16) | (r->d[4] << 16);                    /* 0x050C66 swap d4 */
        r->d[2] = d2;
        r->d[4] = d4;
        wr8(m, r->a[5] + 0x6175u, 0xFFu);                          /* 0x050C68 st.b $6175(a5) */
        if ((rd8(m, r->a[5] + 0x13A9u) & 0x01u) != 0u) {           /* 0x050C6C..0x050C72 btst.b #0, $13a9(a5) ; bne.b $50c38 */
            goto L_050C38;
        }

        d6 = rd32(m, a2 + 0x34u) - rd32(m, a2 + 0x38u);            /* 0x050C74..0x050C78 */
        d7 = rd32(m, a3 + 0x34u) - rd32(m, a3 + 0x38u);            /* 0x050C7C..0x050C80 */
        d0 = ((uint32_t)rd16(m, a2 + 0x0u) << 16) | rd16(m, a3 + 0x0u); /* 0x050C84..0x050C8A */

        d1 = d2 - d4;                                              /* 0x050C8E..0x050C90 */
        if (d1 == 0u) {                                            /* 0x050C92 bne.b $50c9e */
            d1 = (rd8(m, a2 + 0xDu) & 0x01u) ? 0xFFFFFFFFu : 0u;   /* 0x050C94..0x050C9C */
        }
        d1 ^= d6;                                                  /* 0x050C9E eor.l d6, d1 */
        if ((d1 & 0x80000000u) == 0u) {                            /* 0x050CA0 bpl.b $50cb8 */
            d6 = 0u;                                               /* 0x050CB8 clr.l d6 */
        } else if ((d0 & (1u << 17)) != 0u) {                      /* 0x050CA2..0x050CA6 btst #17, d0 ; beq.b $50cae */
            if ((int32_t)d6 > 0) {                                 /* 0x050CA8..0x050CAC tst.l d6 ; ble.b $50cae ; bra.b $50cb8 */
                d6 = 0u;
            }
        } else if ((d0 & (1u << 16)) != 0u) {                      /* 0x050CAE..0x050CB2 btst #16, d0 ; beq.b $50cba */
            if ((int32_t)d6 < 0) {                                 /* 0x050CB4..0x050CB6 tst.l d6 ; bge.b $50cba */
                d6 = 0u;
            }
        }

        d1 = d4 - d2;                                              /* 0x050CBA..0x050CBC */
        if (d1 == 0u) {                                            /* 0x050CBE bne.b $50cca */
            d1 = (rd8(m, a3 + 0xDu) & 0x01u) ? 0xFFFFFFFFu : 0u;   /* 0x050CC0..0x050CC8 */
        }
        d1 ^= d7;                                                  /* 0x050CCA eor.l d7, d1 */
        if ((d1 & 0x80000000u) == 0u) {                            /* 0x050CCC bpl.b $50ce4 */
            d7 = 0u;                                               /* 0x050CE4 clr.l d7 */
        } else if ((d0 & (1u << 1)) != 0u) {                       /* 0x050CCE..0x050CD2 btst #1, d0 ; beq.b $50cda */
            if ((int32_t)d7 > 0) {                                 /* 0x050CD4..0x050CD8 tst.l d7 ; ble.b $50cda ; bra.b $50ce4 */
                d7 = 0u;
            }
        } else if ((d0 & (1u << 0)) != 0u) {                       /* 0x050CDA..0x050CDE btst #0, d0 ; beq.b $50ce6 */
            if ((int32_t)d7 < 0) {                                 /* 0x050CE0..0x050CE2 tst.l d7 ; bge.b $50ce6 */
                d7 = 0u;
            }
        }

        d0 = set_word(d0, (uint16_t)(d0 & 0x0003u));               /* 0x050CE6 andi.w #$3, d0 */
        if ((uint16_t)d0 != 0u) {                                  /* 0x050CEA beq.b $50cf4 */
            d2 -= d6;                                              /* 0x050CEC sub.l d6, d2 */
            wr32(m, a2 + 0x4u, d2);                                /* 0x050CEE move.l d2, $4(a2) ; 0x050CF2 bra.b $50d14 */
        } else {
            d0 = (d0 >> 16) | (d0 << 16);                          /* 0x050CF4 swap d0 */
            d0 = set_word(d0, (uint16_t)(d0 & 0x0003u));           /* 0x050CF6 andi.w #$3, d0 */
            if ((uint16_t)d0 != 0u) {                              /* 0x050CFA beq.b $50d04 */
                d4 -= d7;                                          /* 0x050CFC sub.l d7, d4 */
                wr32(m, a3 + 0x4u, d4);                            /* 0x050CFE move.l d4, $4(a3) ; 0x050D02 bra.b $50d14 */
            } else {
                d7 -= d6;                                          /* 0x050D04 sub.l d6, d7 */
                d7 = (uint32_t)((int32_t)d7 >> 1);                 /* 0x050D06 asr.l #$1, d7 */
                d2 += d7;                                          /* 0x050D08 add.l d7, d2 */
                d4 -= d7;                                          /* 0x050D0A sub.l d7, d4 */
                wr32(m, a2 + 0x4u, d2);                            /* 0x050D0C move.l d2, $4(a2) */
                wr32(m, a3 + 0x4u, d4);                            /* 0x050D10 move.l d4, $4(a3) */
            }
        }

        r->d[0] = d0;
        r->d[1] = d1;
        r->d[2] = (d2 >> 16) | (d2 << 16);                         /* 0x050D14 swap d2 */
        r->d[4] = (d4 >> 16) | (d4 << 16);                         /* 0x050D16 swap d4 */
        r->d[6] = d6;
        r->d[7] = d7;
        push_long(m, r, 0x00050D1Cu);                              /* 0x050D18 jsr $50d48(pc) */
        if (Kk_050D48(m, r) < 0) {
            return -1;
        }
        if ((r->sr & 0x0001u) == 0u) {                             /* 0x050D1C bcc.w $50c38 */
            goto L_050C38;
        }

        d0 = 0x00000004u;                                          /* 0x050D20 moveq #$4, d0 */
        d1 = 0xFFFFFFFCu;                                          /* 0x050D22 moveq #$fc, d1 */
        d2 = r->d[2];
        d4 = r->d[4];
        {
            int16_t d2s = (int16_t)d2;                             /* 0x050D24 cmp.w d4, d2 */
            int16_t d4s = (int16_t)d4;
            if (d2s < d4s || (d2s == d4s && (rd8(m, a2 + 0xCu) & 0x01u) == 0u)) { /* 0x050D26..0x050D30 */
                uint32_t tmp = d0;                                 /* 0x050D32 exg.l d1, d0 */
                d0 = d1;
                d1 = tmp;
            }
        }
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 + (uint16_t)d0)); /* 0x050D34 add.w d0, d2 */
        d4 = set_word(d4, (uint16_t)((uint16_t)d4 + (uint16_t)d1)); /* 0x050D36 add.w d1, d4 */
        d2 = (d2 >> 16) | (d2 << 16);                              /* 0x050D38 swap d2 */
        d4 = (d4 >> 16) | (d4 << 16);                              /* 0x050D3A swap d4 */
        wr32(m, a2 + 0x4u, d2);                                    /* 0x050D3C move.l d2, $4(a2) */
        wr32(m, a3 + 0x4u, d4);                                    /* 0x050D40 move.l d4, $4(a3) */
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[2] = d2;
        r->d[4] = d4;
        goto L_050C38;                                             /* 0x050D44 bra.w $50c38 */
    }
}
