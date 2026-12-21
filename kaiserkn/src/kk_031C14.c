/* ROM 0x031C14: request fighter action 0x3D, then clear the action selector
 * when the wait returns and rejoin the CPU fighter loop. */
#include "kk_auto.h"

int Kk_031C14(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x031C14u:
        r->d[0] = set_word(r->d[0], 0x003Du);   /* 0x031C14 move.w #$3d,d0 */
        push_long(m, r, 0x031C1Eu);             /* 0x031C18 jsr $2a96a.l */
        r->pc = 0x02A96Au;
        return Kk_02A96A(m, r);

    case 0x031C1Eu:
        wr16(m, r->a[2] + 0x138u, 0u);         /* 0x031C1E clr.w $138(a2) */
        r->pc = 0x030FBCu;                     /* 0x031C22 bra.w $30fbc */
        return 0;

    default:
        return -1;
    }
}
