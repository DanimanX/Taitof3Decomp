/* ROM 0x16FEE8: reset the display lists (0x6D96), queue the four initial
 * palette uploads (0x0C58 x4: 0x171270 -> 0x1000/0x1080, 0x170F58 -> 0x0B00,
 * 0x170FD8 -> 0x0B80, 0x20 colours each) and prime the scroll pair
 * A5-0x7F12 = 0x01400000 / A5-0x7F0E = 0.  It then sleeps 30 frames
 * (0x16FF72 push 0x1E ; 0x16FF78 trap #4), which is where the capture stops:
 * the pair is entry -> 16FF78, so this file covers 0x16FEE8..0x16FF78 and
 * stops with the sleep count still pushed and A7 = entry SP - 0x20.  The tail
 * from 0x16FF7C (tile/score redraw and the palette fade loop) is a later
 * frame and is not translated here. */
#include "ea_auto.h"

/* 0x006C66, 0x006CA2, 0x006CDE, 0x006D3A */
static void clear_layer(const f3mem_t *m, f3regs_t *r, unsigned layer)
{
    uint32_t a5 = r->a[5];
    uint32_t frame = r->a[7];
    uint32_t tiles = 0x610000u + layer * 0x2000u;
    uint32_t lines = 0x62A000u + layer * 0x200u;
    uint32_t scroll = a5 - 0x7F12u + layer * 8u;

    push_movem(m, r, layer < 2 ? 0x0303u : 0x0307u);
    for (unsigned i = 0; i < 0x2000u; i += 4u)
        wr32(m, tiles + i, 0);
    for (unsigned i = 0; i < 0x200u; i += 2u)
        wr16(m, lines + i, 0);
    if (layer >= 2) {
        for (unsigned i = 0; i < 0x200u; i += 2u) {
            wr16(m, 0x628000u + layer * 0x200u + i, 0x80u);
            wr16(m, 0x624000u + layer * 0x200u + i, 0);
        }
    }
    wr16(m, scroll, 0);
    wr16(m, scroll + 4u, 0);
    wr16(m, scroll + 0x28u, 0);
    wr16(m, scroll + 0x2Cu, 0);
    r->a[7] = frame + 4u;
}

/* 0x006C0E */
static void clear_text(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t frame = r->a[7];
    push_movem(m, r, 0x0103u);
    for (uint32_t off = 0; off < 0x2000u; off += 4u)
        wr32(m, 0x61C000u + off, 0);
    wr16(m, a5 - 0x7EF2u, 0);
    wr16(m, a5 - 0x7EEEu, 0);
    wr32(m, a5 - 0x7ECAu, 0);
    wr16(m, a5 - 0x7EC6u, 0);
    r->a[7] = frame + 4u;
}

/* 0x006F3A: fill one line table and advance to the next. */
static uint32_t fill_line_table(const f3mem_t *m, f3regs_t *r,
                                uint32_t dst, uint16_t value)
{
    for (unsigned i = 0; i < 0xE8u; ++i, dst += 2u)
        wr16(m, dst, value);
    r->a[7] += 4u;
    return dst + 0x30u;
}

/* 0x006EAE */
static void init_line_tables(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t frame = r->a[7];
    uint16_t start = rd8(m, a5 - 0x7EC2u) == 0 ? 0x30u : 0u;
    uint32_t dst = 0x624000u + start;
    uint32_t src = 0x006F4Au;

    push_movem(m, r, 0x0F0Fu);
    wr16(m, a5 - 0x7EC0u, start);
    for (unsigned bank = 0; bank < 8u; ++bank, dst += 0x800u) {
        for (unsigned i = 0; i < 4u; ++i, src += 2u) {
            push_long(m, r, 0x006ED2u + i * 4u);
            dst = fill_line_table(m, r, dst, rd16(m, src));
        }
    }
    /* 0x006EE6 */
    for (unsigned bank = 0; bank < 8u; ++bank) {
        uint16_t value = (uint16_t)(0x100Fu + bank * 0x400u);
        for (unsigned i = 0; i < 0x100u; ++i)
            wr16(m, 0x620000u + bank * 0x200u + i * 2u, value);
    }
    wr16(m, rd16(m, a5 - 0x7EC2u) == 0 ? 0x626000u : 0x6261FEu, 0x800u);
    r->a[7] = frame + 4u;
}

/* 0x006D96 */
static void reset_layers(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x006D9Au);
    clear_text(m, r);
    for (unsigned layer = 0; layer < 4u; ++layer) {
        push_long(m, r, 0x006D9Eu + layer * 4u);
        clear_layer(m, r, layer);
    }
    push_long(m, r, 0x006DAEu);
    init_line_tables(m, r);
    r->a[7] += 4u;
}

/* 0x000C58 */
static void queue_palette(const f3mem_t *m, f3regs_t *r, uint32_t src,
                          uint16_t index, uint16_t count, uint32_t ret)
{
    uint32_t sp = r->a[7];
    push_long(m, r, count);
    push_long(m, r, index);
    push_long(m, r, src);
    push_long(m, r, ret);
    push_long(m, r, r->a[6]);
    push_movem(m, r, 0x0506u);
    uint16_t used = rd16(m, 0x417240u);
    r->d[0] = UINT32_MAX;
    if ((int16_t)used < 0x30) {
        uint32_t slot = 0x416000u + (int16_t)(used << 3);
        wr16(m, slot, count);
        wr32(m, slot + 2u, src);
        wr16(m, slot + 6u, index);
        wr16(m, 0x417242u, 2u);
        wr16(m, 0x417240u, (uint16_t)(used + 1u));
        r->d[0] = 0;
    }
    r->a[7] = sp;
}

int Ea_16FEE8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    /* 0x16FEE8–0x16FF78 */
    push_movem(m, r, 0x031Fu);
    push_long(m, r, 0x16FEF2u);
    reset_layers(m, r);
    queue_palette(m, r, 0x171270u, 0x1000u, 0x20u, 0x16FF0Au);
    queue_palette(m, r, 0x171270u, 0x1080u, 0x20u, 0x16FF26u);
    queue_palette(m, r, 0x170F58u, 0x0B00u, 0x20u, 0x16FF42u);
    queue_palette(m, r, 0x170FD8u, 0x0B80u, 0x20u, 0x16FF5Eu);
    wr32(m, a5 - 0x7F12u, 0x01400000u);
    wr32(m, a5 - 0x7F0Eu, 0);
    push_long(m, r, 0x1Eu);                       /* 0x16FF72 sleep 30 frames */
    /* 0x16FF78 trap #4 (sleep): the capture dumps its "post" right at this
     * instruction, so the translation stops with the count still pushed and
     * SP at entry-32, exactly what the ROM has there. Everything the task
     * does after it wakes (0x16FF7C onward) is a later frame, not part of
     * this capture. */
    (void)a5;
    return 0;
}
