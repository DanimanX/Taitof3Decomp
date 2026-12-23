/* ROM 0x05189A: configure menu header text parameters at A5+0x630C..0x6312, call 0x051984 with "[ MENU ]", and tail-jump to 0x0515EE. */
#include "kk_auto.h"

int Kk_05189A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    if (r->pc == 0x0518BCu) goto L_0518BC;                           /* back from the call, which yielded */
    wr16(m, a5 + 0x630Cu, 0x000Au);                                /* 0x05189A move.w #$a, $630c(a5) */
    wr16(m, a5 + 0x630Eu, 0x0002u);                                /* 0x0518A0 move.w #$2, $630e(a5) */
    wr16(m, a5 + 0x6310u, 0x0004u);                                /* 0x0518A6 move.w #$4, $6310(a5) */
    wr8(m, a5 + 0x6312u, 0x10u);                                   /* 0x0518AC move.b #$10, $6312(a5) */
    r->a[0] = 0x0005197Au;                                         /* 0x0518B2 lea.l $5197a(pc), a0 */
    push_long(m, r, 0x000518BCu);                                  /* 0x0518B6 jsr $51984.l */
    rc = Kk_051984(m, r);
    if (rc < 0) {
        return rc;
    }
    if (r->pc == 0x000A86u) return 0;                             /* yielded inside the callee: the task goes on there */
L_0518BC:
    return Kk_0515EE(m, r);                                        /* 0x0518BC jmp $515ee.l */
}
