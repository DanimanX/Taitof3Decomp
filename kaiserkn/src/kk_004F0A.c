/* ROM 0x004F0A: task-body segment entered after jsr $b56; pop the previous ID, deactivate task ID 0x0011 via Kk_000B56, and continue at 0x004F14. */
#include "kk_auto.h"

int Kk_004F0A(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc != 0x004F0Au) {
        return -1;
    }

    r->a[7] += 2u;                                                 /* 0x004F0A addq.l #$2,a7 */
    push_word(m, r, 0x0011u);                                      /* 0x004F0C move.w #$11,-(a7) */
    push_long(m, r, 0x004F14u);                                    /* 0x004F10 jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) != 0) {
        return -1;                                                 /* yield path in 0x000B56 (no capture reaches it yet, not counted) */
    }
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->pc = 0x004F14u;                                             /* 0x004F14 next segment */
    return 0;
}
