/* ROM 0x000364: pop return address into A0 and fall through to Kk_000366 to copy 0x800 longs from ROM 0x0A0000 to GFX RAM 0x61E000. */
#include "kk_auto.h"

int Kk_000364(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = rd32(m, r->a[7]);                                    /* 0x000364 movea.l (a7)+,a0 */
    r->a[7] += 4u;
    return Kk_000366(m, r);                                        /* 0x000366 fallthrough */
}
