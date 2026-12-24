/* ROM 0x03CA00: compute facing via Kk_03CD7A, adjust D5/D6 for throw-tech/guard, set fighter velocity/guard state, and respawn task via 0x000C34. */
#include "kk_auto.h"

/* ROM 0x000C34: spawn task slot (via Kk_000B56) with D1 = 0xFFFFFFFF flag. */
static int sKk_000C34(const f3mem_t *m, f3regs_t *r)
{
    r->pc = 0x000C34u;
    if (Kk_000C34(m, r) < 0) return -1;
    return r->pc == 0x000A86u ? -1 : 0;   /* a yield here has no resume point in this file */
}

int Kk_03CA00(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0003CA04u); if (Kk_03CD7A(m, r) < 0) return -1;   /* 0x03CA00 jsr $3cd7a(pc) */
    wr8(m, r->a[2] + 0xCu, (uint8_t)r->d[0]);                           /* 0x03CA04 move.b d0,$c(a2) */
    wr8(m, r->a[2] + 0x84u, (uint8_t)r->d[0]);                          /* 0x03CA08 move.b d0,$84(a2) */
    if ((r->d[7] & 0x00000080u) != 0u) goto L_03CA28;                   /* 0x03CA0C btst #7,d7; 0x03CA10 bne $3ca28 */
    if ((int8_t)rd8(m, r->a[3]) >= 0) goto L_03CA28;                    /* 0x03CA12 tst.b $0(a3); 0x03CA16 bpl $3ca28 */
    r->d[6] = 0x0000001Fu;                                              /* 0x03CA18 moveq #$1f,d6 */
    r->d[5] = 0u;                                                       /* 0x03CA1A moveq #$0,d5 */
    if ((rd8(m, r->a[2]) & 0x40u) == 0u) goto L_03CA50;                 /* 0x03CA1C btst #6,$0(a2); 0x03CA22 beq $3ca50 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + 0x0001u)); /* 0x03CA24 addq.w #1,d6 */
    goto L_03CA50;                                                      /* 0x03CA26 bra $3ca50 */
L_03CA28:
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + (uint16_t)r->d[5])); /* 0x03CA28 add.w d5,d6 */
    goto L_03CA50;                                                      /* 0x03CA2A bra $3ca50 */
    push_long(m, r, 0x0003CA30u); if (Kk_03CD7A(m, r) < 0) return -1;   /* 0x03CA2C jsr $3cd7a(pc) */
    wr8(m, r->a[2] + 0xCu, (uint8_t)r->d[0]);                           /* 0x03CA30 move.b d0,$c(a2) */
    wr8(m, r->a[2] + 0x84u, (uint8_t)r->d[0]);                          /* 0x03CA34 move.b d0,$84(a2) */
    goto L_03CA50;                                                      /* 0x03CA38 bra $3ca50 */
    push_long(m, r, 0x0003CA3Eu); if (Kk_03CD7A(m, r) < 0) return -1;   /* 0x03CA3A jsr $3cd7a(pc) */
    wr8(m, r->a[2] + 0x84u, (uint8_t)r->d[0]);                          /* 0x03CA3E move.b d0,$84(a2) */
    goto L_03CA50;                                                      /* 0x03CA42 bra $3ca50 */
    push_long(m, r, 0x0003CA48u); if (Kk_03CD7A(m, r) < 0) return -1;   /* 0x03CA44 jsr $3cd7a(pc) */
    wr8(m, r->a[2] + 0xCu, (uint8_t)r->d[0]);                           /* 0x03CA48 move.b d0,$c(a2) */
    wr8(m, r->a[2] + 0x84u, (uint8_t)r->d[0]);                          /* 0x03CA4C move.b d0,$84(a2) */
L_03CA50:
    if ((int8_t)(uint8_t)r->d[5] < 0) goto L_03CA70;                    /* 0x03CA50 tst.b d5; 0x03CA52 bmi $3ca70 */
    r->d[2] = rd32(m, 0x0003C8BAu + (uint32_t)(int32_t)(int16_t)r->d[5] * 8u); /* 0x03CA54 move.l ($3c8ba,d5.w*8),d2 */
    r->d[3] = rd32(m, 0x0003C8BEu + (uint32_t)(int32_t)(int16_t)r->d[5] * 8u); /* 0x03CA5A move.l ($3c8be,d5.w*8),d3 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] - 0x03u); /* 0x03CA60 subq.b #3,d0 */
    if ((uint8_t)r->d[0] == 0u) goto L_03CA68;                          /* 0x03CA62 beq $3ca68 */
    r->d[2] = 0u - r->d[2];                                             /* 0x03CA64 neg.l d2 */
    r->d[3] = 0u - r->d[3];                                             /* 0x03CA66 neg.l d3 */
L_03CA68:
    wr32(m, r->a[2] + 0x7Cu, r->d[2]);                                  /* 0x03CA68 move.l d2,$7c(a2) */
    wr32(m, r->a[2] + 0x80u, r->d[3]);                                  /* 0x03CA6C move.l d3,$80(a2) */
L_03CA70:
    if ((uint16_t)r->d[6] > 0x0011u) goto L_03CA84;                     /* 0x03CA70 cmpi.w #$11,d6; 0x03CA74 bhi $3ca84 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, r->a[2]);                /* 0x03CA76 move.b $0(a2),d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[1] & rd8(m, r->a[3])); /* 0x03CA7A and.b $0(a3),d1 */
    if ((int8_t)(uint8_t)r->d[1] >= 0) goto L_03CA84;                   /* 0x03CA7E bpl $3ca84 */
    r->d[5] = 1u;                                                       /* 0x03CA80 moveq #$1,d5 */
    r->d[5] = (r->d[5] >> 16) | (r->d[5] << 16);                        /* 0x03CA82 swap d5 */
L_03CA84:
    r->d[5] = (r->d[5] >> 16) | (r->d[5] << 16);                        /* 0x03CA84 swap d5 */
    if ((int8_t)(uint8_t)r->d[5] < 0) goto L_03CA9A;                    /* 0x03CA86 tst.b d5; 0x03CA88 bmi $3ca9a */
    r->d[1] = rd32(m, 0x0003C8DAu + (uint32_t)(int32_t)(int16_t)r->d[5] * 4u); /* 0x03CA8A move.l ($3c8da,d5.w*4),d1 */
    wr16(m, r->a[2] + 0x64u, (uint16_t)r->d[1]);                        /* 0x03CA90 move.w d1,$64(a2) */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                        /* 0x03CA94 swap d1 */
    wr16(m, r->a[3] + 0x64u, (uint16_t)r->d[1]);                        /* 0x03CA96 move.w d1,$64(a3) */
L_03CA9A:
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + 0x0001u)); /* 0x03CA9A addq.w #1,d6 */
    wr16(m, r->a[2] + 0x1Au, (uint16_t)r->d[6]);                        /* 0x03CA9C move.w d6,$1a(a2) */
    push_long(m, r, r->a[2]);                                           /* 0x03CAA0 move.l a2,-(a7) */
    push_word(m, r, rd16(m, r->a[2] + 0x14u));                          /* 0x03CAA2 move.w $14(a2),-(a7) */
    push_long(m, r, 0x0003CAAAu); if (sKk_000C34(m, r) < 0) return -1;  /* 0x03CAA6 jsr $c34.w */
    r->a[7] += 6u;                                                      /* 0x03CAAA addq.l #6,a7 */
    r->a[7] += 4u; return 0;                                            /* 0x03CAAC rts */
}
