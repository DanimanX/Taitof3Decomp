/* ROM 0x00DE00: compute (D0 >> 3) - 1 and store the low word to (A1 + 4). */
#include "gl_auto.h"

int Gl_00DE00(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0] >> 3;                     /* 0x00DE00 lsr.l #$3, d0 */
    uint16_t w = (uint16_t)((uint16_t)d0 - 1u);     /* 0x00DE02 subq.w #$1, d0 */

    r->d[0] = set_word(d0, w);
    wr16(m, r->a[1] + 4u, w);                       /* 0x00DE04 move.w d0, $4(a1) */
    r->a[7] += 4u;                                  /* 0x00DE08 rts */
    return 0;
}
