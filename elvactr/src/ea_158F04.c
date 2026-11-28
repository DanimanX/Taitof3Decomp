/* ROM 0x158F04: toggle bit 0 of the byte at A4+0xAD */
#include "ea_auto.h"

int Ea_158F04(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint8_t val = rd8(m, a4 + 0xAD);      /* 0x158F04 bchg.b #$0, $ad(a4) */
    wr8(m, a4 + 0xAD, val ^ 1);           /* 0x158F04 bchg.b #$0, $ad(a4) */
    r->a[7] = sp + 4;                     /* 0x158F0A rts */
    return 0;
}
