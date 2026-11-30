/* ROM 0x0EE180: text RAM address of a cell (caller's frame A6: +0xC column,
 * +0xE row; bits 8-10 of the row word select 0x1000 pages, bits 0-1 the
 * 0x200 lines) into A6-8, mirrored on a flipped screen (base from 0x0EE1D0)
 * + 0x624000. d1 is saved and restored. */
#include "bb_auto.h"

int Bb_0EE180(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], d0;
    uint16_t d1, row = rd16(m, a6 + 0x0Eu);
    int flip = rd16(m, r->a[5] - 0x8000u) != 0u;

    wr16(m, r->a[7] - 2u, (uint16_t)r->d[1]);  /* 0x0EE180 move.w d1,-(a7) */
    d0 = (uint16_t)((row & 0x0700u) << 4);     /* 0x0EE182-0x0EE18C */
    d1 = (uint16_t)(((row & 3u) * 2u) << 8);   /* 0x0EE18E-0x0EE198 */
    d0 = (uint16_t)(d0 + d1);                  /* 0x0EE19A */
    d1 = (uint16_t)((rd16(m, a6 + 0x0Cu) & 0xFFu) * 2u); /* 0x0EE19C-0x0EE1A4 */
    if (flip)
        d1 = (uint16_t)-d1;                    /* 0x0EE1AC */
    d0 = (uint16_t)(d0 + d1);                  /* 0x0EE1AE */
    d1 = flip ? 1u : 0u;                       /* 0x0EE1B0-0x0EE1B8 sne ; ext.w ; neg.w */
    d0 = (uint16_t)(d0 + rd16(m, 0x000EE1D0u + d1 * 2u)); /* 0x0EE1BA */
    d0 += 0x00624000u;                         /* 0x0EE1C2 */
    wr32(m, a6 - 8u, d0);                      /* 0x0EE1C8 */
    r->d[0] = d0;
    r->a[7] += 4u;                             /* 0x0EE1CC move.w (a7)+,d1 ; rts */
    return 0;
}
