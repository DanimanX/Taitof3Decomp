/* ROM 0x04A434: clear bit D0&31 (or A5-0x45A if D0.w < 0) in bitmask A5-0x45E. */
#include "pb_auto.h"

int Pb_04A434(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t d0 = (uint16_t)r->d[0];
    uint32_t d1;

    r->a[7] = sp - 8u;                                  /* 0x04A434 movem.l d0-d1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);

    if ((d0 & 0x8000u) != 0u) {                         /* 0x04A438..0x04A43A tst.w d0 ; bpl.b $4a440 */
        d0 = rd16(m, a5 - 0x045Au);                     /* 0x04A43C move.w -$45a(a5),d0 */
    }
    d1 = rd32(m, a5 - 0x045Eu);                         /* 0x04A440 move.l -$45e(a5),d1 */
    d1 &= ~(1u << (d0 & 31u));                          /* 0x04A444 bclr d0,d1 */
    wr32(m, a5 - 0x045Eu, d1);                          /* 0x04A446 move.l d1,-$45e(a5) */

    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x04A44A movem.l (a7)+,d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;                                  /* 0x04A44E rts */
    return 0;
}
