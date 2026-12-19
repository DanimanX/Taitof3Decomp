/* ROM 0x05415E: clear word at A5-0x1E96, call subroutine at 0x054220, return */
#include "kk_auto.h"

int Kk_05415E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];

    wr16(m, a5 - 0x1E96u, 0u);                    /* 0x05415E clr.w -$1e96(a5) */

    push_long(m, r, 0x054166u);                   /* 0x054162 jsr $54220(pc) */
    Kk_054220(m, r);

    r->a[7] = sp + 4u;                            /* 0x054166 rts */
    return 0;
}
