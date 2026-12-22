/* ROM 0x050D48: check AABB overlap between fighters A2 (at D2,D3) and A3 (at D4,D5), returning C=1 on overlap. */
#include "kk_auto.h"

int Kk_050D48(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint16_t d0w = (uint16_t)((uint16_t)r->d[2] - (uint16_t)r->d[4]); /* 0x050D48..0x050D4A move.w d2,d0 ; sub.w d4,d0 */
    uint16_t d1w = (uint16_t)(rd16(m, a2 + 0x1Cu) + rd16(m, a3 + 0x1Cu)); /* 0x050D4C..0x050D50 */
    uint16_t h_a3, h_a2;

    d0w = (uint16_t)(d0w + d1w);                          /* 0x050D54 add.w d1,d0 */
    d1w = (uint16_t)(d1w + d1w);                          /* 0x050D56 add.w d1,d1 */
    d0w = (uint16_t)(d0w - 1u);                           /* 0x050D58 subq.w #1,d0 */
    d1w = (uint16_t)(d1w - 1u);                           /* 0x050D5A subq.w #1,d1 */

    if (d0w >= d1w) {                                     /* 0x050D5C..0x050D5E cmp.w d1,d0 ; bcc.b $50d84 */
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], d1w);
        r->sr &= (uint16_t)~0x0001u;
        r->a[7] += 4u;                                    /* 0x050D84 rts */
        return 0;
    }

    d0w = (uint16_t)r->d[3];                              /* 0x050D60 move.w d3,d0 */
    h_a3 = rd16(m, a3 + 0x1Eu);                           /* 0x050D62 tst.w $1e(a3) */
    if (h_a3 == 0u) {                                     /* 0x050D66 beq.b $50d86 */
        r->d[0] = set_word(r->d[0], 0u);                  /* 0x050D86 clr.w d0 (clears C) */
        r->d[1] = set_word(r->d[1], d1w);
        r->sr &= (uint16_t)~0x0001u;
        r->a[7] += 4u;                                    /* 0x050D88 rts */
        return 0;
    }
    h_a2 = rd16(m, a2 + 0x1Eu);                           /* 0x050D68 move.w $1e(a2),d1 */
    d1w = h_a2;
    if (h_a2 == 0u) {                                     /* 0x050D6C beq.b $50d86 */
        r->d[0] = set_word(r->d[0], 0u);                  /* 0x050D86 clr.w d0 (clears C) */
        r->d[1] = set_word(r->d[1], 0u);
        r->sr &= (uint16_t)~0x0001u;
        r->a[7] += 4u;                                    /* 0x050D88 rts */
        return 0;
    }

    d0w = (uint16_t)(d0w + d1w);                          /* 0x050D6E add.w d1,d0 */
    d0w = (uint16_t)(d0w - (uint16_t)r->d[5]);            /* 0x050D70 sub.w d5,d0 */
    d1w = (uint16_t)(d1w + h_a3);                         /* 0x050D72 add.w $1e(a3),d1 */
    d0w = (uint16_t)(d0w - rd16(m, a3 + 0xA8u));          /* 0x050D76 sub.w $a8(a3),d0 */
    d1w = (uint16_t)(d1w - rd16(m, a2 + 0xA8u));          /* 0x050D7A sub.w $a8(a2),d1 */
    d1w = (uint16_t)(d1w - rd16(m, a3 + 0xA8u));          /* 0x050D7E sub.w $a8(a3),d1 */

    if (d0w < d1w) {                                      /* 0x050D82 cmp.w d1,d0 */
        r->sr |= 0x0001u;
    } else {
        r->sr &= (uint16_t)~0x0001u;
    }
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->a[7] += 4u;                                        /* 0x050D84 rts */
    return 0;
}
