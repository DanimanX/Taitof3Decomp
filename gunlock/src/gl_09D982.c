/* ROM 0x09D982: initialize sprite ID 0xA6 and initial Z/Y offset from
 * A4+0x11, set handler to 0x09D9A2, and fall through into Gl_09D9A2. */
#include "gl_auto.h"

int Gl_09D982(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int16_t d0s = 0x00E0;                                      /* 0x09D988 move.w #$e0,d0 */
    int16_t d1s = (int16_t)(rd16(m, a4 + 0x11u) + 0x0100u);    /* 0x09D98C..09D990 */
    uint32_t prod = (uint32_t)((int32_t)d0s * (int32_t)d1s);   /* 0x09D994 muls.w d1,d0 */

    wr16(m, a4 + 0x46u, 0x00A6u);                              /* 0x09D982 move.w #$a6,$46(a4) */
    r->d[0] = prod;
    r->d[1] = set_word(r->d[1], (uint16_t)d1s);
    wr32(m, a4 + 0x0Cu, prod);                                 /* 0x09D996 move.l d0,$c(a4) */
    wr32(m, a4 + 0x04u, 0x0009D9A2u);                          /* 0x09D99A move.l #$9d9a2,$4(a4) */
    return Gl_09D9A2(m, r);
}
