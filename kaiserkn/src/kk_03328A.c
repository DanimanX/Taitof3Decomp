/* ROM 0x03328A: unused CPU test in front of 0x0332A2: outside mode 1 of $1398(a5) / $13a6(a5) and with $60(a2) up to 0x22 go on there, else 0x0332BC. No instruction or table refers to this piece: the game never gets there; captured by injecting the PC. */
#include "kk_auto.h"

/* go on at another ROM address (branch out of this piece, or a jsr whose return address is already pushed) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_03328A(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, r->a[5] + 0x1398u) == 1u) return leave(r, 0x0332BCu);    /* 0x03328A cmpi.b #$1, $1398(a5) ; 0x033290 beq.b $332bc */
    if (rd16(m, r->a[5] + 0x13A6u) == 1u) return leave(r, 0x0332BCu);   /* 0x033292 cmpi.w #$1, $13a6(a5) ; 0x033298 beq.b $332bc */
    if (rd16(m, r->a[2] + 0x60u) > 0x22u) return leave(r, 0x0332BCu);   /* 0x03329A cmpi.w #$22, $60(a2) ; 0x0332A0 bhi.b $332bc */
    return leave(r, 0x0332A2u);
}
