/* ROM 0x015B3E: resolve a floor crossing and apply the horizontal screen-edge correction.
 * Fix: both in-file callees write their own movem.l d4-d7/a0,-(a7) frame
 * (20 bytes, SP-20..SP-1) and pop it before the rts. */
#include "bb_auto.h"

/* ROM 0x0162A6: record screen-edge collisions on the horizontal axis. */
static int screen_edges_x(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6], box = r->a[4]; /* 0x0162A6 movem */
    uint32_t sp = r->a[7];
    uint32_t position = rd32(m, object + 6u);
    uint32_t previous = rd32(m, object + 0x1Au);
    uint32_t delta = position - previous; /* 0x0162AA-0x0162BA */

    r->a[7] = sp - 20u; /* 0x0162A6 movem.l d4-d7/a0,-(a7) */
    wr32(m, r->a[7] +  0u, r->d[4]);
    wr32(m, r->a[7] +  4u, r->d[5]);
    wr32(m, r->a[7] +  8u, r->d[6]);
    wr32(m, r->a[7] + 12u, r->d[7]);
    wr32(m, r->a[7] + 16u, r->a[0]);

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

    r->a[7] = sp; /* 0x0162BC-0x0162C0, 0x0162F6-0x0162FA movem.l (a7)+,d4-d7/a0 */
    r->a[7] += 4u; /* the rts */
    return 0;
}

/* ROM 0x015B56: detect a solid tile in the row crossed by the bottom of the box. */
static void check_floor(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6], box = r->a[4]; /* 0x015B56 movem */
    uint32_t sp = r->a[7];
    uint16_t bottom = rd16(m, box + 6u);

    r->a[7] = sp - 20u; /* 0x015B56 movem.l d4-d7/a0,-(a7) */
    wr32(m, r->a[7] +  0u, r->d[4]);
    wr32(m, r->a[7] +  4u, r->d[5]);
    wr32(m, r->a[7] +  8u, r->d[6]);
    wr32(m, r->a[7] + 12u, r->d[7]);
    wr32(m, r->a[7] + 16u, r->a[0]);

    int row = (int16_t)(rd16(m, object + 0xAu) + 3u + bottom) >> 3; /* 0x015B5A-0x015B64 */
    int old_row = (int16_t)(rd16(m, object + 0x1Eu) + 2u + bottom) >> 3; /* 0x015B66-0x015B70 */
    if (row == old_row || row < 4 || row >= 28) /* 0x015B72-0x015B80 */
        goto done;

    uint16_t x = rd16(m, object + 6u);
    int first = (int16_t)(x + rd16(m, box)) >> 3; /* 0x015B82-0x015B88 */
    if (first < 2) /* 0x015B8A-0x015B90 */
        first = 2;
    int last = (int16_t)(x + rd16(m, box + 2u)) >> 3; /* 0x015B94-0x015B9C */
    if (last >= 38) /* 0x015B9E-0x015BA4 */
        last = 37;
    if (last < first) /* 0x015BA8-0x015BAA */
        goto done;
    uint32_t cell = r->a[5] - 0xB22u + (uint32_t)(row * 36 + first); /* 0x015BAC-0x015BB4 */
    for (int col = first; col <= last; ++col, ++cell) { /* 0x015BBA-0x015BC4 */
        if (rd8(m, cell) == 0) {
            wr16(m, object + 0xAu, (uint16_t)(row * 8 - 3 - bottom)); /* 0x015BC6-0x015BCE */
            wr8(m, object + 2u, rd8(m, object + 2u) | 0x02u); /* 0x015BD2 */
            wr8(m, object + 1u, rd8(m, object + 1u) | 0x01u); /* 0x015BD8 */
            break;
        }
    }
done:
    r->a[7] = sp; /* 0x015BDE movem.l (a7)+,d4-d7/a0 */
    r->a[7] += 4u; /* 0x015BE2 rts */
}

int Bb_015B3E(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x015B42u); /* 0x015B3E */
    check_floor(m, r);
    push_long(m, r, 0x015B46u); /* 0x015B42 */
    screen_edges_x(m, r);
    if (rd8(m, r->a[6] + 1u) & 0x02u) /* 0x015B46-0x015B4C */
        wr16(m, r->a[6] + 6u, rd16(m, r->a[5] + 0x210u)); /* 0x015B4E */
    r->a[7] += 4u; /* 0x015B54 */
    return 0;
}
