/* ROM 0x08A664: clear task slot D0.w (or A5-0x03E6 if D0.w < 0) in A5-0x03D6 and clear its active bit in A5-0x03EA. */
#include "pb_auto.h"

int Pb_08A664(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t d0 = (uint16_t)r->d[0];
    uint32_t a0;
    uint32_t d1;

    r->a[7] = sp - 12u;                                 /* 0x08A664 movem.l d0-d1/a0, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);

    a0 = a5 - 0x03D6u;                                  /* 0x08A668 lea.l -$3d6(a5), a0 */
    if ((int16_t)d0 < 0) {                              /* 0x08A66C..0x08A66E tst.w d0 ; bpl.b $8a674 */
        d0 = rd16(m, a5 - 0x03E6u);                     /* 0x08A670 move.w -$3e6(a5), d0 */
    }
    wr32(m, (uint32_t)((int32_t)a0 + (int32_t)(int16_t)d0 * 4), 0u); /* 0x08A674 clr.l (a0, d0.w * 4) */
    d1 = rd32(m, a5 - 0x03EAu);                         /* 0x08A678 move.l -$3ea(a5), d1 */
    d1 &= ~(1u << (d0 & 31u));                          /* 0x08A67C bclr d0, d1 */
    wr32(m, a5 - 0x03EAu, d1);                          /* 0x08A67E move.l d1, -$3ea(a5) */

    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x08A682 movem.l (a7)+, d0-d1/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;                                  /* 0x08A686 rts */
    return 0;
}
