/* ROM 0x03D02A: test attacker boxes (A1 list) against defender boxes (A0 list); on overlap compute midpoint (D2.w, D3.w) and return D0.w = 0xFFFF, else return without match. */
#include "kk_auto.h"

int Kk_03D02A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->a[0];                                         /* 0x03D02A move.l a0,d0 */
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint32_t a3 = r->a[3];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t d3 = r->d[3];
    uint32_t d4 = r->d[4];
    uint32_t d5 = r->d[5];
    uint32_t d6 = r->d[6];
    uint32_t d7 = r->d[7];
    uint16_t d1w;

    d1w = rd16(m, a1);                                             /* 0x03D02C move.w (a1)+,d1 */
    a1 += 2u;
    d1 = set_word(d1, d1w);

    for (;;) {
        uint16_t d2w, d3w, d4w, d5w, d6w, d7w;

        d1 = (d1 << 16) | (d1 >> 16);                              /* 0x03D02E swap d1 */
        d2 = (uint32_t)(int32_t)(int16_t)rd16(m, a1 + 0u);         /* 0x03D030 movem.w (a1)+,d2-d5 */
        d3 = (uint32_t)(int32_t)(int16_t)rd16(m, a1 + 2u);
        d4 = (uint32_t)(int32_t)(int16_t)rd16(m, a1 + 4u);
        d5 = (uint32_t)(int32_t)(int16_t)rd16(m, a1 + 6u);
        a1 += 8u;

        d2w = (uint16_t)d2;
        d3w = (uint16_t)d3;
        d4w = (uint16_t)d4;
        d5w = (uint16_t)d5;

        if ((rd8(m, a3 + 0x0Cu) & 0x01u) == 0u) {                  /* 0x03D034..0x03D03A btst.b #0,$c(a3) ; bne $3d042 */
            /* 0x03D03C..0x03D040 (no capture reaches it yet, not counted) */
            d2w = (uint16_t)(0u - d2w);
            d2w = (uint16_t)(d2w - 1u);
            d2w = (uint16_t)(d2w + d3w);
        }
        d2w = (uint16_t)(d2w + rd16(m, a3 + 4u));                  /* 0x03D042 add.w $4(a3),d2 */
        d4w = (uint16_t)(d4w + rd16(m, a3 + 8u));                  /* 0x03D046 add.w $8(a3),d4 */
        d2 = set_word(d2, d2w);
        d4 = set_word(d4, d4w);

        a0 = d0;                                                   /* 0x03D04A movea.l d0,a0 */
        d1w = rd16(m, a0);                                         /* 0x03D04C move.w (a0)+,d1 */
        a0 += 2u;
        d1 = set_word(d1, d1w);

        for (;;) {
            d6w = (uint16_t)(d2w - rd16(m, a0));                   /* 0x03D04E..0x03D050 move.w d2,d6 ; sub.w (a0)+,d6 */
            a0 += 2u;
            d7w = (uint16_t)(d3w + rd16(m, a0));                   /* 0x03D052..0x03D054 move.w d3,d7 ; add.w (a0)+,d7 */
            a0 += 2u;
            d6 = set_word(d6, d6w);
            d7 = set_word(d7, d7w);

            if (d6w >= d7w) {                                      /* 0x03D056..0x03D058 cmp.w d7,d6 ; bcc.b $3d072 */
                a0 += 4u;                                          /* 0x03D072 lea.l $4(a0),a0 */
            } else {
                d6w = (uint16_t)(d4w - rd16(m, a0));               /* 0x03D05A..0x03D05C move.w d4,d6 ; sub.w (a0)+,d6 */
                a0 += 2u;
                d7w = (uint16_t)(d5w + rd16(m, a0));               /* 0x03D05E..0x03D060 move.w d5,d7 ; add.w (a0)+,d7 */
                a0 += 2u;
                d6 = set_word(d6, d6w);
                d7 = set_word(d7, d7w);

                if (d6w < d7w) {                                   /* 0x03D062..0x03D064 cmp.w d7,d6 ; bcs.b $3d082 */
                    uint16_t d0w;
                    d0 = (uint32_t)(int32_t)(int16_t)rd16(m, a0 - 8u); /* 0x03D082 movem.w -$8(a0),d0-d1/d6-d7 */
                    d1 = (uint32_t)(int32_t)(int16_t)rd16(m, a0 - 6u);
                    d6 = (uint32_t)(int32_t)(int16_t)rd16(m, a0 - 4u);
                    d7 = (uint32_t)(int32_t)(int16_t)rd16(m, a0 - 2u);
                    d0w = (uint16_t)d0;
                    d1w = (uint16_t)d1;
                    d6w = (uint16_t)d6;
                    d7w = (uint16_t)d7;

                    d3w = (uint16_t)(d2w - d3w);                   /* 0x03D088..0x03D08A neg.w d3 ; add.w d2,d3 */
                    d1w = (uint16_t)(d1w + d0w);                   /* 0x03D08C add.w d0,d1 */
                    d5w = (uint16_t)(d4w - d5w);                   /* 0x03D08E..0x03D090 neg.w d5 ; add.w d4,d5 */
                    d7w = (uint16_t)(d7w + d6w);                   /* 0x03D092 add.w d6,d7 */
                    if ((int16_t)d3w < (int16_t)d0w) {             /* 0x03D094..0x03D096 cmp.w d0,d3 ; bge $3d09a */
                        /* 0x03D098 (no capture reaches it yet, not counted) */
                        d3w = d0w;
                    }
                    if ((int16_t)d2w > (int16_t)d1w) {             /* 0x03D09A..0x03D09C cmp.w d1,d2 ; ble $3d0a0 */
                        d2w = d1w;                                 /* 0x03D09E move.w d1,d2 */
                    }
                    if ((int16_t)d5w < (int16_t)d6w) {             /* 0x03D0A0..0x03D0A2 cmp.w d6,d5 ; bge $3d0a6 */
                        d5w = d6w;                                 /* 0x03D0A4 move.w d6,d5 */
                    }
                    if ((int16_t)d4w > (int16_t)d7w) {             /* 0x03D0A6..0x03D0A8 cmp.w d7,d4 ; ble $3d0ac */
                        /* 0x03D0AA (no capture reaches it yet, not counted) */
                        d4w = d7w;
                    }
                    d2w = (uint16_t)((int16_t)(uint16_t)(d2w + d3w) >> 1); /* 0x03D0AC..0x03D0B0 add.w d3,d2 ; asr.w #1,d2 */
                    d4w = (uint16_t)((int16_t)(uint16_t)(d4w + d5w) >> 1); /* 0x03D0AE..0x03D0B2 add.w d5,d4 ; asr.w #1,d4 */
                    d3w = d4w;                                     /* 0x03D0B4 move.w d4,d3 */
                    d0w = 0xFFFFu;                                 /* 0x03D0B6..0x03D0B8 clr.w d0 ; subq.w #1,d0 */

                    r->d[0] = set_word(d0, d0w);
                    r->d[1] = set_word(d1, d1w);
                    r->d[2] = set_word(d2, d2w);
                    r->d[3] = set_word(d3, d3w);
                    r->d[4] = set_word(d4, d4w);
                    r->d[5] = set_word(d5, d5w);
                    r->d[6] = d6;
                    r->d[7] = set_word(d7, d7w);
                    r->a[0] = a0;
                    r->a[1] = a1;
                    r->a[7] += 4u;                                 /* 0x03D0BA rts */
                    return 0;
                }
            }

            d1w = (uint16_t)(d1w - 1u);                            /* 0x03D066 / 0x03D076 dbra d1,$3d04e */
            d1 = set_word(d1, d1w);
            if (d1w == 0xFFFFu) {
                break;
            }
        }

        d1 = (d1 << 16) | (d1 >> 16);                              /* 0x03D06A / 0x03D07A swap d1 */
        d1w = (uint16_t)(d1 - 1u);                                 /* 0x03D06C / 0x03D07C dbra d1,$3d02e */
        d1 = set_word(d1, d1w);
        if (d1w == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->d[6] = d6;
    r->d[7] = d7;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                                 /* 0x03D070 / 0x03D080 rts */
    return 0;
}
