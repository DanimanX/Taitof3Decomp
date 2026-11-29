/* ROM 0x002EAC: shift index right by 1, call 0x311E, shift index left by 1, store back */
#include "ea_auto.h"

int Ea_002EAC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2];
    uint32_t d0 = r->d[0], d1 = r->d[1];

    /* 0x002EAC movem.l {D0 D1 A0 A1 A2},-(SP) */
    r->a[7] = sp - 20u;
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);
    wr32(m, r->a[7] + 8u, a0);
    wr32(m, r->a[7] + 12u, a1);
    wr32(m, r->a[7] + 16u, a2);

    r->a[1] = 0x00C00000u;                        /* 0x002EB0 lea */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)rd16(m, 0x00C00480u); /* 0x002EB6 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | ((uint16_t)r->d[1] >> 1);     /* 0x002EBA */

    /* 0x002EBC bsr.w 0x311E */
    push_long(m, r, 0x002EC0u);
    Ea_00311E(m, r);

    r->d[1] = (r->d[1] & 0xFFFF0000u) | ((uint16_t)r->d[1] << 1);     /* 0x002EC0 add.w */
    wr16(m, 0x00C00480u, (uint16_t)r->d[1]);                           /* 0x002EC2 */

    /* 0x002EC6 movem.l (SP)+,{D0 D1 A0 A1 A2} */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[2] = rd32(m, r->a[7] + 16u);
    r->a[7] = sp + 4u;                              /* the rts pops the caller's PC */
    return 0;
}
