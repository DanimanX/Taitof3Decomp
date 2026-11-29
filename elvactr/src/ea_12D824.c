/* ROM 0x12D824: copy 0x20-byte records from the pointer table passed on the
 * stack (8(A6)) - each pair of longs (source, destination) copies one record,
 * and the walk stops at the first null source slot. */
#include "ea_auto.h"

int Ea_12D824(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0, a1, a2;

    /* 0x12D824 link.w a6,#0 ; 0x12D828 movem.l a0-a2,-(a7) */
    a0 = rd32(m, sp + 4u);                           /* 0x12D82C movea.l $8(a6),a0 */

    while (rd32(m, a0) != 0u) {                      /* 0x12D830 tst.l (a0) ; beq */
        a1 = rd32(m, a0);                            /* 0x12D836 movea.l (a0)+,a1 */
        a0 += 4u;
        a2 = rd32(m, a0);                            /* 0x12D838 movea.l (a0)+,a2 */
        a0 += 4u;

        for (unsigned i = 0; i < 7u; ++i) {          /* 0x12D83A..0x12D846 */
            wr32(m, a2, rd32(m, a1));
            a1 += 4u;
            a2 += 4u;
        }
        wr32(m, a2, rd32(m, a1));                    /* 0x12D848 move.l (a1),(a2) */
    }

    /* 0x12D84C movem.l (a7)+,a0-a2 ; 0x12D850 unlk a6 ; 0x12D852 rts */
    r->a[7] = sp + 4u;
    return 0;
}
