/* ROM 0x0AAE0E: initialize A4 object scroll base and palette staging, clear +0xA0..+0x19F, queue palette at 0x6604, and set next handler 0x0AAEAA. */
#include "gl_auto.h"

int Gl_0AAE0E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d3w, d4w, d5w, d7w;
    uint32_t a0, a1;

    /* 0x0AAE0E clr.b $14(a4) */
    wr8(m, a4 + 0x14u, 0u);

    /* 0x0AAE12 jsr $aaf90(pc) */
    push_long(m, r, 0x000AAE16u);
    if (Gl_0AAF90(m, r) < 0)
        return -1;

    /* 0x0AAE16..0x0AAE2A copy +8/+C/+10 words to +A/+E/+12 and D3..D5 */
    d3w = rd16(m, a4 + 0x08u);
    r->d[3] = set_word(r->d[3], d3w);
    wr16(m, a4 + 0x0Au, d3w);

    d4w = rd16(m, a4 + 0x0Cu);
    r->d[4] = set_word(r->d[4], d4w);
    wr16(m, a4 + 0x0Eu, d4w);

    d5w = rd16(m, a4 + 0x10u);
    r->d[5] = set_word(r->d[5], d5w);
    wr16(m, a4 + 0x12u, d5w);

    /* 0x0AAE2E..0x0AAE32 */
    a0 = a4 + 0x60u;
    a1 = 0x000AAE60u;

    /* 0x0AAE36..0x0AAE4A: add D3/D4/D5 to 8 triples from 0xAAE60 into A4+0x60 */
    d7w = 7u;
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

    /* 0x0AAE4E..0x0AAE58: clear 64 longs at A4+0xA0 */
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
    r->a[1] = 0x000AAE90u;                           /* from 0xAAE32 + 0x30 = 0xAAE90 */
    push_long(m, r, 0x000AAEA0u);                    /* 0x0AAE9A jsr $2c50.l */
    if (Gl_002C50(m, r) < 0)
        return -1;

    /* 0x0AAEA0 move.l #$aaeaa, $4(a4) */
    wr32(m, a4 + 0x04u, 0x000AAEAAu);

    /* 0x0AAEA8 rts */
    r->a[7] += 4u;
    return 0;
}
