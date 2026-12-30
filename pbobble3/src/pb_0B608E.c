/* ROM 0x0B608E: in 2P/VS modes (0x41F76C == 2 or 3), scan P1 (0x413610) and P2 (0x4148D0) grids via column-order table 0x0B619E to mark active flagged cells (bit 2 of +1) or clear dead ones. */
#include "pb_auto.h"

static void scan_grid(const f3mem_t *m, f3regs_t *r, uint32_t grid_base,
                      uint32_t idx_addr)
{
    for (;;) {
        uint8_t idx = rd8(m, idx_addr);
        if (idx >= 0x87u) {
            wr8(m, idx_addr, 0x87u);
            break;
        }
        uint32_t d0 = idx;
        uint8_t slot = rd8(m, 0x000B619Eu + d0);
        uint32_t d1 = (uint16_t)((uint16_t)slot << 4);
        uint32_t a0 = grid_base + (uint32_t)(int32_t)(int16_t)d1;
        r->d[0] = d0;
        r->d[1] = d1;
        r->a[0] = a0;
        r->a[1] = 0x000B619Eu;

        uint8_t b0 = rd8(m, a0);
        uint8_t b5 = rd8(m, a0 + 5u);
        uint8_t b2 = rd8(m, a0 + 2u);
        if ((b0 & 0x80u) != 0u && b5 != 0u && b2 != 0u && b2 != 0xFFu) {
            uint8_t b1 = rd8(m, a0 + 1u);
            if ((b1 & 0x02u) != 0u) {
                wr8(m, a0 + 1u, (uint8_t)(b1 | 0x04u));
                break;
            }
        } else {
            uint8_t b1 = rd8(m, a0 + 1u);
            b1 &= (uint8_t)~0x04u;
            b1 &= (uint8_t)~0x02u;
            wr8(m, a0 + 1u, b1);
        }
        wr8(m, idx_addr, (uint8_t)(idx + 1u));
    }
    wr8(m, idx_addr, (uint8_t)(rd8(m, idx_addr) + 1u));
}

int Pb_0B608E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t mode = rd16(m, 0x0041F76Cu);               /* 0x0B608E..0x0B60A0 */

    if (mode != 3u && mode != 2u) {
        r->a[7] += 4u;                                  /* 0x0B619C rts */
        return 0;
    }

    scan_grid(m, r, 0x00413610u, 0x0041F86Cu);          /* 0x0B60A4..0x0B611E */
    scan_grid(m, r, 0x004148D0u, 0x0041F86Du);          /* 0x0B6120..0x0B619A */
    r->a[7] += 4u;                                      /* 0x0B619C rts */
    return 0;
}
