/* ROM 0x05696C: call Kk_0027FA with A0=table at 0x0522B6 and D0=0x1C00001F */
/* DATA 0x0522B6-0x0522F5: palette of 32 colors, queued by the jsr $27fa at 0x056976 */
#include "kk_auto.h"

int Kk_05696C(const f3mem_t *m, f3regs_t *r)
{
    /* 0x05696C: lea.l $522b6(pc), a0 — PC is 0x056970 after this instruction */
    r->a[0] = 0x0522B6u;

    /* 0x056970: move.l #$1c00001f, d0 */
    r->d[0] = 0x1C00001Fu;

    /* 0x056976: jsr $27fa.l */
    push_long(m, r, 0x05697Cu);
    Kk_0027FA(m, r);

    /* 0x05697C: rts — return address already popped by callee */
    r->a[7] += 4u;
    return 0;
}
