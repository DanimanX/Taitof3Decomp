/* ROM 0x0B6048: clear bits 1 and 2 of byte +1 across active grid slots in P1 (0x413610) and P2 (0x4148D0). */
#include "pb_auto.h"

static void clear_grid_flags(const f3mem_t *m, f3regs_t *r, uint32_t base)
{
    uint32_t a0 = base;
    uint16_t d0w = rd16(m, 0x0041F788u);

    do {
        uint8_t b = rd8(m, a0 + 1u);
        b &= (uint8_t)~0x04u;
        b &= (uint8_t)~0x02u;
        wr8(m, a0 + 1u, b);
        a0 += 0x10u;
    } while (d0w-- != 0u);

    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], d0w);
}

int Pb_0B6048(const f3mem_t *m, f3regs_t *r)
{
    clear_grid_flags(m, r, 0x00413610u);        /* 0x0B6048..0x0B6066 lea.l $413610.l, a0 .. dbra d0, $b6054 */
    clear_grid_flags(m, r, 0x004148D0u);        /* 0x0B606A..0x0B6088 lea.l $4148d0.l, a0 .. dbra d0, $b6076 */
    r->a[7] += 4u;                              /* 0x0B608C rts */
    return 0;
}
