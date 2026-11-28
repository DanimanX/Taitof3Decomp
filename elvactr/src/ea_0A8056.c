/* ROM 0x0A8056: toggle bit 0 of the byte at A4+0x00AD */
#include "ea_auto.h"

int Ea_0A8056(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x0A8056 bchg.b #$0, $ad(a4) */
    wr8(m, a4 + 0x00ADu, rd8(m, a4 + 0x00ADu) ^ 1);

    /* 0x0A805C rts */
    r->a[7] = r->a[7] + 4u;
    return 0;
}
