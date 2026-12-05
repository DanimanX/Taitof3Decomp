/* ROM 0x0ED52C: "TILT" error entry: run 0x0F4E30, point A0 at the "TILT"
 * string (ROM 0x0ED547, right after "COIN ERROR") and jump to the error-screen
 * loop 0x0ED6B8, which never returns.
 *
 *   0ED52C 4EB9 000F4E30    jsr $f4e30.l
 *   0ED532 41FA 0013        lea.l ($13,pc),a0      (= 0x0ED547 "TILT")
 *   0ED536 4EFA 0180        jmp ($180,pc)          (= 0x0ED6B8)
 *
 * Capture: F3_INJECT=0ED52C F3_INJECT_AT=01B6E0 F3_EXIT=0ED6B8 F3_EXITPC=1
 * F3_INJECT_ABORT=1 F3_NOIRQ=1, state P_play2500: post at 0x0ED6B8. */
#include "bb_auto.h"

int Bb_0ED52C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000ED532u);              /* 0x0ED52C jsr $f4e30.l */
    if (Bb_0F4E30(m, r) < 0)
        return -1;
    r->a[0] = 0x000ED547u;                     /* 0x0ED532 lea.l ($13,pc),a0 */
    r->pc = 0x000ED6B8u;                       /* 0x0ED536 jmp ($180,pc) (post PC) */
    return 0;
}
