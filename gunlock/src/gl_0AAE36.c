/* ROM 0x0AAE36: populate 8 triples at (A0)+ from (A1)+ offset by D3/D4/D5, clear 64 longs at A4+0xA0, queue palette 0x6604, and set next handler 0x0AAEAA. */
#include "gl_auto.h"

int Gl_0AAE36(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint16_t d3w = (uint16_t)r->d[3];
    uint16_t d4w = (uint16_t)r->d[4];
    uint16_t d5w = (uint16_t)r->d[5];
    uint16_t d7w = 7u;

    /* 0x0AAE36..0x0AAE4A */
    for (;;) {
        uint16_t v;

        v = (uint16_t)(rd16(m, a1) + d3w);
        a1 += 2u;
        wr16(m, a0, v);
        a0 += 2u;

        v = (uint16_t)(rd16(m, a1) + d4w);
        a1 += 2u;
        wr16(m, a0, v);
        a0 += 2u;

        v = (uint16_t)(rd16(m, a1) + d5w);
        a1 += 2u;
        r->d[0] = set_word(r->d[0], v);
        wr16(m, a0, v);
        a0 += 2u;

        d7w = (uint16_t)(d7w - 1u);
        if (d7w == 0xFFFFu)
            break;
    }
    r->a[1] = a1;

    /* 0x0AAE4E..0x0AAE58 */
    a0 = a4 + 0xA0u;
    d7w = 0x3Fu;
    for (;;) {
        wr32(m, a0, 0u);
        a0 += 4u;
        d7w = (uint16_t)(d7w - 1u);
        if (d7w == 0xFFFFu)
            break;
    }
    r->d[7] = set_word(r->d[7], d7w);

    /* 0x0AAE5C bra.w $aae90 */
    r->d[0] = set_word(r->d[0], 0x6604u);            /* 0x0AAE90 */
    r->d[1] = 4u;                                    /* 0x0AAE94 */
    r->a[0] = 0x000AADC6u;                           /* 0x0AAE96 */
    push_long(m, r, 0x000AAEA0u);                    /* 0x0AAE9A jsr $2c50.l */
    if (Gl_002C50(m, r) < 0)
        return -1;

    /* 0x0AAEA0 move.l #$aaeaa, $4(a4) */
    wr32(m, a4 + 0x04u, 0x000AAEAAu);

    /* 0x0AAEA8 rts */
    r->a[7] += 4u;
    return 0;
}
