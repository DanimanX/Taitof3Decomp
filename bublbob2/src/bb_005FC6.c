/* ROM 0x005FC6: when A5-0x326B == 2, saturating-increment the byte
 * pointed to by stack arg SP+4 (capped at 0xFF). */
#include "bb_auto.h"

int Bb_005FC6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];

    if (rd8(m, a5 - 0x326Bu) == 2u) {          /* 0x005FC8-0x005FCE */
        uint32_t ptr = rd32(m, sp + 4u);       /* 0x005FD0 ([$8,a7]) */
        uint8_t v = rd8(m, ptr);

        if (v != 0xFFu)                        /* 0x005FD6-0x005FDA addi.b #1 ; bcs */
            wr8(m, ptr, (uint8_t)(v + 1u));    /* 0x005FDC */
    }
    r->a[7] = sp + 4u;                         /* 0x005FE2-0x005FE4 */
    return 0;
}
