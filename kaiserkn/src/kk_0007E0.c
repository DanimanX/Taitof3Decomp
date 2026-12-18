/* ROM 0x0007E0: update the F3 scroll/pf chip registers at 0x660000 and advance
 * the four layer scroll shadows in Work RAM (A5 = 0x410000). */
#include "kk_auto.h"

int Kk_0007E0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x00660000u;                     /* 0x0007E0 */
    uint32_t d3 = 0x0000003Fu;                     /* 0x0007E6 */
    uint16_t d2w = rd16(m, a5 - 0x7EFAu);          /* 0x0007E8 */
    uint32_t a1 = (d2w == 0u) ? 0x000007B8u        /* 0x0007EE (no capture reaches it yet, not counted) */
                              : 0x000007CCu;       /* 0x0007EC, 0x0007F4 */
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint16_t w;

    r->d[2] = set_word(r->d[2], d2w);

    w = (uint16_t)(rd16(m, a5 - 0x7EA6u) + rd16(m, a1)); /* 0x0007F8..0x0007FC */
    a1 += 2u;
    d0 = set_word(d0, w);
    wr16(m, a0 + 0x18u, w);                        /* 0x0007FE */

    w = (uint16_t)(rd16(m, a5 - 0x7EAAu) + rd16(m, a1)); /* 0x000802..0x000806 */
    a1 += 2u;
    d0 = set_word(d0, w);
    wr16(m, a0 + 0x1Au, w);                        /* 0x000808 */

    for (uint32_t i = 0u; i < 4u; i++) {
        uint32_t off = i * 0x10u;
        d0 = rd32(m, a5 - 0x7EE0u + off);          /* 0x00080C / 82C / 84E / 870 */
        d1 = rd32(m, a5 - 0x7EECu + off);          /* 0x000810 / 830 / 852 / 874 */
        d0 <<= 6;                                  /* 0x000814 / ... */
        d1 <<= 7;                                  /* 0x000816 / ... */
        d0 = (d0 >> 16) | (d0 << 16);              /* 0x000818 swap d0 */
        d1 = (d1 >> 16) | (d1 << 16);              /* 0x00081A swap d1 */
        d0 = set_word(d0, (uint16_t)d0 ^ d2w);     /* 0x00081C */
        d1 = set_word(d1, (uint16_t)d1 ^ d2w);     /* 0x00081E */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a1))); /* 0x000820 */
        a1 += 2u;
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 + rd16(m, a1))); /* 0x000822 */
        a1 += 2u;
        d0 = set_word(d0, (uint16_t)d0 ^ (uint16_t)d3); /* 0x000824 */
        wr16(m, a0 + i * 2u, (uint16_t)d0);        /* 0x000826 / 846 / 868 / 88A */
        wr16(m, a0 + 0x08u + i * 2u, (uint16_t)d1); /* 0x000828 / 84A / 86C / 88E */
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
