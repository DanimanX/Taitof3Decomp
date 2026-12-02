/* ROM 0x00657A: xorshift random number A5-0xAFA (seed 9 when 0):
 * x ^= x << 17; x ^= x >> 15. d0-d2 are saved and restored. */
#include "bb_auto.h"

int Bb_00657A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7], x;

    wr32(m, sp - 12u, r->d[0]); wr32(m, sp - 8u, r->d[1]); wr32(m, sp - 4u, r->d[2]); /* 0x00657A movem.l d0-d2,-(a7) */
    x = rd32(m, a5 - 0x0AFAu);                 /* 0x00657E */
    if (x == 0u)
        x = 9u;                                /* 0x006584 */
    x ^= x << 17;                              /* 0x006586-0x00658C */
    x ^= x >> 15;                              /* 0x00658E-0x006594 */
    wr32(m, a5 - 0x0AFAu, x);                  /* 0x006596 */
    r->a[7] += 4u;                             /* 0x00659A movem.l (a7)+ ; rts */
    return 0;
}
