/* ROM 0x09E2FA: Reset the particle emitter and start its left or right emission cycle. */
#include "gl_auto.h"

/* ROM 0x03CDCE: Clear each particle slot's state pointer. */
static void clear_particles(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = r->a[4] + 0x80u; /* 0x03CDCE */
    r->d[1] = 7u; /* 0x03CDD2 */
    r->d[0] = 0u; /* 0x03CDD4 */
    do {
        wr32(m, r->a[0], 0u); /* 0x03CDD6 */
        r->a[0] += 0x20u; /* 0x03CDD8 */
        r->d[1] = set_word(r->d[1], r->d[1] - 1u); /* 0x03CDDC */
    } while ((uint16_t)r->d[1] != 0xFFFFu);
    r->a[7] += 4u; /* 0x03CDE0 */
}

/* ROM 0x03CDB8: Translate the eight particle positions by the scroll delta. */
static void scroll_particles(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = r->a[4] + 0x9Cu; /* 0x03CDB8 */
    r->d[1] = 7u; /* 0x03CDBC */
    r->d[0] = rd32(m, r->a[5] - 0x294Cu); /* 0x03CDBE */
    do {
        wr32(m, r->a[0], rd32(m, r->a[0]) + r->d[0]); /* 0x03CDC2 */
        r->a[0] += 0x20u; /* 0x03CDC4 */
        r->d[1] = set_word(r->d[1], r->d[1] - 1u); /* 0x03CDC8 */
    } while ((uint16_t)r->d[1] != 0xFFFFu);
    r->a[7] += 4u; /* 0x03CDCC */
}

int Gl_09E2FA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4], a5 = r->a[5];
    push_long(m, r, 0x09E300u); /* 0x09E2FA */
    clear_particles(m, r);

    int right = rd8(m, obj + 0x40u) != 0; /* 0x09E300 / 0x09E304 */
    wr16(m, obj + 0x60u, 8u); /* 0x09E308 / 0x09E3E6 */
    uint32_t depth = rd32(m, obj + 0x10u);
    wr32(m, obj + 0x10u, right ? depth + 0x100u : depth - 0x100u); /* 0x09E30E / 0x09E3EC */
    if ((rd8(m, obj + 3u) & 1u) != 0) { /* 0x09E316 / 0x09E31C / 0x09E3F4 / 0x09E3FA */
        wr32(m, obj + 4u, right ? 0x09E406u : 0x09E328u); /* 0x09E31E / 0x09E3FC */
        r->a[7] += 4u; /* 0x09E326 / 0x09E404 */
        return 0;
    }

    /* 0x09E328 / 0x09E32C / 0x09E406 / 0x09E40A: the timer was just set to eight. */
    wr16(m, obj + 0x60u, 7u);
    push_long(m, r, right ? 0x09E414u : 0x09E336u); /* 0x09E330 / 0x09E40E */
    scroll_particles(m, r);

    unsigned rotation = rd16(m, obj + 2u) & 31u; /* 0x09E336 / 0x09E33A / 0x09E414 / 0x09E418 */
    uint32_t random = rd32(m, a5 - 0x7F0Au); /* 0x09E33E / 0x09E41C */
    random = (random >> rotation) | (random << ((32u - rotation) & 31u)); /* 0x09E342 / 0x09E420 */
    unsigned mask = right ? 0x3FFFu : 0x1FFFu;
    r->d[0] = (random & mask) - (mask >> 1); /* 0x09E344–0x09E34C / 0x09E422–0x09E42A */
    r->d[1] = (random >> 16) & 0x7FFFu; /* 0x09E352 / 0x09E354 / 0x09E430 / 0x09E432 */
    r->d[0] += rd32(m, obj + 8u); /* 0x09E35A / 0x09E438 */
    r->d[1] += rd32(m, obj + 0xCu); /* 0x09E35E / 0x09E43C */
    r->d[2] = rd32(m, obj + 0x10u); /* 0x09E362 / 0x09E440 */
    r->d[3] = 0u; /* 0x09E366 / 0x09E444 */
    r->d[4] = 0u; /* 0x09E368 / 0x09E446 */
    r->d[5] = right ? 0x400u : 0xFFFFFE00u; /* 0x09E36A / 0x09E448 */
    r->d[6] = right ? 9u : 7u; /* 0x09E370 / 0x09E44E */
    push_long(m, r, right ? 0x09E456u : 0x09E378u); /* 0x09E372 / 0x09E450 */
    if (Gl_03CDFC(m, r) < 0)
        return -1;

    r->d[0] = rd32(m, a5 - 0x294Cu); /* 0x09E378 / 0x09E456 */
    wr32(m, obj + 0xCu, rd32(m, obj + 0xCu) + r->d[0]); /* 0x09E37C / 0x09E45A */
    if (right) {
        r->d[0] = rd32(m, a5 - 0x294Cu); /* 0x09E45E */
        wr32(m, obj + 0xCu, rd32(m, obj + 0xCu) + r->d[0]); /* 0x09E462 */
    }
    wr32(m, obj + 4u, right ? 0x09E470u : 0x09E38Au); /* 0x09E380 / 0x09E466 */
    r->a[7] += 4u; /* 0x09E388 / 0x09E46E */
    return 0;
}
