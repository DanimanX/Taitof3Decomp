/* ROM 0x0CEB22: compute angle from (A6) to (0xA0,0x70) via 0x0BDC16, velocity at speed 0x20 via 0x0BDD3E, advance +0x6C. */
#include "bb_auto.h"

int Bb_0CEB22(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t d0;

    wr8(m, a6, (uint8_t)(rd8(m, a6) | 4u));    /* 0x0CEB22 bset #2,(a6) */
    r->d[0] = 0u;                              /* 0x0CEB26 moveq #0,d0 */
    push_long(m, r, 0x00A00000u);              /* 0x0CEB28 */
    push_long(m, r, 0x00700000u);              /* 0x0CEB2E */
    push_long(m, r, rd32(m, a6 + 6u));         /* 0x0CEB34 */
    push_long(m, r, rd32(m, a6 + 0x0Au));      /* 0x0CEB38 */
    push_word(m, r, 0u);                       /* 0x0CEB3C */
    push_long(m, r, 0u);                       /* 0x0CEB40 */
    push_long(m, r, 0x000CEB4Cu);              /* 0x0CEB46 jsr 0x0BDC16 */
    if (Bb_0BDC16(m, r) < 0)
        return -1;
    d0 = rd16(m, r->a[7] + 4u);                /* 0x0CEB4C */
    r->d[1] = rd32(m, r->a[7]);                /* 0x0CEB50 */
    r->a[7] += 0x16u;                          /* 0x0CEB52 */
    d0 = (uint16_t)((d0 >> 8) & 0xFFu);        /* 0x0CEB56-0x0CEB58 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;

    push_word(m, r, d0);                       /* 0x0CEB5C */
    push_word(m, r, 0x0020u);                  /* 0x0CEB5E */
    push_long(m, r, 0u);                       /* 0x0CEB62 */
    push_long(m, r, 0u);                       /* 0x0CEB68 */
    push_long(m, r, 0x000CEB74u);              /* 0x0CEB6E jsr 0x0BDD3E */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    wr32(m, a6 + 0x64u, rd32(m, r->a[7] + 4u)); /* 0x0CEB74 */
    wr32(m, a6 + 0x68u, rd32(m, r->a[7]));      /* 0x0CEB7A */
    r->a[7] += 0x0Cu;                          /* 0x0CEB7E */

    wr8(m, a6 + 0x6Cu, (uint8_t)(rd8(m, a6 + 0x6Cu) + 1u)); /* 0x0CEB82 */
    wr32(m, a6 + 0x26u, 0x000CDF2Cu);          /* 0x0CEB86 */
    wr32(m, a6 + 0x2Au, 0x000CDF2Cu);          /* 0x0CEB8E */
    wr16(m, a6 + 0x2Eu, 0u);                   /* 0x0CEB96 */
    r->a[7] += 4u;                             /* 0x0CEB9A rts */
    return 0;
}
