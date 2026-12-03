/* ROM 0x0ABEC8: item A4 enters state 0x42: play sound 0x78 (unless guarded),
 * clear bit 2 of (A4), set display flags, hit box 0x1717, score 0xFD00, set
 * vx +0x28 from 0x0ADEAE[+0x2C & 3], vy +0x2A = 0x800, and init anim from
 * 0x0AC32C[+0x2C & 3] via 0x0ABE70. */
#include "bb_auto.h"

/* ROM 0x0ABE70: init anim script from 0x0AA418[d2.w] and step via Bb_0431AE. */
static int h_0ABE70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d2 = (uint16_t)r->d[2];

    wr32(m, a4 + 0x38u, rd32(m, 0x000AA418u + (uint32_t)(int32_t)(int16_t)d2 * 4u)); /* 0x0ABE70 */
    wr16(m, a4 + 0x3Eu, 0xFFFFu);              /* 0x0ABE78 */
    wr16(m, a4 + 0x3Cu, 0u);                   /* 0x0ABE7E */
    wr8(m, a4 + 0x25u, (uint8_t)(rd8(m, a4 + 0x25u) | 0x08u)); /* 0x0ABE82 */
    push_long(m, r, a4);                       /* 0x0ABE88 */
    push_long(m, r, 0x000ABE90u);              /* 0x0ABE8A jsr 0x431ae */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x0ABE90 */
    r->a[7] += 4u;                             /* 0x0ABE94 rts */
    return 0;
}

int Bb_0ABEC8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t idx, d2;

    /* 0x0ABEC8..0x0ABEFA */
    if (rd8(m, a5 - 0x7E62u) != 0u || rd8(m, a5 + 0x021Cu) == 0u ||
        rd8(m, a5 - 0x326Bu) == 2u) {
        wr16(m, a5 - 0x32B4u, 0x0078u);        /* 0x0ABEEA */
        push_word(m, r, 0x0078u);              /* 0x0ABEF0 */
        push_long(m, r, 0x000ABEFAu);          /* 0x0ABEF4 jsr 0xf42e6 */
        if (Bb_0F42E6(m, r) < 0)
            return -1;
        r->a[7] += 2u;                         /* 0x0ABEFA */
    }
    wr8(m, a4, (uint8_t)(rd8(m, a4) & ~0x04u)); /* 0x0ABEFC */
    wr8(m, a4 + 1u, (uint8_t)(rd8(m, a4 + 1u) | 0x80u)); /* 0x0ABF00 */
    wr8(m, a4 + 2u, (uint8_t)(rd8(m, a4 + 2u) | 0x40u)); /* 0x0ABF06 */
    wr8(m, a4 + 3u, (uint8_t)(rd8(m, a4 + 3u) | 0x40u)); /* 0x0ABF0C */
    wr16(m, a4 + 0x26u, 0u);                   /* 0x0ABF12 */
    wr16(m, a4 + 0x18u, 0x1717u);              /* 0x0ABF16 */
    wr16(m, a4 + 0x12u, 0xFD00u);              /* 0x0ABF1C */
    wr8(m, a4 + 0x24u, 0x42u);                 /* 0x0ABF22 */
    idx = (uint16_t)(rd16(m, a4 + 0x2Cu) & 0x0003u); /* 0x0ABF28..0x0ABF2C */
    wr16(m, a4 + 0x28u, rd16(m, 0x000ADEAEu + (uint32_t)idx * 2u)); /* 0x0ABF30 */
    wr16(m, a4 + 0x2Au, 0x0800u);              /* 0x0ABF38 */
    d2 = rd16(m, 0x000AC32Cu + (uint32_t)idx * 2u); /* 0x0ABF3E */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    return h_0ABE70(m, r);                     /* 0x0ABF44 bra.w 0xabe70 */
}
