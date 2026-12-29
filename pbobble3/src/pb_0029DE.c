/* ROM 0x0029DE: end the current sprite list sentinel and swap the active
 * sprite list tail pointer in A5-0x23F0[bank]. */
#include "pb_auto.h"

int Pb_0029DE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0, a1;
    uint16_t d0;

    r->a[7] = sp - 12u;                                 /* 0x0029DE movem.l d0/a0-a1,-(SP) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    wr32(m, r->a[7] + 8u, r->a[1]);

    a0 = a5 - 0x23F0u;                                  /* 0x0029E2 lea -$23f0(a5),a0 */
    d0 = (uint16_t)(rd16(m, a5 - 0x23F6u) & 0x0004u);   /* 0x0029E6..0x0029EA */
    a0 += (uint32_t)(int32_t)(int16_t)d0;               /* 0x0029EE lea (a0,d0.w),a0 */
    a1 = rd32(m, a0);                                   /* 0x0029F2 movea.l (a0),a1 */
    wr8(m, a1 + 0x0Cu, 0u);                             /* 0x0029F4 clr.b $c(a1) */

    d0 = (uint16_t)(((d0 >> 7) | (d0 << 9)) & 0xFFFFu); /* 0x0029F8 ror.w #7,d0 */
    d0 |= 0x83FFu;                                      /* 0x0029FA ori.w #$83ff,d0 */
    a1 = rd32(m, a5 - 0x23F4u);                         /* 0x0029FE movea.l -$23f4(a5),a1 */
    wr32(m, a0, a1);                                    /* 0x002A02 move.l a1,(a0) */
    wr16(m, a1, 0u);                                    /* 0x002A04 clr.w (a1) */
    wr16(m, a1 + 0x08u, 0u);                            /* 0x002A06 clr.w $8(a1) */
    wr16(m, a1 + 0x0Cu, d0);                            /* 0x002A0A move.w d0,$c(a1) */

    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x002A0E movem.l (SP)+,d0/a0-a1 */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;                                  /* 0x002A12 rts */
    return 0;
}
