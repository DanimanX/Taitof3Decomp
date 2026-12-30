/* ROM 0x08BC16: compute fixed-point reciprocal 0x01000000 / (0x100 - (D0 & 0xFF)) in D0. */
#include "pb_auto.h"

int Pb_08BC16(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d1;

    push_long(m, r, r->d[1]);                       /* 0x08BC16 movem.l d1,-(a7) */
    d1 = 0x0100u - (r->d[0] & 0xFFu);               /* 0x08BC1A..0x08BC24 andi.w #$ff,d0 ; move.l #$100,d1 ; sub.w d0,d1 */
    r->d[0] = 0x01000000u / d1;                     /* 0x08BC26..0x08BC2C move.l #$1000000,d0 ; divu.l d1,d0 */
    r->d[1] = rd32(m, r->a[7]);                     /* 0x08BC30 movem.l (a7)+,d1 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x08BC34 rts */
    return 0;
}
