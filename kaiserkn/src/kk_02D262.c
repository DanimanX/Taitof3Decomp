/* ROM 0x02D262: CPU fighter decision and action handlers. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_02D262(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0002D26Cu: goto L_02D26C;
    default: goto L_02D262;
    }

L_02D262:
    r->d[0] = set_word(r->d[0], 0x17u);                                /* 0x02D262 move.w #$17, d0 */
    push_long(m, r, 0x0002D26Cu);                                        /* 0x02D266 jsr $2a96a.l */
    return leave(r, 0x0002A96Au);
L_02D26C:
    return leave(r, 0x0002C068u);                                        /* 0x02D26C bra.w $2c068 */
}
