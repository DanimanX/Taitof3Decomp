/* ROM 0x09D82C: round-intro / message task entry — drop the one-word Line-A
 * argument, clear the frame counter D7, push the one-frame delay word and
 * suspend the task through Line-A $A010 (0x0E9716). The capture closes at the
 * trap, so 0x09D838 (the resume point, already translated as Bb_09D838) is
 * not part of this entry.
 *
 *   09D82C 548F       addq.l #2,a7
 *   09D82E 7E00       moveq #$0,d7
 *   09D830 3F3C 0001  move.w #$1,-(a7)
 *   09D834 A010       dc.w $a010
 *   09D836 4E71       nop
 *
 * The delay word lands at the entry SP (just above the skipped stack window);
 * the capture pokes that word to 0 first so the write is observable.
 *
 * Capture: F3_INJECT=09D82C F3_INJECT_AT=01B6E0 F3_EXIT=09D834 F3_EXITPC=1
 * F3_INJECT_ABORT=1 F3_NOIRQ=1 F3_POKE8=41E7F4=00,41E7F5=00, state
 * P_play2500: 4/4 pairs. */
#include "bb_auto.h"

int Bb_09D82C(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 2u;                              /* 0x09D82C addq.l #$2,a7 */
    r->d[7] = 0u;                               /* 0x09D82E moveq #$0,d7 */
    push_word(m, r, 1u);                        /* 0x09D830 move.w #$1,-(a7) */
    /* 0x09D834 dc.w $a010: suspend the task for one frame; the capture's post
     * state is taken at this trap. */
    return 0;
}
