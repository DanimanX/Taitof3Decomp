/* ROM 0x0CD1B0: initialize object state at A4, call 0x001338, rotate D0, and set more state at A4+8 and A4+10 */
#include "ea_auto.h"

int Ea_0CD1B0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr8(m, a4, 1u);                                  /* 0x0CD1B0 st.b (a4) */
    wr32(m, a4 + 4u, 0x000CD4CAu);                   /* 0x0CD1B2 move.l #$cd4ca, $4(a4) */
    push_long(m, r, 0x0CD1C0u);                      /* 0x0CD1BA jsr $1338.l */
    Ea_001338(m, r);
    
    uint16_t d0w = (uint16_t)r->d[0];
    d0w = (d0w >> 8u) | (d0w << 8u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;         /* 0x0CD1C0 ror.w #$8, d0 */
    
    wr16(m, a4 + 8u, d0w);                           /* 0x0CD1C2 move.w d0, $8(a4) */
    wr16(m, a4 + 10u, 0x3A00u);                      /* 0x0CD1C6 move.w #$3a00, $a(a4) */
    r->a[7] = r->a[7] + 4u;                          /* 0x0CD1CC rts */
    return 0;
}
