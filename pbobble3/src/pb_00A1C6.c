/* ROM 0x00A1C6: copy 0x48 longs from ROM 0x0003143C to GFX RAM 0x0061EC00. */
#include "pb_auto.h"

int Pb_00A1C6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d1 = 0u;                               /* 0x00A1C6 moveq #$0,d1 */
    uint32_t d0;

    do {
        uint32_t off = d1 * 4u;
        wr32(m, 0x0061EC00u + off, rd32(m, 0x0003143Cu + off)); /* 0x00A1C8 move.l ($3143c,d1.l*4),($61ec00,d1.l*4) */
        d1 += 1u;                                   /* 0x00A1D6 addq.l #$1,d1 */
        d0 = 0x48u;                                 /* 0x00A1D8 moveq #$48,d0 */
    } while ((int32_t)d1 < (int32_t)d0);            /* 0x00A1DA..0x00A1DC cmp.l d0,d1 ; blt */

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] += 4u;                                  /* 0x00A1DE rts */
    return 0;
}
