/* ROM 0x0A33FE: return D1.w = 0x400 if D0.w == -0x78(A6), else 0x200. */
#include "gl_auto.h"

int Gl_0A33FE(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = set_word(r->d[1], 0x0200u);           /* 0x0A33FE move.w #$200,d1 */
    if ((uint16_t)r->d[0] == rd16(m, r->a[6] - 0x78u)) { /* 0x0A3402 cmp.w -$78(a6),d0 ; 0x0A3406 bne.b $a340c */
        r->d[1] = set_word(r->d[1], 0x0400u);       /* 0x0A3408 move.w #$400,d1 */
    }
    r->a[7] += 4u;                                  /* 0x0A340C rts */
    return 0;
}
