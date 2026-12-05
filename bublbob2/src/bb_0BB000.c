/* ROM 0x0BB000: not an instruction boundary.  The 0x0072 here is the d16 field
 * of `btst.b #$0,$72(a0)` at 0x0BAFFC (the real code is the tail of the object
 * step 0x0BAFxx: btst #1 / bne -> clr.l (a6) / rts), and nothing branches into
 * it; Ghidra seeded a function here anyway.  This is what the CPU decodes from
 * 0x0BB000 (same treatment as 0x003AA6): OR #$6706 into one word of (d8,A2,
 * D4.w*8) and clear the long at (A6), then return. */
#include "bb_auto.h"

int Bb_0BB000(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0BB000 ori.w #$6706,(0x75,a2,d4.w*8) */
    uint32_t ea = r->a[2] + (uint32_t)(int32_t)(int16_t)r->d[4] * 8u + 0x75u;

    wr16(m, ea, (uint16_t)(rd16(m, ea) | 0x6706u));
    wr32(m, r->a[6], 0u);                   /* 0x0BB006 clr.l (a6) */
    r->a[7] += 4u;                          /* 0x0BB008 rts */
    return 0;
}
