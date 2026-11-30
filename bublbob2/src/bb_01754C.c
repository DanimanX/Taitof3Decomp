/* ROM 0x01754C: clear a block of SP+4 rows of SP+6 bytes (in longs) at
 * SP+8. d0-d2/a0 are saved and restored. */
#include "bb_auto.h"

int Bb_01754C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a0 = rd32(m, sp + 8u);
    uint16_t rows = (uint16_t)(rd16(m, sp + 4u) - 1u), d1 = (uint16_t)((rd16(m, sp + 6u) >> 2) - 1u), d2;

    wr32(m, sp - 16u, r->d[0]); wr32(m, sp - 12u, r->d[1]); /* 0x01754C movem.l d0-d2/a0,-(a7) */
    wr32(m, sp - 8u, r->d[2]); wr32(m, sp - 4u, r->a[0]);
    do {
        d2 = d1;                               /* 0x017562 */
        do {
            wr32(m, a0, 0u); a0 += 4u;         /* 0x017564 */
        } while (d2-- != 0u);                  /* 0x01756A dbra d2 */
    } while (rows-- != 0u);                    /* 0x01756E dbra d0 */
    r->a[7] = sp + 4u;                         /* 0x017572 movem.l (a7)+ ; rts */
    return 0;
}
