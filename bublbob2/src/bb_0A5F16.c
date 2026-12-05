/* ROM 0x0A5F16: delay-loop continuation — pop the one-word Line-A argument,
 * decrement D6 and, while the dbra counter has not borrowed, push the
 * one-frame delay word and suspend the task through Line-A $A010 (0x0E9716).
 * With D6 = 0 the dbra falls through to the rts 0x0A5F1C instead.
 *
 *   0A5F0E 3F3C 0001  move.w #$1,-(a7)      (loop head)
 *   0A5F12 A010       dc.w $a010
 *   0A5F14 4E71       nop
 *   0A5F16 548F       addq.l #2,a7          (entry)
 *   0A5F18 51C6 FFF4  dbra d6,0x0A5F0E
 *   0A5F1C 4E75       rts
 *
 * The delay word lands at the entry SP (just above the skipped stack window);
 * the capture pokes that word to 0 first so the write is observable. Only the
 * dbra-taken path is captured, the D6 = 0 rts path is not.
 *
 * Capture: F3_INJECT=0A5F16 F3_INJECT_AT=01B6E0 F3_EXIT=0A5F12 F3_EXITPC=1
 * F3_INJECT_ABORT=1 F3_NOIRQ=1 F3_POKE8=41E7F4=00,41E7F5=00
 * F3_INJECT_REGS=D6=00000001, state P_play2500: 4/4 pairs. */
#include "bb_auto.h"

int Bb_0A5F16(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d6;

    r->a[7] += 2u;                              /* 0x0A5F16 addq.l #$2,a7 */
    d6 = (uint16_t)((r->d[6] - 1u) & 0xFFFFu);  /* 0x0A5F18 dbra d6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | d6;
    if (d6 != 0xFFFFu) {
        push_word(m, r, 1u);                    /* 0x0A5F0E move.w #$1,-(a7) */
        /* 0x0A5F12 dc.w $a010: suspend the task for one frame; the capture's
         * post state is taken at this trap. */
        return 0;
    }
    /* 0x0A5F1C rts (D6 = 0 path: no capture reaches it yet, not counted). */
    r->a[7] += 4u;
    return 0;
}
