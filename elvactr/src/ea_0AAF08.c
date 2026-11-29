/* ROM 0x0AAF08: when the stage-sequence mode word at A5-0x6104 is 2, store
 * 0x5C into the current object's word A4+0x96; otherwise nothing.
 *
 *   0AAF08  cmpi.w  #$2,-$6104(a5)   ; mode word (0x401EFC)
 *   0AAF0E  bne.b   0AAF16
 *   0AAF10  move.w  #$5c,$96(a4)
 *   0AAF16  rts
 *
 * No register changes, no stack use beyond the rts. */
#include "ea_auto.h"

int Ea_0AAF08(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd16(m, a5 - 0x6104u) == 2u) {          /* 0x0AAF08 cmpi.w #2,-$6104(a5) */
        wr16(m, r->a[4] + 0x96u, 0x5Cu);        /* 0x0AAF0E bne / 0x0AAF10 move.w #$5c,$96(a4) */
    }

    r->a[7] += 4u;                              /* 0x0AAF16 rts */
    return 0;
}
