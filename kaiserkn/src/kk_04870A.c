/* ROM 0x04870A: set up the stage object A2 of the handler 0x048728 (stage lists 0x08222E, 0x082236), then the common set up 0x04837E */
#include "kk_auto.h"

/* go on at another ROM address (branch out of this piece, or a jsr whose return address is already pushed) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_04870A(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[2] - 0xCu, 0x00048728u);                               /* 0x04870A move.l #$48728, -$c(a2) */
    wr16(m, r->a[2] - 4u, 4u);                                          /* 0x048712 move.w #$4, -$4(a2) */
    wr8(m, r->a[2] + 1u, 3u);                                           /* 0x048718 move.b #$3, $1(a2) */
    wr8(m, r->a[2], 0u);                                                /* 0x04871E clr.b (a2) */
    wr16(m, r->a[2] + 2u, 0u);                                          /* 0x048720 clr.w $2(a2) */
    return leave(r, 0x0004837Eu);                                       /* 0x048724 bra.w $4837e */
}
