/* ROM 0x0D44F2: probe the map above the enemy and jump in the opposite direction when blocked.
 * Fix: the 0x2160 frame's movem.l d0/a0 save and its restore.
 * Fixed (stack compare): 0x2160 movem.l d0/a0 save (and its restore) was missing
 */
#include "bb_auto.h"

/* ROM 0x002160: return the map cell at row * 36 + column in the caller's stack slot. */
static void read_map_cell(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];

    push_movem(m, r, 0x0101u);                          /* 0x002160 movem.l d0/a0,-(a7) */
    const uint32_t map = rd32(m, sp + 4u);              /* 0x002160-0x002164 */
    const uint16_t row = rd16(m, sp + 10u);             /* 0x002168 */
    const uint16_t index = (uint16_t)(row * 36u + rd16(m, sp + 12u)); /* 0x00216C-0x002170 */
    const uint8_t cell = rd8(m, map + (uint32_t)(int32_t)(int16_t)index); /* 0x002174-0x002178 */

    wr16(m, sp + 8u, cell);                            /* 0x00217C */
    r->a[7] = sp + 4u;                                 /* 0x002180-0x002184 */
}

int Bb_0D44F2(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t object = r->a[6];

    if (rd8(m, object + 1u) & 2u) {                     /* 0x0D44F2-0x0D44F8 */
        const int16_t x = (int16_t)rd16(m, object + 6u);
        if (x >= 0x20 && x <= 0x120) {                 /* 0x0D44FC-0x0D450C */
            const int direction_set = rd8(m, object + 0x66u) != 0u; /* 0x0D4518-0x0D451C */
            const uint16_t column = (uint16_t)(((uint16_t)x >> 3) - (direction_set ? 0u : 4u)); /* 0x0D4510-0x0D4522 */
            const uint16_t row = (uint16_t)((rd16(m, object + 0x0Au) >> 3) - 6u); /* 0x0D4524-0x0D452A */

            r->d[0] = (r->d[0] & 0xFFFF0000u) | column;
            r->d[1] = (r->d[1] & 0xFFFF0000u) | row;
            r->a[7] -= 10u;                           /* 0x0D452C-0x0D4534 */
            wr32(m, r->a[7], r->a[5] - 0xAD8u);
            wr16(m, r->a[7] + 4u, 0u);
            wr16(m, r->a[7] + 6u, row);
            wr16(m, r->a[7] + 8u, column);
            push_long(m, r, 0x0D453Eu);               /* 0x0D4538 */
            read_map_cell(m, r);
            const uint16_t cell = rd16(m, r->a[7] + 4u); /* 0x0D453E */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | cell;
            r->a[7] += 10u;                           /* 0x0D4542 */
            if (cell != 0u) {                         /* 0x0D4546-0x0D454E */
                const uint8_t flags = rd8(m, object);
                const uint8_t sprite = rd8(m, object + 3u);
                wr8(m, object + 0x66u, direction_set ? 0u : 1u); /* 0x0D4550 / 0x0D4570 */
                wr8(m, object + 3u, (uint8_t)((sprite & ~1u) | (direction_set ? 0u : 1u))); /* 0x0D4554 / 0x0D4576 */
                wr8(m, object, (uint8_t)((flags & ~2u) | (direction_set ? 0u : 2u))); /* 0x0D455A / 0x0D457C */
                r->a[7] -= 6u;                       /* 0x0D455E-0x0D4560 / 0x0D4580-0x0D4582 */
                wr32(m, r->a[7] + 2u, object);
                wr16(m, r->a[7], direction_set ? 1u : 0xFFFFu);
                push_long(m, r, direction_set ? 0x0D456Au : 0x0D458Cu); /* 0x0D4564 / 0x0D4586 */
                if (Bb_01C132(m, r) < 0)
                    return -1;
                r->a[7] += 6u;                       /* 0x0D456A-0x0D456E / 0x0D458C */
            }
        }
    }
    r->a[7] += 4u;                                   /* 0x0D4590 */
    return 0;
}
