/* ROM 0x1710C4: enqueue glyph records for a zero-terminated string. */
#include "ea_auto.h"

static void emit_glyph(const f3mem_t *m, f3regs_t *r, unsigned queue)
{
    /* 0x171140..0x17126E: each handler uses the same record layout. */
    uint32_t count = r->a[5] + 0x1CF0u + 2u * queue;
    uint32_t pointer = r->a[5] + 0x1D00u + 4u * queue;

    if (rd16(m, count) != 0u) {
        uint32_t a3 = rd32(m, pointer);

        a3 -= 2u; wr16(m, a3, 0u);
        a3 -= 2u; wr16(m, a3, 0u);
        a3 -= 2u; wr16(m, a3, (uint16_t)r->d[2]);
        a3 -= 2u; wr16(m, a3, (uint16_t)r->d[1]);
        a3 -= 2u; wr16(m, a3, (uint16_t)r->d[0]);
        a3 -= 2u; wr16(m, a3, 0u);
        a3 -= 2u; wr16(m, a3, 0u);
        a3 -= 4u; wr32(m, a3, rd32(m, r->a[1] + r->d[4]));
        r->a[3] = a3;
        wr16(m, count, (uint16_t)(rd16(m, count) - 1u));
        wr32(m, pointer, a3);
    }
    r->a[7] += 4u;
}

int Ea_1710C4(const f3mem_t *m, f3regs_t *r)
{
    /* 0x1710C4: MOVEM predecrement saves the highest register first. */
    for (unsigned i = 4; i > 0;)
        push_long(m, r, r->a[--i]);
    for (unsigned i = 5; i > 0; --i)
        push_long(m, r, r->d[i]);

    /* 0x1710C8..0x1710F4: read arguments and resolve the queue handler. */
    uint32_t sp = r->a[7];
    for (unsigned i = 6; i > 0;) {
        --i;
        r->d[i] = set_word(r->d[i], rd16(m, sp + 0x32u - 2u * i));
    }
    r->a[0] = rd32(m, sp + 0x34u);
    r->a[1] = 0x171472u;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 5u - r->d[3]));
    r->a[2] = rd32(m, 0x171120u + (uint32_t)((int32_t)(int16_t)r->d[4] * 4));

    /* 0x1710F8..0x171118: advance the position and emit each glyph. */
    while ((r->d[4] = rd8(m, r->a[0]++)) != 0u) {
        r->d[4] *= 6u;
        uint16_t advance = (uint16_t)r->d[5] != 0u
            ? rd16(m, r->a[1] + r->d[4] + 4u) : 5u;
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + advance + r->d[3]));
        push_long(m, r, 0x171118u);
        uint32_t offset = r->a[2] - 0x171140u;
        if (offset > 7u * 0x26u || offset % 0x26u != 0u)
            return -1;
        emit_glyph(m, r, offset / 0x26u);
    }

    /* 0x17111A: restore MOVEM registers and pop the return PC. */
    for (unsigned i = 1; i <= 5; ++i, sp += 4u)
        r->d[i] = rd32(m, sp);
    for (unsigned i = 0; i < 4; ++i, sp += 4u)
        r->a[i] = rd32(m, sp);
    r->a[7] = sp + 4u;
    return 0;
}
