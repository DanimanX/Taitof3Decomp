/* ROM 0x0C9F04: compare enemy A6's Y position with its target player *(A6+0x7C)
 * to set vertical mode +0x71 (0 = above, 1 = below, 2 = level), and tick timer
 * +0x60 reloading from +0x7A while toggling +0x67 bit 0. */
#include "bb_auto.h"

int Bb_0C9F04(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint32_t a0 = rd32(m, a6 + 0x7Cu);              /* 0x0C9F04 */
    uint16_t d0 = (uint16_t)(rd16(m, a0 + 0x0Au) - rd16(m, a6 + 0x0Au)); /* 0x0C9F08-0x0C9F0C */
    uint16_t t;

    r->a[0] = a0;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if (d0 == 0u) {                                 /* 0x0C9F10 */
        wr8(m, a6 + 0x6Au, 0u);                     /* 0x0C9F12 */
        wr8(m, a6 + 0x64u, 0u);                     /* 0x0C9F16 */
        wr8(m, a6 + 0x71u, 2u);                     /* 0x0C9F1A */
    } else if (d0 & 0x8000u) {                      /* 0x0C9F22-0x0C9F24 */
        wr8(m, a6 + 0x71u, 0u);                     /* 0x0C9F26 */
    } else {
        wr8(m, a6 + 0x64u, 0u);                     /* 0x0C9F2C */
        wr8(m, a6 + 0x71u, 1u);                     /* 0x0C9F30 */
    }

    t = (uint16_t)(rd16(m, a6 + 0x60u) - 1u);       /* 0x0C9F36 */
    wr16(m, a6 + 0x60u, t);
    if (t & 0x8000u) {                              /* 0x0C9F3A bpl */
        uint16_t d1 = rd16(m, a6 + 0x7Au);          /* 0x0C9F3C */

        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        wr16(m, a6 + 0x60u, d1);                    /* 0x0C9F40 */
        wr8(m, a6 + 0x64u, 0u);                     /* 0x0C9F44 */
        wr8(m, a6 + 0x67u, (uint8_t)(rd8(m, a6 + 0x67u) ^ 1u)); /* 0x0C9F48 */
    }
    r->a[7] += 4u;                                  /* 0x0C9F4E rts */
    return 0;
}
