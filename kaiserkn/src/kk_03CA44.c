/* ROM 0x03CA44: compute facing via Kk_03CD7A, set fighter velocity/guard state, and respawn task via 0x000C34. */
#include "kk_auto.h"

/* ROM 0x000C3E: allocate a task slot from the front of 0x408162..0x40DF62 with flags 0xFFFF. */
static int sKk_000C3E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6 = r->a[6];
    uint32_t d1 = r->d[1];
    uint16_t d0_w = (uint16_t)r->d[0];
    uint32_t a0 = r->a[0];
    uint32_t tbl;
    int16_t cnt;

    r->a[7] = sp - 4u;                                             /* 0x000C3E move.l a6,-(a7) */
    wr32(m, r->a[7], a6);
    a6 = 0x00408162u;                                              /* 0x000C40 lea.l $408162.l,a6 */
    r->a[7] -= 4u;                                                 /* 0x000C46 move.l d1,-(a7) */
    wr32(m, r->a[7], d1);
    d1 = 0xFFFFFFFFu;                                              /* 0x000C48 moveq #$ff,d1 */

    while (rd16(m, a6) != 0u) {                                    /* 0x000C4A bra.b $c62 ; 0x000C62 tst.w (a6) ; 0x000C64 beq.b $c78 */
        a6 += 0x200u;                                              /* 0x000C66 lea.l $200(a6),a6 */
        if (a6 >= 0x0040E162u) {                                   /* 0x000C6A cmpa.l #$40e162,a6 ; 0x000C70 bcs.b $c62 */
            /* 0x000C72 (not run in this copy, not counted here: validated in another file) */
            r->d[1] = rd32(m, r->a[7]);
            r->a[6] = rd32(m, r->a[7] + 4u);
            r->a[7] = sp + 4u;
            return 0;
        }
    }

    r->a[7] -= 2u;                                                 /* 0x000C78 move.w d0,-(a7) */
    wr16(m, r->a[7], d0_w);
    d0_w = rd16(m, r->a[7] + 0x0Eu);                               /* 0x000C7A move.w $e(a7),d0 */
    r->a[7] -= 4u;                                                 /* 0x000C7E move.l a0,-(a7) */
    wr32(m, r->a[7], a0);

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
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[7] + 4u);     /* 0x000CB2 move.w (a7)+,d0 */
    r->d[1] = rd32(m, r->a[7] + 6u);                               /* 0x000CB4 move.l (a7)+,d1 */
    r->a[6] = rd32(m, r->a[7] + 10u);                              /* 0x000CB6 movea.l (a7)+,a6 */
    r->a[7] = sp + 4u;                                             /* 0x000CB8 rts */
    return 0;
}

