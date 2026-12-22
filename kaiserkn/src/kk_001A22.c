/* ROM 0x001A22: decode active-low input edge state from bit D3 of D0 (current)
 * and D1 (previous) into *(uint16_t *)A0: 0=held, 1=idle, 2=pressed, 3=released. */
#include "kk_auto.h"

int Kk_001A22(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t bit = r->d[3] & 31u;                    /* btst.l Dn, Dm uses bit mod 32 */
    uint16_t state;

    r->a[7] -= 12u;                                   /* 0x001A22 movem.l d0-d2, -(a7) */
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);
    wr32(m, r->a[7] + 8u, d2);

    state = 0u;                                       /* 0x001A26 clr.w d2 */
    if ((d1 & (1u << bit)) != 0u) {                   /* 0x001A28 btst.l d3, d1 ; 0x001A2A beq.b $1a2e */
        state = (uint16_t)(state + 1u);               /* 0x001A2C addq.w #1, d2 */
    }
    if ((d0 & (1u << bit)) == 0u) {                   /* 0x001A2E btst.l d3, d0 ; 0x001A30 bne.b $1a34 */
        state = (uint16_t)(state + 2u);               /* 0x001A32 addq.w #2, d2 */
    }
    wr16(m, r->a[0], state);                          /* 0x001A34 move.w d2, (a0) */

    r->d[0] = rd32(m, r->a[7] + 0u);                  /* 0x001A36 movem.l (a7)+, d0-d2 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u + 4u;                              /* 0x001A3A rts */
    return 0;
}
