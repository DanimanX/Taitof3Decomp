/* ROM 0x0587F4: indirect ROM table lookup via 0x13A22E[D0.w] byte -> 0x13A2AE[idx] long into D0. */
#include "pb_auto.h"

int Pb_0587F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    int16_t idx = (int16_t)(uint16_t)r->d[0];
    uint32_t ptr;
    uint8_t b;

    r->a[7] = sp - 4u;                                  /* 0x0587F4 movem.l a0, -(a7) */
    wr32(m, r->a[7], r->a[0]);

    ptr = rd32(m, (uint32_t)(0x0013A22Eu + (int32_t)idx * 4)); /* 0x0587F8..0x0587FE */
    b = rd8(m, ptr);                                    /* 0x058802..0x058804 move.b (a0), d0 ; andi.w #$ff, d0 */
    r->d[0] = rd32(m, 0x0013A2AEu + (uint32_t)b * 4u);  /* 0x058808..0x05880E */

    r->a[0] = rd32(m, r->a[7]);                         /* 0x058812 movem.l (a7)+, a0 */
    r->a[7] = sp + 4u;                                  /* 0x058816 rts */
    return 0;
}
