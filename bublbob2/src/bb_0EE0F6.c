/* ROM 0x0EE0F6: fill both line RAM banks for the resolved descriptor and
 * Fixed: SP - the capture stops at the 0x0EE11A rts, so no +4 for the return address.
 * return through the enclosing routine's saved registers at the end marker. */
#include "bb_auto.h"

int Bb_0EE0F6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7] + 4u;                             /* 0x0EE0F6 */
    uint32_t dst = r->d[0];                                /* 0x0EE0F8 */
    uint32_t step = 2u;                                   /* 0x0EE0FA */
    if (rd16(m, r->a[5] - 0x8000u) != 0)                    /* 0x0EE0FC-0x0EE100 */
        step = (uint32_t)-2;                              /* 0x0EE102 */

    uint16_t tile = (uint16_t)r->d[1];
    for (unsigned i = 0; i < 0xE0u; ++i) {                 /* 0x0EE104/0x0EE110 */
        wr16(m, dst, tile);                               /* 0x0EE108 */
        wr16(m, dst + 0x800u, tile);                        /* 0x0EE10A */
        dst += step;                                      /* 0x0EE10E */
    }
    r->a[0] = dst;
    r->d[0] = rd16(m, r->a[1]);                            /* 0x0EE114 -> 0x0EE0E4-0x0EE0E8 */
    r->a[1] += 2u;
    if (!(r->d[0] & 0x8000u))
        return -1; /* Another descriptor needs Line-A $A038 at 0x0EE0F2. */

    r->d[1] = rd32(m, sp);                                 /* 0x0EE116 */
    r->d[2] = rd32(m, sp + 4u);
    r->a[1] = rd32(m, sp + 8u);
    r->a[7] = sp + 12u;   /* 0x0EE11A: capture stops at the rts, no return-address pop */
    return 0;
}
