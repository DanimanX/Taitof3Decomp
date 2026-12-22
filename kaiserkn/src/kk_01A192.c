/* ROM 0x01A192: fighter code, one entry per move (A2+0x58 = move number, reached with jmp through a word table); table
 * 0x01A0F8: 0x01A192 (move 3). */
#include "kk_auto.h"

int Kk_01A192(const f3mem_t *m, f3regs_t *r)
{
    (void)m;

    r->pc = 0x005768u; return 0;                                       /* 0x01A192 jmp $5768.w */
}
