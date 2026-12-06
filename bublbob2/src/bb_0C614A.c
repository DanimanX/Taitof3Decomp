/* ROM 0x0C614A: advance the projectile across the map and select its drop or expiry state.
 * Stack fix: the ROM computes the row/column in d0, and 0x2160 saves d0, so track
 * d0 (column, then row, then the result) in read_cell. */
#include "bb_auto.h"

/* ROM 0x002160: return the map byte at row * 36 + column in the result word. */
static void map_cell(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    push_movem(m, r, 0x0101u); /* 0x002160 */
    uint32_t base = rd32(m, sp + 4u); /* 0x002164 */
    uint16_t index = (uint16_t)(36u * rd16(m, sp + 10u) + rd16(m, sp + 12u)); /* 0x002168–0x002170 */
    wr16(m, sp + 8u, rd8(m, base + (uint32_t)(int32_t)(int16_t)index)); /* 0x002174–0x00217C */
    r->a[7] = sp + 4u; /* 0x002180–0x002184 */
}

static uint16_t read_cell(const f3mem_t *m, f3regs_t *r, uint16_t row, uint16_t col, uint32_t ret)
{
    r->d[0] = set_word(r->d[0], col); /* 0x0C6182–0x0C618A: d0 = column */
    push_word(m, r, col);
    r->d[0] = set_word(r->d[0], row); /* 0x0C618C–0x0C6194: d0 = row (0x2160 saves d0) */
    push_word(m, r, row);
    push_word(m, r, 0u);
    push_long(m, r, r->a[5] - 0xAD8u);
    push_long(m, r, ret);
    map_cell(m, r);
    uint16_t value = rd16(m, r->a[7] + 4u);
    r->d[0] = set_word(r->d[0], value); /* 0x0C61A4 move.w $4(a7),d0 */
    r->a[7] += 10u;
    return value;
}

static void animate(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    push_long(m, r, r->a[6]);
    push_long(m, r, ret);
    Bb_0431AE(m, r);
    r->a[7] += 4u;
}

int Bb_0C614A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    push_movem(m, r, 0x0103u); /* 0x0C614A */
    uint32_t effect = r->a[6];

    int16_t x = (int16_t)rd16(m, effect + 6u);
    uint32_t velocity = rd32(m, effect + 0x2Cu);
    if ((rd8(m, effect + 1u) & 2u) || x < 0x14 || x >= 0x12C) { /* 0x0C614E–0x0C6164 */
        wr32(m, effect + 0x38u, 0x0C33D0u); /* 0x0C6166 */
        wr16(m, effect + 0x3Eu, 0xFFFFu); /* 0x0C616E */
        wr16(m, effect + 0x3Cu, 0u); /* 0x0C6174 */
        wr32(m, r->a[4], 0x0C6308u); /* 0x0C6178–0x0C617E */
        goto tick;
    }
    uint16_t col = (uint16_t)(((uint16_t)x >> 3) - 2u);
    uint16_t row = (uint16_t)((rd16(m, effect + 0xAu) >> 3) - 2u);
    if (!read_cell(m, r, row, col, 0x0C61A4u) || /* 0x0C6182–0x0C61AE */
        !read_cell(m, r, row, (uint16_t)(col + ((velocity >> 31) ? -1 : 1)), 0x0C61E2u)) { /* 0x0C61B0–0x0C61EC */
        wr32(m, r->a[4], 0x0C6308u); /* 0x0C61EE */
        wr32(m, effect + 0x38u, 0x0C33D0u); /* 0x0C61F4 */
        wr16(m, effect + 0x3Eu, 0xFFFFu); /* 0x0C61FC */
        wr16(m, effect + 0x3Cu, 0u); /* 0x0C6202–0x0C6206 */
        goto tick;
    }

    r->d[0] = velocity; /* 0x0C620A move.l $2c(a6),d0 */
    wr32(m, effect + 6u, rd32(m, effect + 6u) + velocity); /* 0x0C620A–0x0C620E */
    if (rd16(m, effect + 0x10u)) { /* 0x0C6212–0x0C6216 */
        wr8(m, effect + 0x10u, rd8(m, effect + 0x10u) - 2u); /* 0x0C6218 */
        wr8(m, effect + 0x11u, rd8(m, effect + 0x11u) - 2u); /* 0x0C621C */
    }
    if (!rd16(m, effect + 0x10u)) /* 0x0C6220–0x0C6226 */
        wr16(m, effect + 0x18u, 0x6A6Au);
    col = (uint16_t)((rd16(m, effect + 6u) >> 3) - 2u);
    if (read_cell(m, r, row + 1u, col, 0x0C624Eu)) { /* 0x0C622C–0x0C6258 */
        wr8(m, effect + 0x26u, 0u); /* 0x0C625A */
        wr8(m, effect + 0x23u, 0xAu); /* 0x0C625E */
        wr32(m, effect + 0x28u, rd32(m, effect + 0x2Cu)); /* 0x0C6264 */
        wr32(m, r->a[4], 0x0C6282u); /* 0x0C626A */
    }
tick:
    animate(m, r, 0x0C6278u); /* 0x0C6270–0x0C6278 */
    /* 0x0C627C restore saved registers and return. */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;
    return 0;
}
