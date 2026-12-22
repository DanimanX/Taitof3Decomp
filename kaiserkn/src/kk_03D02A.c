/* ROM 0x03D02A: test attacker boxes (A1 list) against defender boxes (A0 list); on overlap compute midpoint (D2.w, D3.w) and return D0.w = 0xFFFF, else return without match. */
#include "kk_auto.h"

int Kk_03D02A(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = r->a[0];                                                  /* 0x03D02A move.l a0,d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[1])); r->a[1] += 2u;       /* 0x03D02C move.w (a1)+,d1 */
L_03D02E:
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                        /* 0x03D02E swap d1 */
    for (int i = 0; i < 4; i++, r->a[1] += 2u) r->d[2 + i] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[1]); /* 0x03D030 movem.w (a1)+,d2-d5 */
    if ((rd8(m, r->a[3] + 0xCu) & 0x01u) != 0u) goto L_03D042;          /* 0x03D034 btst #0,$c(a3); 0x03D03A bne $3d042 */
    r->d[2] = set_word(r->d[2], (uint16_t)(0u - (uint16_t)r->d[2]));    /* 0x03D03C neg.w d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - 0x0001u)); /* 0x03D03E subq.w #1,d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[3])); /* 0x03D040 add.w d3,d2 */
L_03D042:
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + rd16(m, r->a[3] + 0x4u))); /* 0x03D042 add.w $4(a3),d2 */
    r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] + rd16(m, r->a[3] + 0x8u))); /* 0x03D046 add.w $8(a3),d4 */
    r->a[0] = r->d[0];                                                  /* 0x03D04A movea.l d0,a0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0])); r->a[0] += 2u;       /* 0x03D04C move.w (a0)+,d1 */
L_03D04E:
    r->d[6] = set_word(r->d[6], (uint16_t)r->d[2]);                     /* 0x03D04E move.w d2,d6 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] - rd16(m, r->a[0]))); r->a[0] += 2u; /* 0x03D050 sub.w (a0)+,d6 */
    r->d[7] = set_word(r->d[7], (uint16_t)r->d[3]);                     /* 0x03D052 move.w d3,d7 */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] + rd16(m, r->a[0]))); r->a[0] += 2u; /* 0x03D054 add.w (a0)+,d7 */
    if ((uint16_t)r->d[6] >= (uint16_t)r->d[7]) goto L_03D072;          /* 0x03D056 cmp.w d7,d6; 0x03D058 bcc $3d072 */
    r->d[6] = set_word(r->d[6], (uint16_t)r->d[4]);                     /* 0x03D05A move.w d4,d6 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] - rd16(m, r->a[0]))); r->a[0] += 2u; /* 0x03D05C sub.w (a0)+,d6 */
    r->d[7] = set_word(r->d[7], (uint16_t)r->d[5]);                     /* 0x03D05E move.w d5,d7 */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] + rd16(m, r->a[0]))); r->a[0] += 2u; /* 0x03D060 add.w (a0)+,d7 */
    if ((uint16_t)r->d[6] < (uint16_t)r->d[7]) goto L_03D082;           /* 0x03D062 cmp.w d7,d6; 0x03D064 bcs $3d082 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));              /* 0x03D066 dbra d1,$3d04e */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_03D04E;                    /* dbra taken */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                        /* 0x03D06A swap d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));              /* 0x03D06C dbra d1,$3d02e */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_03D02E;                    /* dbra taken */
    r->a[7] += 4u; return 0;                                            /* 0x03D070 rts */
L_03D072:
    r->a[0] = r->a[0] + 0x4u;                                           /* 0x03D072 lea $4(a0),a0 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));              /* 0x03D076 dbra d1,$3d04e */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_03D04E;                    /* dbra taken */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                        /* 0x03D07A swap d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));              /* 0x03D07C dbra d1,$3d02e */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_03D02E;                    /* dbra taken */
    r->a[7] += 4u; return 0;                                            /* 0x03D080 rts */
L_03D082:
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[0] - 8u); r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[0] - 6u); r->d[6] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[0] - 4u); r->d[7] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[0] - 2u); /* 0x03D082 movem.w -$8(a0),d0/d1/d6/d7 */
    r->d[3] = set_word(r->d[3], (uint16_t)(0u - (uint16_t)r->d[3]));    /* 0x03D088 neg.w d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[2])); /* 0x03D08A add.w d2,d3 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[0])); /* 0x03D08C add.w d0,d1 */
    r->d[5] = set_word(r->d[5], (uint16_t)(0u - (uint16_t)r->d[5]));    /* 0x03D08E neg.w d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] + (uint16_t)r->d[4])); /* 0x03D090 add.w d4,d5 */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] + (uint16_t)r->d[6])); /* 0x03D092 add.w d6,d7 */
    if ((int16_t)r->d[3] >= (int16_t)r->d[0]) goto L_03D09A;            /* 0x03D094 cmp.w d0,d3; 0x03D096 bge $3d09a */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[0]);                     /* 0x03D098 move.w d0,d3 */
L_03D09A:
    if ((int16_t)r->d[2] <= (int16_t)r->d[1]) goto L_03D0A0;            /* 0x03D09A cmp.w d1,d2; 0x03D09C ble $3d0a0 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[1]);                     /* 0x03D09E move.w d1,d2 */
L_03D0A0:
    if ((int16_t)r->d[5] >= (int16_t)r->d[6]) goto L_03D0A6;            /* 0x03D0A0 cmp.w d6,d5; 0x03D0A2 bge $3d0a6 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[6]);                     /* 0x03D0A4 move.w d6,d5 */
L_03D0A6:
    if ((int16_t)r->d[4] <= (int16_t)r->d[7]) goto L_03D0AC;            /* 0x03D0A6 cmp.w d7,d4; 0x03D0A8 ble $3d0ac */
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[7]);                     /* 0x03D0AA move.w d7,d4 */
L_03D0AC:
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[3])); /* 0x03D0AC add.w d3,d2 */
    r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] + (uint16_t)r->d[5])); /* 0x03D0AE add.w d5,d4 */
    r->d[2] = set_word(r->d[2], (uint16_t)((int16_t)r->d[2] >> 1));     /* 0x03D0B0 asr.w #1,d2 */
    r->d[4] = set_word(r->d[4], (uint16_t)((int16_t)r->d[4] >> 1));     /* 0x03D0B2 asr.w #1,d4 */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[4]);                     /* 0x03D0B4 move.w d4,d3 */
    r->d[0] = set_word(r->d[0], 0u);                                    /* 0x03D0B6 clr.w d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0001u)); /* 0x03D0B8 subq.w #1,d0 */
    r->a[7] += 4u; return 0;                                            /* 0x03D0BA rts */
}
