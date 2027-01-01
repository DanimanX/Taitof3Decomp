/* ROM 0x00138E: mid-instruction entry into 0x00138C epilogue; build 8-byte exception frame on stack and fall through to TRAP #12 handler (0x00139E). */
#include "pb_auto.h"

int Pb_00138E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    /* 0x00138E btst.l d3, d0 (Z flag overwritten by rte at 0x0013BC) */
    wr32(m, sp - 2u, rd32(m, sp));                  /* 0x001390 move.l (a7), -$2(a7) */
    wr16(m, sp + 2u, 0u);                           /* 0x001394 clr.w $2(a7) */
    r->a[7] = sp - 2u;                              /* 0x001398 subq.l #$2, a7 */
    push_word(m, r, rd16(m, r->a[5] - 0x250Cu));    /* 0x00139A move.w -$250c(a5), -(a7) */
    return Pb_00139E(m, r);                         /* 0x00139E..0x0013BC fall-through to TRAP #12 handler */
}
