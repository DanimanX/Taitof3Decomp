/* ROM 0x055450: fill 0xE0 words at 0x62B000 + (int16_t)(A5-0x7EF8) with 0x700C. */
#include "kk_auto.h"

int Kk_055450(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = (uint32_t)(0x0062B000 + (int32_t)(int16_t)rd16(m, r->a[5] - 0x7EF8u)); /* 0x055450..0x055456 */
    uint16_t d0w = 0x00DFu;                                        /* 0x05545A move.w #$df,d0 */

    do {
        wr16(m, a0, 0x700Cu);                                      /* 0x05545E move.w #$700c,(a0)+ */
        a0 += 2u;
        d0w = (uint16_t)(d0w - 1u);                                /* 0x055462 dbra d0,$5545e */
    } while (d0w != 0xFFFFu);

    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], d0w);
    r->a[7] += 4u;                                                 /* 0x055466 rts */
    return 0;
}
