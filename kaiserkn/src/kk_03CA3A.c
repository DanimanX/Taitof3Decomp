/* ROM 0x03CA3A: compute facing via Kk_03CD7A, store guard/facing byte at A2+0x84, set fighter velocity/guard state, and respawn task via 0x000C34. */
#include "kk_auto.h"

/* ROM 0x000C34: deactivate task slot matching arg0 via Kk_000B56 and allocate via 0x000C3E. */
static int sKk_000C34(const f3mem_t *m, f3regs_t *r)
{
    r->pc = 0x000C34u;
    if (Kk_000C34(m, r) < 0) return -1;
    return r->pc == 0x000A86u ? -1 : 0;   /* a yield here has no resume point in this file */
}

int Kk_03CA3A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t d1, d2, d3;
    uint16_t d6w;

    push_long(m, r, 0x0003CA3Eu);                                  /* 0x03CA3A jsr $3cd7a(pc) */
    if (Kk_03CD7A(m, r) < 0) {
        return -1;
    }
    wr8(m, a2 + 0x84u, (uint8_t)r->d[0]);                          /* 0x03CA3E move.b d0,$84(a2) */

    if (((uint8_t)r->d[5] & 0x80u) == 0u) {                        /* 0x03CA42 bra.b $3ca50 ; 0x03CA50 tst.b d5 ; 0x03CA52 bmi.b $3ca70 */
        /* 0x03CA54 (not run in this copy, not counted here: validated in another file) */
        int32_t off = (int32_t)(int16_t)r->d[5] * 8;
        uint8_t d0b;
        d2 = rd32(m, (uint32_t)(0x0003C8BA + off));
        d3 = rd32(m, (uint32_t)(0x0003C8BE + off));
        d0b = (uint8_t)((uint8_t)r->d[0] - 3u);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
        if (d0b != 0u) {
            d2 = (uint32_t)(-(int32_t)d2);
            d3 = (uint32_t)(-(int32_t)d3);
        }
        r->d[2] = d2;
        r->d[3] = d3;
        wr32(m, a2 + 0x7Cu, d2);
        wr32(m, a2 + 0x80u, d3);
    }

    d6w = (uint16_t)r->d[6];                                       /* 0x03CA70 cmpi.w #$11,d6 ; 0x03CA74 bhi.b $3ca84 */
    if (d6w <= 0x11u) {
        uint8_t b = rd8(m, a2);                                    /* 0x03CA76 move.b $0(a2),d1 */
        b &= rd8(m, a3);                                           /* 0x03CA7A and.b $0(a3),d1 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | b;
        if ((b & 0x80u) != 0u) {                                   /* 0x03CA7E bpl.b $3ca84 */
            /* 0x03CA80 (not run in this copy, not counted here: validated in another file) */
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
