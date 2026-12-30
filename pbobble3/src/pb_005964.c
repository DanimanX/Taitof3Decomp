/* ROM 0x005964: copy 0x800 longs from ROM 0x080E7C to 0x61E000..0x61FFFF, word-swapping each long. */
#include "pb_auto.h"

int Pb_005964(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x00080E7Cu;                          /* 0x005964 lea.l $80e7c.l,a0 */
    uint16_t d0 = 0x07FFu;                              /* 0x00596A move.w #$7ff,d0 */
    uint32_t a1 = 0x0061E000u;                          /* 0x00596E lea.l $61e000.l,a1 */
    uint32_t d1 = r->d[1];

    do {                                                /* 0x005974..0x00597A */
        uint32_t v = rd32(m, a0);                       /* 0x005974 move.l (a0)+,d1 */
        a0 += 4u;
        d1 = (v << 16) | (v >> 16);                     /* 0x005976 swap d1 */
        wr32(m, a1, d1);                                /* 0x005978 move.l d1,(a1)+ */
        a1 += 4u;
    } while (d0-- != 0u);                               /* 0x00597A dbra d0,$5974 */

    r->a[0] = a0;
    r->a[1] = a1;
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = d1;
    r->a[7] += 4u;                                      /* 0x00597E rts */
    return 0;
}
