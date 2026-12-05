/* ROM 0x0B5C94: task yield wrapper — pop the one-word Line-A argument already
 * on the stack, push the one-frame delay word and suspend the task through
 * Line-A $A010 (0x0E9716). The capture closes at the trap, so 0x0B5C9E (the
 * resume point, already translated as Bb_0B5C9E) is not part of this entry.
 *
 *   0B5C94 548F       addq.l #2,a7
 *   0B5C96 3F3C 0001  move.w #$1,-(a7)
 *   0B5C9A A010       dc.w $a010
 *   0B5C9C 4E71       nop
 *
 * The only write is the delay word at entry SP (just above the skipped stack
 * window), so the capture pokes those two bytes to 0 first; otherwise the
 * per-frame loop leaves 0x0001 there and an empty function would pass.
 *
 * Capture: F3_INJECT=0B5C94 F3_INJECT_AT=01B6E0 F3_EXIT=0B5C9A F3_EXITPC=1
 * F3_INJECT_ABORT=1 F3_NOIRQ=1 F3_POKE8=41E7F4=00,41E7F5=00, state
 * P_play2500: 4/4 pairs. */
#include "bb_auto.h"

int Bb_0B5C94(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 2u;                              /* 0x0B5C94 addq.l #$2,a7 */
    push_word(m, r, 1u);                        /* 0x0B5C96 move.w #$1,-(a7) */
    /* 0x0B5C9A dc.w $a010: suspend the task for one frame; the capture's post
     * state is taken at this trap. */
    return 0;
}
