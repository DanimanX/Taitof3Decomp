/* ROM 0x0336C0: unused twins of the heads 0x0336B6-0x0336EA: script 0x031F4C to 0x03374C (0x0336C0), script 0x031F58 set twice (0x0336CA, goes on in 0x0336D0), script 0x031F64 to 0x033722 (0x0336DA). No instruction or table refers to this piece: the game never gets there; captured by injecting the PC. */
#include "kk_auto.h"

/* go on at another ROM address (branch out of this piece, or a jsr whose return address is already pushed) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_0336C0(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    switch (r->pc) {
    case 0x0336CAu: goto L_0336CA;
    case 0x0336DAu: goto L_0336DA;
    default: goto L_0336C0;
    }
L_0336C0:
    r->a[0] = 0x00031F4Cu;                                              /* 0x0336C0 lea.l $31f4c.l, a0 */
    return leave(r, 0x03374Cu);                                         /* 0x0336C6 bra.w $3374c */
L_0336CA:
    r->a[0] = 0x00031F58u;                                              /* 0x0336CA lea.l $31f58.l, a0 */
    return leave(r, 0x0336D0u);
L_0336DA:
    r->a[0] = 0x00031F64u;                                              /* 0x0336DA lea.l $31f64.l, a0 */
    return leave(r, 0x033722u);                                         /* 0x0336E0 bra.w $33722 */
}
