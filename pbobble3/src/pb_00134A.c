/* ROM 0x00134A: push saved SR from A5-0x250C onto stack and fall through to TRAP #11 handler (0x00134E). */
#include "pb_auto.h"

int Pb_00134A(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, rd16(m, r->a[5] - 0x250Cu)); /* 0x00134A move.w -$250c(a5), -(a7) */
    return Pb_00134E(m, r);                       /* 0x00134E..0x001386 fall-through to TRAP #11 handler */
}
