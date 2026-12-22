/* ROM 0x01B95E: fighter code, one entry per move (A2+0x58 = move number, reached with jmp through a word table); table
 * 0x01B8C6: 0x01B95E (move 3). */
#include "kk_auto.h"

int Kk_01B95E(const f3mem_t *m, f3regs_t *r)
{
    (void)m;

    r->pc = 0x005768u; return 0;                                       /* 0x01B95E jmp $5768.w */
}
