/* ROM 0x00506E: task-body segment entered after jsr $b56; pop the previous ID, deactivate task ID 0x0006 via Kk_000B56, and continue at 0x005078. */
#include "kk_auto.h"

int Kk_00506E(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc != 0x00506Eu) {
        return -1;
    }

    r->a[7] += 2u;                                                 /* 0x00506E addq.l #$2,a7 */
    push_word(m, r, 0x0006u);                                      /* 0x005070 move.w #$6,-(a7) */
    push_long(m, r, 0x005078u);                                    /* 0x005074 jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) != 0) {
        return -1;                                                 /* yield path in 0x000B56 (no capture reaches it yet, not counted) */
    }
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->pc = 0x005078u;                                             /* 0x005078 next segment */
    return 0;
}
