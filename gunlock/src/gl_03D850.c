/* ROM 0x03D850: call the 0x02941E sprite-request helper with D0 = 0x40 and
 * A0 = 0x03D9B4 (the descriptor table just after this thunk):
 *
 *   03D850  move.w #$40, d0
 *   03D854  lea.l  $15e(pc), a0        ; 0x03D856 + 0x15e = 0x03D9B4
 *   03D858  jsr    $2941e.l
 *   03D85E  rts
 */
#include "gl_auto.h"

int Gl_03D850(const f3mem_t *m, f3regs_t *r)
{
    /* 0x03D850 move.w #$40, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0040u;
    /* 0x03D854 lea.l $3d9b4(pc), a0 */
    r->a[0] = 0x0003D9B4u;
    /* 0x03D858 jsr $2941e.l */
    push_long(m, r, 0x0003D85Eu);
    Gl_02941E(m, r);
    /* 0x03D85E rts */
    r->a[7] += 4u;
    return 0;
}
