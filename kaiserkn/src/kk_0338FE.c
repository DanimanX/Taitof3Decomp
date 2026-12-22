/* ROM 0x0338FE: reload the wait counter A2+0x13A from the difficulty table 0x03390E; goes on in 0x0337C8 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_0338FE(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x13BCu));           /* 0x0338FE move.w $13bc(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));        /* 0x033902 add.w d0, d0 */
    wr16(m, r->a[2] + 0x13Au, rd16(m, 0x03390Eu + (uint32_t)(int16_t)r->d[0])); /* 0x033904 move.w $3390e(pc, d0.w), $13a(a2) */
    return leave(r, 0x0337C8u);                                        /* 0x03390A bra.w $337c8 */
}
