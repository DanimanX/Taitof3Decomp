/* ROM 0x0EDE40: scale the RGB bytes of D3 by the unsigned weight D2.w. */
#include "bb_auto.h"

int Bb_0EDE40(const f3mem_t *m, f3regs_t *r)
{
    uint32_t rgb = r->d[3];
    uint32_t weight = (uint16_t)r->d[2];
    uint32_t blue = (rgb & 0xFFu) * weight;    /* 0x0EDE40-0x0EDE44 */
    uint32_t green = ((rgb >> 8) & 0xFFu) * weight; /* 0x0EDE48-0x0EDE4C */
    uint32_t red = ((rgb >> 16) & 0xFFu) * weight;  /* 0x0EDE54-0x0EDE58 */

    (void)m;
    r->d[0] = ((red & 0xFF00u) << 8) | (red >> 16); /* 0x0EDE5A-0x0EDE5C */
    r->d[1] = (blue & 0xFFFF0000u) | ((blue >> 8) & 0xFFu) |
              (green & 0xFF00u) | r->d[0];      /* 0x0EDE46, 0x0EDE4E-0x0EDE52, 0x0EDE5E */
    r->a[7] += 4u;                              /* 0x0EDE60 */
    return 0;
}
