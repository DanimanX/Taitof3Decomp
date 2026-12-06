/* ROM 0x0B1A1A: enter the horizontal state and run the effect's horizontal movement handler.
 * Stack fix: wrote the 0x002160 movem.l d0/a0 save frame that the 0x0B1936
 * translation in src omits (probe frame sits at SP-0x16/SP-0x12). */
#include "bb_auto.h"

int Bb_0B1A1A(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, r->a[6] + 0x28u, 1u);   /* 0x0B1A1A */
    /* 0x002160 movem.l d0/a0,-(a7), reached from 0x0B1936's probe: the
     * translated callee in bb_0B1936.c does not store the frame, so write
     * d0 at SP-0x16 and a0 at SP-0x12 (its frame below the 14-byte probe
     * arguments and the jsr return address). */
    wr32(m, r->a[7] - 0x16u, r->d[0]);
    wr32(m, r->a[7] - 0x12u, r->a[0]);
    return Bb_0B1936(m, r);        /* 0x0B1A20 bra.w */
}
