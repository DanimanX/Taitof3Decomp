/* ROM 0x0007E0: update the F3 scroll/pf chip registers at 0x660000 and advance
 * the four layer scroll shadows in Work RAM (A5 = 0x410000). */
#include "kk_auto.h"

int Kk_0007E0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x00660000u;                     /* 0x0007E0 */
    uint32_t d3 = 0x0000003Fu;                     /* 0x0007E6 */
    uint16_t d2w = rd16(m, a5 - 0x7EFAu);          /* 0x0007E8 */
    uint32_t a1;
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint16_t w;

    r->d[2] = set_word(r->d[2], d2w);
    if (d2w == 0u)                                 /* 0x0007EC: screen not flipped */
        a1 = 0x000007B8u;                          /* 0x0007EE, 0x0007F2 */
    else
        a1 = 0x000007CCu;                          /* 0x0007F4 */

    w = (uint16_t)(rd16(m, a5 - 0x7EA6u) + rd16(m, a1)); /* 0x0007F8..0x0007FC */
    a1 += 2u;
    d0 = set_word(d0, w);
    wr16(m, a0 + 0x18u, w);                        /* 0x0007FE */

    w = (uint16_t)(rd16(m, a5 - 0x7EAAu) + rd16(m, a1)); /* 0x000802..0x000806 */
    a1 += 2u;
    d0 = set_word(d0, w);
    wr16(m, a0 + 0x1Au, w);                        /* 0x000808 */

    /* the ROM has four unrolled copies (one per playfield): each line lists its four addresses */
    for (uint32_t i = 0u; i < 4u; i++) {
        uint32_t off = i * 0x10u;
        d0 = rd32(m, a5 - 0x7EE0u + off); /* 0x00080C, 0x00082C, 0x00084E, 0x000870 */
        d1 = rd32(m, a5 - 0x7EECu + off); /* 0x000810, 0x000830, 0x000852, 0x000874 */
        d0 <<= 6; /* 0x000814, 0x000834, 0x000856, 0x000878 */
        d1 <<= 7; /* 0x000816, 0x000836, 0x000858, 0x00087A */
        d0 = (d0 >> 16) | (d0 << 16); /* 0x000818, 0x000838, 0x00085A, 0x00087C */
        d1 = (d1 >> 16) | (d1 << 16); /* 0x00081A, 0x00083A, 0x00085C, 0x00087E */
        d0 = set_word(d0, (uint16_t)d0 ^ d2w); /* 0x00081C, 0x00083C, 0x00085E, 0x000880 */
        d1 = set_word(d1, (uint16_t)d1 ^ d2w); /* 0x00081E, 0x00083E, 0x000860, 0x000882 */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a1))); /* 0x000820, 0x000840, 0x000862, 0x000884 */
        a1 += 2u;
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 + rd16(m, a1))); /* 0x000822, 0x000842, 0x000864, 0x000886 */
        a1 += 2u;
        d0 = set_word(d0, (uint16_t)d0 ^ (uint16_t)d3); /* 0x000824, 0x000844, 0x000866, 0x000888 */
        wr16(m, a0 + i * 2u, (uint16_t)d0); /* 0x000826, 0x000846, 0x000868, 0x00088A */
        wr16(m, a0 + 0x08u + i * 2u, (uint16_t)d1); /* 0x000828, 0x00084A, 0x00086C, 0x00088E */
    }

    wr16(m, a5 - 0x7EAAu, rd16(m, a5 - 0x7EACu));  /* 0x000892 */
    wr32(m, a5 - 0x7EE0u, rd32(m, a5 - 0x7EE4u));  /* 0x000898 */
    wr32(m, a5 - 0x7ED0u, rd32(m, a5 - 0x7ED4u));  /* 0x00089E */
    wr32(m, a5 - 0x7EC0u, rd32(m, a5 - 0x7EC4u));  /* 0x0008A4 */
    wr32(m, a5 - 0x7EB0u, rd32(m, a5 - 0x7EB4u));  /* 0x0008AA */
    wr16(m, a5 - 0x7EA6u, rd16(m, a5 - 0x7EA8u));  /* 0x0008B0 */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[3] = d3;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                 /* 0x0008B6 rts */
    return 0;
}
