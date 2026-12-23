/* ROM 0x03FFC8: deactivate task ID 0x2A via 0x000B56, then continue at 0x03FFD2. */
#include "kk_auto.h"

int Kk_03FFC8(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0003FFC8u:
        goto L_03FFC8;
    default:
        return -1;
    }

L_03FFC8:
    r->a[7] += 2u;                  /* 0x03FFC8 addq.l #$2, a7 */
    push_word(m, r, 0x002Au);       /* 0x03FFCA move.w #$2a, -(a7) */
    push_long(m, r, 0x0003FFD2u);   /* 0x03FFCE jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->pc = 0x0003FFD2u;            /* fall through to 0x03FFD2 */
    return Kk_03FFD2(m, r);
}