/* ROM 0x000C34: deactivate task slot matching arg0 via Kk_000B56 and allocate via 0x000C3E. */
static int sKk_000C34(const f3mem_t *m, f3regs_t *r)
{
    uint16_t id = rd16(m, r->a[7] + 4u);

    push_word(m, r, id);                                           /* 0x000C34 move.w $4(a7),-(a7) */
    push_long(m, r, 0x00000C3Cu);                                  /* 0x000C38 jsr $b56(pc) */
    if (Kk_000B56(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x000C3C addq.l #$2,a7 */
    return sKk_000C3E(m, r);
}

int Kk_03CA44(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t d1, d2, d3;
    uint16_t d6w;

    push_long(m, r, 0x0003CA48u);                                  /* 0x03CA44 jsr $3cd7a(pc) */
    if (Kk_03CD7A(m, r) < 0) {
        return -1;
    }
    wr8(m, a2 + 0x0Cu, (uint8_t)r->d[0]);                          /* 0x03CA48 move.b d0,$c(a2) */
    wr8(m, a2 + 0x84u, (uint8_t)r->d[0]);                          /* 0x03CA4C move.b d0,$84(a2) */

    if (((uint8_t)r->d[5] & 0x80u) == 0u) {                        /* 0x03CA50 tst.b d5 ; 0x03CA52 bmi.b $3ca70 */
        int32_t off = (int32_t)(int16_t)r->d[5] * 8;
        uint8_t d0b;
        d2 = rd32(m, (uint32_t)(0x0003C8BA + off));                 /* 0x03CA54 move.l $fe64(pc,d5.w*8),d2 */
        d3 = rd32(m, (uint32_t)(0x0003C8BE + off));                 /* 0x03CA5A move.l $fe62(pc,d5.w*8),d3 */
        d0b = (uint8_t)((uint8_t)r->d[0] - 3u);                    /* 0x03CA60 subq.b #$3,d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
        if (d0b != 0u) {                                           /* 0x03CA62 beq.b $3ca68 */
            d2 = (uint32_t)(-(int32_t)d2);                         /* 0x03CA64 neg.l d2 */
            d3 = (uint32_t)(-(int32_t)d3);                         /* 0x03CA66 neg.l d3 */
        }
        r->d[2] = d2;
        r->d[3] = d3;
        wr32(m, a2 + 0x7Cu, d2);                                   /* 0x03CA68 move.l d2,$7c(a2) */
        wr32(m, a2 + 0x80u, d3);                                   /* 0x03CA6C move.l d3,$80(a2) */
    }

    d6w = (uint16_t)r->d[6];                                       /* 0x03CA70 cmpi.w #$11,d6 ; 0x03CA74 bhi.b $3ca84 */
    if (d6w <= 0x11u) {
        uint8_t b = rd8(m, a2);                                    /* 0x03CA76 move.b $0(a2),d1 */
        b &= rd8(m, a3);                                           /* 0x03CA7A and.b $0(a3),d1 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | b;
        if ((b & 0x80u) != 0u) {                                   /* 0x03CA7E bpl.b $3ca84 */
            r->d[5] = 0x00010000u;                                 /* 0x03CA80..0x03CA82 moveq #$1,d5 ; swap d5 */
        }
    }

    r->d[5] = (r->d[5] << 16) | (r->d[5] >> 16);                   /* 0x03CA84 swap d5 */
    if (((uint8_t)r->d[5] & 0x80u) == 0u) {                        /* 0x03CA86 tst.b d5 ; 0x03CA88 bmi.b $3ca9a */
        d1 = rd32(m, (uint32_t)(0x0003C8DA + (int32_t)(int16_t)r->d[5] * 4)); /* 0x03CA8A move.l $fe4e(pc,d5.w*4),d1 */
        wr16(m, a2 + 0x64u, (uint16_t)d1);                         /* 0x03CA90 move.w d1,$64(a2) */
        d1 = (d1 << 16) | (d1 >> 16);                              /* 0x03CA94 swap d1 */
        wr16(m, a3 + 0x64u, (uint16_t)d1);                         /* 0x03CA96 move.w d1,$64(a3) */
        r->d[1] = d1;
    }

    d6w = (uint16_t)(d6w + 1u);                                    /* 0x03CA9A addq.w #$1,d6 */
    r->d[6] = set_word(r->d[6], d6w);
    wr16(m, a2 + 0x1Au, d6w);                                      /* 0x03CA9C move.w d6,$1a(a2) */

    push_long(m, r, a2);                                           /* 0x03CAA0 move.l a2,-(a7) */
    push_word(m, r, rd16(m, a2 + 0x14u));                          /* 0x03CAA2 move.w $14(a2),-(a7) */
    push_long(m, r, 0x0003CAAAu);                                  /* 0x03CAA6 jsr $c34.w */
    if (sKk_000C34(m, r) < 0) {
        return -1;
    }
    r->a[7] += 6u;                                                 /* 0x03CAAA addq.l #$6,a7 */
    r->a[7] += 4u;                                                 /* 0x03CAAC rts */
    return 0;
}
