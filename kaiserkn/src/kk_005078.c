/* ROM 0x005078: task-body segment entered after jsr $b56; pop the previous ID, deactivate task ID 0x0007 via Kk_000B56, and continue at 0x005082.
 * ROM 0x005080: Ghidra's separate entry for the operand word ($0B56) of the jsr $b56.w at 0x00507E, mid-instruction inside this routine (covered by this translation).
 */
#include "kk_auto.h"

int Kk_005078(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc != 0x005078u) {
        return -1;
    }

    r->a[7] += 2u;                                                 /* 0x005078 addq.l #$2,a7 */
    push_word(m, r, 0x0007u);                                      /* 0x00507A move.w #$7,-(a7) */
    push_long(m, r, 0x005082u);                                    /* 0x00507E jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) != 0) {
        return -1;                                                 /* yield path in 0x000B56 (no capture reaches it yet, not counted) */
    }
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->pc = 0x005082u;                                             /* 0x005082 next segment */
    return 0;
}
