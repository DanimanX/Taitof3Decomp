/* ROM 0x015B12: apply horizontal and vertical screen-edge corrections. */
#include "bb_auto.h"

/* ROM 0x0162A6: record screen-edge collisions on the horizontal axis. */
static int screen_edges_x(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6], box = r->a[4]; /* 0x0162A6 movem */

    r->a[7] -= 20u; /* 0x0162A6 movem.l d4-d7/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[4]);
    wr32(m, r->a[7] + 4u, r->d[5]);
    wr32(m, r->a[7] + 8u, r->d[6]);
    wr32(m, r->a[7] + 12u, r->d[7]);
    wr32(m, r->a[7] + 16u, r->a[0]);

    uint32_t position = rd32(m, object + 6u);
    uint32_t previous = rd32(m, object + 0x1Au);
    uint32_t delta = position - previous; /* 0x0162AA-0x0162BA */

    if (delta & 0x80000000u) {
        uint16_t extent = rd16(m, box);
        int tile = (int16_t)((position >> 16) + extent) >> 3;
        int old_tile = (int16_t)((previous >> 16) + extent) >> 3; /* 0x0162FC-0x016306 */
        if (tile != old_tile && tile < 2) { /* 0x016308-0x016312 */
            wr16(m, r->a[5] + 0x210u, (uint16_t)(16u - extent)); /* 0x016314-0x01631A */
            wr8(m, object + 1u, rd8(m, object + 1u) | 0x08u); /* 0x01631E */
            wr8(m, object + 1u, rd8(m, object + 1u) | 0x02u); /* 0x016324 */
        }
    } else if (delta != 0) {
        uint16_t extent = rd16(m, box + 2u);
        int tile = (int16_t)((position >> 16) + extent) >> 3;
        int old_tile = (int16_t)((previous >> 16) + extent) >> 3; /* 0x0162C2-0x0162D0 */
        if (tile != old_tile && tile >= 38) { /* 0x0162D2-0x0162DC */
            wr16(m, r->a[5] + 0x210u, (uint16_t)(0x12Fu - extent)); /* 0x0162DE-0x0162E6 */
            wr8(m, object + 1u, rd8(m, object + 1u) | 0x04u); /* 0x0162EA */
            wr8(m, object + 1u, rd8(m, object + 1u) | 0x02u); /* 0x0162F0 */
        }
    }

    r->a[7] += 20u; /* 0x0162BC-0x0162C0, 0x0162F6-0x0162FA, 0x01632A-0x01632E movem.l (a7)+ */
    r->a[7] += 4u;  /* rts */
    return 0;
}

/* ROM 0x016330: record screen-edge collisions on the vertical axis. */
static int screen_edges_y(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6], box = r->a[4]; /* 0x016330 movem */

    r->a[7] -= 20u; /* 0x016330 movem.l d4-d7/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[4]);
    wr32(m, r->a[7] + 4u, r->d[5]);
    wr32(m, r->a[7] + 8u, r->d[6]);
    wr32(m, r->a[7] + 12u, r->d[7]);
    wr32(m, r->a[7] + 16u, r->a[0]);

    uint32_t position = rd32(m, object + 0xAu);
    uint32_t previous = rd32(m, object + 0x1Eu);
    uint32_t delta = position - previous; /* 0x016334-0x016344 */

    if (delta & 0x80000000u) {
        uint16_t extent = rd16(m, box + 4u);
        int tile = (int16_t)((position >> 16) + extent) >> 3;
        int old_tile = (int16_t)((previous >> 16) + extent) >> 3; /* 0x01638C-0x01639A */
        if (tile != old_tile && tile < 2) { /* 0x01639C-0x0163A6 */
            wr16(m, r->a[5] + 0x212u, (uint16_t)(16u - extent)); /* 0x0163A8-0x0163B0 */
            wr8(m, object + 2u, rd8(m, object + 2u) | 0x01u); /* 0x0163B4 */
            wr8(m, object + 1u, rd8(m, object + 1u) | 0x01u); /* 0x0163BA */
        }
    } else if (delta != 0) {
        uint16_t extent = rd16(m, box + 6u);
        int tile = (int16_t)((position >> 16) + extent + 3u) >> 3;
        int old_tile = (int16_t)((previous >> 16) + extent + 2u) >> 3; /* 0x01634C-0x01635E */
        if (tile != old_tile && tile >= 27) { /* 0x016360-0x01636A */
            wr16(m, r->a[5] + 0x212u, (uint16_t)(0xD4u - extent)); /* 0x01636C-0x016376 */
            wr8(m, object + 2u, rd8(m, object + 2u) | 0x02u); /* 0x01637A */
            wr8(m, object + 1u, rd8(m, object + 1u) | 0x01u); /* 0x016380 */
        }
    }

    r->a[7] += 20u; /* 0x016346-0x01634A, 0x016386-0x01638A, 0x0163C0-0x0163C4 movem.l (a7)+ */
    r->a[7] += 4u;  /* rts */
    return 0;
}

int Bb_015B12(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6], a5 = r->a[5];

    push_long(m, r, 0x015B16u); /* 0x015B12 */
    screen_edges_x(m, r);
    push_long(m, r, 0x015B1Au); /* 0x015B16 */
    screen_edges_y(m, r);
    if (rd8(m, object + 1u) & 0x02u) /* 0x015B1A-0x015B20 */
        wr16(m, object + 6u, rd16(m, a5 + 0x210u)); /* 0x015B22 */
    if (rd8(m, object + 1u) & 0x01u) /* 0x015B28-0x015B2E */
        wr16(m, object + 0xAu, rd16(m, a5 + 0x212u)); /* 0x015B30 */
    r->a[7] += 4u; /* 0x015B36 */
    return 0;
}
