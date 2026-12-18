/* ROM 0x06FC8A: subtract 0x40 from D0.b (cosine shift) and fall through to sine lookup 0x06FC8E. */
#include "kk_auto.h"

int Kk_06FC8A(const f3mem_t *m, f3regs_t *r)
{
    uint8_t d0b = (uint8_t)((r->d[0] & 0xFFu) - 0x40u);            /* 0x06FC8A subi.b #$40,d0 */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    return Kk_06FC8E(m, r);                                        /* fall through to 0x06FC8E */
}
