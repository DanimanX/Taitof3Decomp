/* ROM 0x03CA00: compute facing via Kk_03CD7A, adjust D5/D6 for throw-tech/guard, set fighter velocity/guard state, and respawn task via 0x000C34. */
#include "kk_auto.h"

/* ROM 0x000C34: spawn task slot (via Kk_000B56) with D1 = 0xFFFFFFFF flag. */
static int sKk_000C34(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6 = r->a[6];
    uint32_t d1 = r->d[1];
    uint16_t d0_w;
    uint32_t a0 = r->a[0];
    uint32_t tbl;
    int16_t cnt;

    push_word(m, r, rd16(m, sp + 4u));                             /* 0x000C34 move.w $4(a7),-(a7) */
    push_long(m, r, 0x00000C3Cu);                                  /* 0x000C38 jsr $b56(pc) */
    if (Kk_000B56(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x000C3C addq.l #$2,a7 */
    d0_w = (uint16_t)r->d[0];

    push_long(m, r, a6);                                           /* 0x000C3E move.l a6,-(a7) */
    a6 = 0x00408162u;                                              /* 0x000C40 lea.l $408162.l,a6 */
    push_long(m, r, d1);                                           /* 0x000C46 move.l d1,-(a7) */
    d1 = 0xFFFFFFFFu;                                              /* 0x000C48 moveq #$ff,d1 */

    while (rd16(m, a6) != 0u) {                                    /* 0x000C62..0x000C70 */
        a6 += 0x200u;
        if (a6 >= 0x0040E162u) {
            r->d[1] = rd32(m, r->a[7]);
            r->a[6] = rd32(m, r->a[7] + 4u);
            r->a[7] = sp + 4u;
            return 0;
        }
    }

    push_word(m, r, d0_w);                                         /* 0x000C78 move.w d0,-(a7) */
    d0_w = rd16(m, r->a[7] + 0x0Eu);                               /* 0x000C7A move.w $e(a7),d0 */
    push_long(m, r, a0);                                           /* 0x000C7E move.l a0,-(a7) */

    wr16(m, a6, 0xFF01u);                                          /* 0x000C80 move.w #$ff01,(a6)+ */
    a6 += 2u;
    a0 = a6 + 0x1BAu;                                              /* 0x000C84 lea.l $1ba(a6),a0 */
    wr32(m, a6, a0);                                               /* 0x000C88 move.l a0,(a6)+ */
    a6 += 4u;
    wr16(m, a6, d0_w);                                             /* 0x000C8A move.w d0,(a6)+ */
    a6 += 2u;
    wr32(m, a6, 0u);                                               /* 0x000C8C clr.l (a6) */
    wr16(m, a6 + 6u, (uint16_t)d1);                                /* 0x000C8E move.w d1,$6(a6) */

    tbl = (uint32_t)(0x00000FF6 + (int32_t)(int16_t)d0_w * 4);     /* 0x000C92 lea.l $362(pc,d0.w*4),a6 */
    cnt = 0x000E;                                                  /* 0x000C98 move.w #$e,d0 */
    do {
        wr32(m, a0, 0u);                                           /* 0x000C9C clr.l (a0)+ */
        a0 += 4u;
    } while (--cnt != -1);                                         /* 0x000C9E dbra d0,$c9c */

    wr32(m, a0 - 8u, 0x00410000u);                                 /* 0x000CA2 move.l #$410000,-$8(a0) */
    wr32(m, a0, rd32(m, tbl));                                     /* 0x000CAA move.l (a6),(a0)+ */
    a0 += 4u;
    wr32(m, a0, rd32(m, r->a[7] + 0x14u));                         /* 0x000CAC move.l $14(a7),(a0) */

    r->a[0] = rd32(m, r->a[7]);                                    /* 0x000CB0 movea.l (a7)+,a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7] + 4u));            /* 0x000CB2 move.w (a7)+,d0 */
    r->d[1] = rd32(m, r->a[7] + 6u);                               /* 0x000CB4 move.l (a7)+,d1 */
    r->a[6] = rd32(m, r->a[7] + 10u);                              /* 0x000CB6 movea.l (a7)+,a6 */
    r->a[7] = sp + 4u;                                             /* 0x000CB8 rts */
    return 0;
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
