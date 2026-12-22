/* ROM 0x069FD6: idle one frame at a time. Verified by injecting entries and resumes. */
#include "kk_auto.h"

int Kk_069FD6(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x069FD6u: goto L_069FD6;
    case 0x069FDEu: goto L_069FDE;
    default: return -1;
    }
L_069FD6:
    push_word(m, r, 0x00000001u);                                /* 0x069FD6 move.w #$1, -(a7) */
    push_long(m, r, 0x00069FDEu);                                /* 0x069FDA jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_069FDE:
    r->a[7] += 2u;                                               /* 0x069FDE addq.l #$2, a7 */
    goto L_069FD6;                                               /* 0x069FE0 bra.w $69fd6 */
}
