/* ROM 0x0C722C: advance a horizontal effect while the map permits it and select the next animation when it stops. */
#include "bb_auto.h"

/* ROM 0x002160: read the map byte at row * 36 + column into SP+8. */
static void h_002160(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t map = rd32(m, sp + 4u); /* 0x002164 */
    uint16_t index = (uint16_t)(rd16(m, sp + 10u) * 36u + rd16(m, sp + 12u)); /* 0x002168–0x002170 */

    wr32(m, sp - 8u, r->d[0]); /* 0x002160 */
    wr32(m, sp - 4u, r->a[0]);
    wr16(m, sp + 8u, rd8(m, map + (uint32_t)(int32_t)(int16_t)index)); /* 0x002174–0x00217C */
    r->a[7] += 4u; /* 0x002180–0x002184 */
}

static uint16_t probe(const f3mem_t *m, f3regs_t *r, uint32_t effect,
                      unsigned x_offset, uint32_t ret)
{
    uint16_t col = (uint16_t)((rd16(m, effect + 6u) >> 3) - x_offset);
    uint16_t row = (uint16_t)((rd16(m, effect + 0xAu) >> 3) - 2u);

    r->d[0] = set_word(r->d[0], col);
    push_word(m, r, col);
    r->d[0] = set_word(r->d[0], row);
    push_word(m, r, row);
    push_word(m, r, 0u);
    push_long(m, r, r->a[5] - 0xAD8u);
    push_long(m, r, ret);
    h_002160(m, r);
    uint16_t cell = rd16(m, r->a[7] + 4u);
    r->d[0] = set_word(r->d[0], cell);
    r->a[7] += 10u;
    return cell;
}

int Bb_0C722C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t effect = r->a[6], sp = r->a[7];

    push_movem(m, r, 0x0700u); /* 0x0C722C */
    uint32_t velocity = rd32(m, effect + 0x2Cu);
    if (rd8(m, effect + 2u) & 0x80u) { /* 0x0C7230–0x0C7236 */
        wr32(m, r->a[4], 0x0C7354u); /* 0x0C7238 */
        r->a[0] = rd32(m, effect + 0x30u); /* 0x0C723E */
        wr32(m, effect + 0x38u, 0x0C3008u); /* 0x0C7242 */
        wr16(m, effect + 0x3Eu, 0xFFFFu); /* 0x0C724A */
        wr16(m, effect + 0x3Cu, 0u); /* 0x0C7250 */
    } else if (probe(m, r, effect, 2u, 0x0C727Cu) == 0u || /* 0x0C725A–0x0C7286 */
               probe(m, r, effect, (velocity & 0x80000000u) ? 3u : 1u,
                     0x0C72BAu) == 0u) { /* 0x0C7288–0x0C72C4 */
        wr32(m, effect + 0x38u, 0x0C3014u); /* 0x0C72C6 */
        wr16(m, effect + 0x3Eu, 0xFFFFu); /* 0x0C72CE */
        wr16(m, effect + 0x3Cu, 0u); /* 0x0C72D4 */
        wr32(m, r->a[4], 0x0C73A6u); /* 0x0C72DA */
    } else {
        int16_t x = (int16_t)rd16(m, effect + 6u);
        if ((rd8(m, effect + 1u) & 2u) || x > 0x140 || x < 0) { /* 0x0C72E2–0x0C72F6 */
            wr32(m, r->a[4], 0x0C73A6u); /* 0x0C72F8 */
            wr32(m, effect + 0x38u, 0x0C3014u); /* 0x0C72FE */
            wr16(m, effect + 0x3Eu, 0xFFFFu); /* 0x0C7306 */
            wr16(m, effect + 0x3Cu, 0u); /* 0x0C730C */
            wr8(m, effect + 2u, rd8(m, effect + 2u) & ~0x80u); /* 0x0C7312 */
        } else {
            r->d[0] = velocity; /* 0x0C731A */
            wr32(m, effect + 6u, rd32(m, effect + 6u) + velocity); /* 0x0C731E */
        }
    }

    r->a[0] = rd32(m, effect + 0x30u); /* 0x0C7322 */
    if (rd16(m, r->a[0] + 0x3Eu) == 0u) /* 0x0C7326–0x0C732C */
        wr32(m, effect, 0u); /* 0x0C732E */
    velocity = rd32(m, effect + 0x2Cu);
    wr8(m, effect + 3u, (rd8(m, effect + 3u) & ~1u) | (velocity >> 31)); /* 0x0C7330–0x0C733C */
    push_long(m, r, effect); /* 0x0C7342 */
    push_long(m, r, 0x0C734Au); /* 0x0C7344 */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u; /* 0x0C734A */
    r->a[0] = rd32(m, sp - 12u); /* 0x0C734E */
    r->a[1] = rd32(m, sp - 8u);
    r->a[2] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u; /* 0x0C7352 */
    return 0;
}
