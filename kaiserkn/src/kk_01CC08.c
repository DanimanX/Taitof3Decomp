/* ROM 0x01CC08: move handler (table 0x08B1xx): clear $1a(a2) and bit 2 of $1(a2), then go on in 0x01CC12 */
#include "kk_auto.h"

/* go on at another ROM address (branch out of this piece, or a jsr whose return address is already pushed) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_01CC08(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[2] + 0x1Au, 0u);                                       /* 0x01CC08 clr.w $1a(a2) */
    wr8(m, r->a[2] + 1u, (uint8_t)(rd8(m, r->a[2] + 1u) & 0xFBu));      /* 0x01CC0C bclr.b #$2, $1(a2) */
    return leave(r, 0x01CC12u);
}
