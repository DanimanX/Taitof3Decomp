/* ROM 0x146026: NOT a routine entry — this is the trailing halfword of the
 * 4-byte record "04 00 61 22" at 0x146024, inside the gfx payload that
 * starts at 0x145B1C (records "04 00 <hi> <lo>" up to 0x1462E4; the real
 * function 0x1462EC starts with 48 E7 FF F8 = movem.l D0-D7/A0-A4,-(A7)).
 * Nothing in the 2 MiB image references 0x146026 (no long 00146026, no
 * bsr/jsr/lea target), and the address never executes in traced play
 * (absent from elvactr/work/exec_pcs.txt).
 *
 * Forced to start there, the 68020 does exactly three bsr.b pushes:
 *
 *   146026  61 22  bsr.b +$22 -> 14604A   (push 146028)
 *   14604A  61 22  bsr.b +$22 -> 14606E   (push 14604C)
 *   14606E  61 23  bsr.b +$23 -> 146093   (push 146070)  <- ODD address
 *   146093        address error at the fetch; there is no rts and nothing
 *                 else runs (the subi.b #$22,D0 lines Ghidra/capstone print
 *                 past 0x146028 are the same records misaligned by 2).
 *
 * bsr writes no flags and touches no register but SP, so every Dn/An keeps
 * its entry value. The capture elvactr/work/ram/fn_146026 (recipe
 * 146026.env: F3_INJECT_ABORT=1, exit PC 0x146093, 3 pairs) matches: SP
 * 0x41B230 -> 0x41B224 and 0x41B22C/0x41B228/0x41B224 hold
 * 00146028/0014604C/00146070. The segment ends at that fault PC.
 *
 * Caveat: the capture is weak. Under SEG=1 the PC and SP columns do reject
 * an empty stub, but the three pushed longs land in the stack window the
 * harness skips, so their values are only checked against the capture image
 * (which holds exactly 00146028/0014604C/00146070), not by the test. Under
 * the default ALLREGS only D0/D1/A0/A1 are compared and a stub passes. So
 * "bit-exact" documents the fetched bytes; there is no routine here. */
#include "ea_auto.h"

int Ea_146026(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00146028u);   /* 0x146026 bsr.b +$22 -> 0x14604A */
    push_long(m, r, 0x0014604Cu);   /* 0x14604A bsr.b +$22 -> 0x14606E */
    push_long(m, r, 0x00146070u);   /* 0x14606E bsr.b +$23 -> 0x146093 */

    /* 0x146093 is odd: the fetch raises an address error before the
     * instruction runs, so the segment ends here with the registers intact. */
    r->pc = 0x00146093u;
    return 0;
}
