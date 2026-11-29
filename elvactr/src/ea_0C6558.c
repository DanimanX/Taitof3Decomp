/* ROM 0x0C6558: copy the word at A4+0x1E (the "second word" of an object
 * record, alongside the sibling routines that copy A4+0x1C) to the global
 * word at A5-0x7F0E = 0x4000F2:
 *
 *   0C6558  move.w $1e(a4),-$7f0e(a5)
 *   0C655E  rts
 *
 * One word write, no register changes; only A7 moves (the rts pops the
 * caller's return address). */
#include "ea_auto.h"

int Ea_0C6558(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t v = rd16(m, a4 + 0x1Eu);               /* 0x0C6558 source */

    wr16(m, a5 - 0x7F0Eu, v);                       /* 0x0C6558 dest 0x4000F2 */
    r->a[7] += 4u;                                  /* 0x0C655E rts */
    return 0;
}
