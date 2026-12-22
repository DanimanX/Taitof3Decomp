/* ROM 0x01AD14: fighter code, one entry per move (A2+0x58 = move number, reached with jmp through a word table); table
 * 0x01A0F8: 0x01AD14 (move 2B). */
#include "kk_auto.h"

int Kk_01AD14(const f3mem_t *m, f3regs_t *r)
{
    (void)m;

    r->pc = 0x00609Cu; return 0;                                       /* 0x01AD14 jmp $609c.w */
}
