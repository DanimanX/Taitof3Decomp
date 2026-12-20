/* ROM 0x0050F0: drop previous task-ID argument, push 0x2D, and deactivate matching task slots via Kk_000B56. */
#include "kk_auto.h"

int Kk_0050F0(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc != 0x000050F0u) {
        return -1;
    }

    r->a[7] += 2u;                                                 /* 0x0050F0 addq.l #$2,a7 */
    push_word(m, r, 0x002Du);                                      /* 0x0050F2 move.w #$2d,-(a7) */
    push_long(m, r, 0x000050FAu);                                  /* 0x0050F6 jsr $b56.w */
    if (Kk_000B56(m, r) < 0) {
        r->pc = 0x00000A86u;                                       /* 0x000B94 bra.w $a86 */
        return 0;
    }
    r->pc = 0x000050FAu;
    return 0;
}
