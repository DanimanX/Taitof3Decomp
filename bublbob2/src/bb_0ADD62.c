/* ROM 0x0ADD62: set the selected player's field at +0x66 and set the corresponding flag. */
#include "bb_auto.h"

int Bb_0ADD62(const f3mem_t *m, f3regs_t *r)
{
    uint32_t player = (uint32_t)(int32_t)(int16_t)r->d[0];
    r->a[0] = rd32(m, 0x000AC7C0u + player * 4u); /* 0x0ADD62 */
    wr16(m, r->a[0] + 0x66u, 4u);             /* 0x0ADD68 */
    /* 0x0ADD6E bra to 0x0ADDAC */
    wr8(m, r->a[5] + 0x6CB8u + player, 1u);   /* 0x0ADDAC */
    r->a[7] += 4u;                             /* 0x0ADDB4 rts */
    return 0;
}
