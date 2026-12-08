/* ROM 0x0078E2: set up D1=$4400, D2=$4800 and fill the 0x400 bytes at
 * 0x61C54C with the value seeded at A5-0x5D06 via 0x1ED0. */
#include "gl_auto.h"

int Gl_0078E2(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = set_word(r->d[1], 0x4800u);       /* 0x0078E2 move.w #$4800,d1 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[1]); /* 0x0078E6 move.w d1,d2 */
    r->d[1] = set_word(r->d[1], 0x4400u);       /* 0x0078E8 move.w #$4400,d1 */
    r->a[0] = 0x61C54Cu;                        /* 0x0078EC lea $61c54c.l,a0 */
    r->d[0] = rd32(m, r->a[5] - 0x5D06u);       /* 0x0078F2 move.l -$5d06(a5),d0 */
    return Gl_001ED0(m, r);                     /* 0x0078F6 jmp $1ed0.w */
}
