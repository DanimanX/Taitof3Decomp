/* ROM 0x02CFF2: CPU fighter decision and action handlers. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_02CFF2(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0002CFFCu: goto L_02CFFC;
    default: goto L_02CFF2;
    }

L_02CFF2:
    r->d[0] = set_word(r->d[0], 0x3Du);                                /* 0x02CFF2 move.w #$3d, d0 */
    push_long(m, r, 0x0002CFFCu);                                        /* 0x02CFF6 jsr $2a96a.l */
    return leave(r, 0x0002A96Au);
L_02CFFC:
    return leave(r, 0x0002C068u);                                        /* 0x02CFFC bra.w $2c068 */
}
