/* ROM 0x0B608E: in 2P/VS modes (0x41F76C == 2 or 3), scan P1 (0x413610) and P2 (0x4148D0) grids via column-order table 0x0B619E to mark active flagged cells (bit 2 of +1) or clear dead ones. */
#include "pb_auto.h"

static void scan_grid(const f3mem_t *m, f3regs_t *r, uint32_t grid_base,
                      uint32_t idx_addr)
{
    for (;;) {
        uint8_t idx = rd8(m, idx_addr);                 /* 0x0B60A4, 0x0B6120 cmpi.b #$87 */
        if (idx >= 0x87u) {                             /* 0x0B60AC, 0x0B6128 bcs.b */
            wr8(m, idx_addr, 0x87u);                    /* 0x0B60AE, 0x0B612A move.b #$87 */
            break;                                      /* 0x0B60B6, 0x0B6132 bra.b */
        }
        uint32_t d0 = idx;                              /* 0x0B60BE, 0x0B60C0, 0x0B613A, 0x0B613C */
        uint8_t slot = rd8(m, 0x000B619Eu + d0);        /* 0x0B60C6..0x0B60CE, 0x0B6142..0x0B614A */
        uint32_t d1 = (uint16_t)((uint16_t)slot << 4);  /* 0x0B60D2, 0x0B614E lsl.w #4, d1 */
        uint32_t a0 = grid_base + (uint32_t)(int32_t)(int16_t)d1; /* 0x0B60B8, 0x0B60D4, 0x0B6134, 0x0B6150 */
        r->d[0] = d0;
        r->d[1] = d1;
        r->a[0] = a0;
        r->a[1] = 0x000B619Eu;

        uint8_t b0 = rd8(m, a0);
        uint8_t b5 = rd8(m, a0 + 5u);
        uint8_t b2 = rd8(m, a0 + 2u);
        if ((b0 & 0x80u) == 0u) {                       /* 0x0B60D6, 0x0B60DA, 0x0B6152, 0x0B6156 */
            goto L_clear;
        }
        if (b5 == 0u) {                                 /* 0x0B60DC, 0x0B60E0, 0x0B6158, 0x0B615C */
            goto L_clear;
        }
        if (b2 == 0u) {                                 /* 0x0B60E2, 0x0B60E8, 0x0B615E, 0x0B6164 */
            goto L_clear;
        }
        if (b2 == 0xFFu) {                              /* 0x0B60EA, 0x0B60F0, 0x0B6166, 0x0B616C */
        L_clear:
            {
                uint8_t b1 = rd8(m, a0 + 1u);
                b1 &= (uint8_t)~0x04u;                  /* 0x0B6102, 0x0B617E bclr.b #2, 1(a0) */
                b1 &= (uint8_t)~0x02u;                  /* 0x0B6108, 0x0B6184 bclr.b #1, 1(a0) */
                wr8(m, a0 + 1u, b1);
            }
        } else {
            uint8_t b1 = rd8(m, a0 + 1u);
            if ((b1 & 0x02u) != 0u) {                   /* 0x0B60F2, 0x0B60F8, 0x0B616E, 0x0B6174 */
                wr8(m, a0 + 1u, (uint8_t)(b1 | 0x04u)); /* 0x0B60FA, 0x0B6176 bset.b #2, 1(a0) */
                break;                                  /* 0x0B6100, 0x0B617C bra.b */
            }
        }
        wr8(m, idx_addr, (uint8_t)(idx + 1u));          /* 0x0B610E, 0x0B618A addi.b #1 */
        continue;                                       /* 0x0B6116, 0x0B6192 bra.b */
    }
    wr8(m, idx_addr, (uint8_t)(rd8(m, idx_addr) + 1u)); /* 0x0B6118, 0x0B6194 addi.b #1 */
}

int Pb_0B608E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t mode = rd16(m, 0x0041F76Cu);

    if (mode != 3u) {                                   /* 0x0B608E, 0x0B6096 */
        if (mode != 2u) {                               /* 0x0B6098, 0x0B60A0 */
            r->a[7] += 4u;                              /* 0x0B619C rts */
            return 0;
        }
    }

    scan_grid(m, r, 0x00413610u, 0x0041F86Cu);          /* P1 grid */
    scan_grid(m, r, 0x004148D0u, 0x0041F86Du);          /* P2 grid */
    r->a[7] += 4u;                                      /* 0x0B619C rts */
    return 0;
}
