/* ROM 0x000BF0: boot/attract-task step — pop the one-word Line-A argument and
 * start the stage-transition repaint 0x0A4004, then clear A5-0x3267 and jump
 * to the 0x000FB4 boot loop.
 *
 *   000BF0 548F            addq.l #2,a7
 *   000BF2 4EB9 000A4004   jsr $0a4004.l
 *   000BF8 422D CD99       clr.b -$3267(a5)
 *   000BFC 6000 03B6       bra.w $0FB4
 *
 * 0x0A4004 itself ends inside 0x0064FA -> 0x00CE12, which suspends the task
 * at the 0x00CE3A Line-A $A010 yield, so the capture's post state is taken
 * there and the clr.b/bra.w tail (and the 0x0FB4 loop) carry no capture.
 *
 * Capture: F3_INJECT=000BF0 F3_INJECT_AT=01B6E0 F3_EXIT=00CE3A F3_EXITPC=1
 * F3_INJECT_ABORT=1 F3_NOIRQ=1, state P_play2500: 5/5 pairs (the repaint
 * rewrites text/playfield RAM and the palette queue). */
#include "bb_auto.h"

int Bb_000BF0(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 2u;                              /* 0x000BF0 addq.l #$2,a7 */
    push_long(m, r, 0x00000BF8u);               /* 0x000BF2 jsr $0a4004.l */
    if (Bb_0A4004(m, r) < 0)
        return -1;
    /* 0x000BF8 clr.b -$3267(a5) ; 0x000BFC bra.w $0fb4: no capture reaches
     * them (the $A010 yield inside 0x00CE12 suspends the task first). */
    return 0;
}
