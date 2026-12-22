/* ROM 0x06A58A: draw layer zero from the table at 65618. Verified by injecting entries and resumes. */
#include "kk_auto.h"

int Kk_06A58A(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00065618u;                                       /* 0x06A58A lea.l $65618.l, a0 */
    r->d[0] = set_word(r->d[0], 0x0000u);                        /* 0x06A590 move.w #$0, d0 */
    push_long(m, r, 0x0006A59Au);                                /* 0x06A594 jsr $65640.l */
    if (Kk_065640(m, r) < 0) return -1;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;           /* 0x06A59A rts  */
}
