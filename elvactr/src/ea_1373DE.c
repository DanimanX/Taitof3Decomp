/* ROM 0x1373DE: initialize and draw the mission transition screen. */
#include "ea_auto.h"

/* 0x1381A6: write one backwards-growing sprite queue record. */
static uint32_t write_sprite(const f3mem_t *m, uint32_t p, uint32_t tile,
                             uint16_t x, uint16_t y, uint16_t color,
                             uint16_t zoom, uint16_t flags)
{
    wr16(m, p -= 2u, 0);
    wr16(m, p -= 2u, 0);
    wr16(m, p -= 2u, color);
    wr16(m, p -= 2u, y);
    wr16(m, p -= 2u, x);
    wr16(m, p -= 2u, zoom);
    wr16(m, p -= 2u, flags);
    wr32(m, p -= 4u, tile);
    return p;
}

/* 0x12C348: render a string using the ROM font and justification tables. */
static void render_text(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->a[6]);
    uint32_t frame = r->a[6] = r->a[7];
    push_movem(m, r, 0x0FFFu);
    uint32_t text = rd32(m, frame + 8u);
    uint32_t entry = 0x12C38Au + 8u * (rd16(m, frame + 0x18u) & 15u);
    uint32_t handler = rd32(m, entry);
    if (text && handler) {
        uint32_t font = rd32(m, entry + 4u);
        uint16_t zoom = rd16(m, frame + 0x12u);
        int32_t scale = 256 - (zoom & 0xFFu);
        uint16_t x = rd16(m, frame + 12u);
        if (handler != 0x12C40Au) {                 /* 0x12C48C / 0x12C4BE */
            uint16_t width = 0;
            for (uint32_t p = text; rd8(m, p); ++p) {
                int32_t offset = ((int8_t)rd8(m, p) - 32) * 16;
                width = (uint16_t)(width + rd16(m, font + (uint32_t)offset + 8u));
            }
            x = (uint16_t)(x - (((int16_t)width * scale) >> (handler == 0x12C48Cu ? 9 : 8)));
            wr16(m, frame + 12u, x);
        }

        /* 0x12C40A: draw each glyph and step the 16.16 pen position. */
        push_long(m, r, 0x12C382u);
        uint32_t pen = (uint32_t)x << 16;
        uint16_t y = rd16(m, frame + 14u);
        uint16_t color = rd16(m, frame + 0x10u);
        uint16_t flags = rd16(m, frame + 0x14u);
        unsigned queue = rd16(m, frame + 0x16u) & 7u;
        uint32_t capacity = r->a[5] + 0x1CF0u + 2u * queue;
        uint32_t tail = r->a[5] + 0x1D00u + 4u * queue;
        uint8_t ch;
        while ((ch = rd8(m, text++)) != 0) {
            uint32_t glyph = font + (uint32_t)(((int8_t)ch - 32) * 16);
            uint16_t room = rd16(m, capacity);
            if (room) {
                wr16(m, capacity, (uint16_t)(room - 1u));
                uint16_t gx = (uint16_t)((pen >> 16) + (((int16_t)rd16(m, glyph + 4u) * scale) >> 8));
                wr32(m, tail, write_sprite(m, rd32(m, tail), rd32(m, glyph), gx, y, color, zoom, flags));
            }
            pen += (uint32_t)((int16_t)rd16(m, glyph + 8u) * scale) << 8;
        }
        r->a[7] += 4u;
    }
    /* 0x12C382: saved registers, UNLK, then RTS. */
    for (unsigned reg = 0; reg < 12; ++reg) {
        uint32_t *slot = reg < 8 ? &r->d[reg] : &r->a[reg - 8];
        *slot = rd32(m, r->a[7]);
        r->a[7] += 4u;
    }
    r->a[6] = rd32(m, frame);
    r->a[7] = frame + 8u;
}

/* 0x137F66: queue the two centered mission title strings. */
static void draw_titles(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, r->a[5] + 0x34FEu) == 0) {
        for (unsigned line = 0; line < 2; ++line) {
            push_word(m, r, 1);
            push_word(m, r, 0);
            push_word(m, r, line ? 0 : 0x80);
            push_word(m, r, 0);
            push_word(m, r, 0x1C);
            push_word(m, r, line ? 0x60 : 0x40);
            push_word(m, r, 0xA0);
            push_long(m, r, line ? 0x13889Au : 0x138890u);
            push_long(m, r, line ? 0x137FC4u : 0x137F98u);
            render_text(m, r);
            r->a[7] += 18u;
        }
    }
    r->a[7] += 4u;
}

/* 0x138176: draw the current transition graphic into queue 4. */
static void draw_transition(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    if (!rd16(m, a5 + 0x34FEu)) {                 /* 0x138180 */
        int16_t index = (int16_t)rd16(m, a4 + 0x28u);
        r->a[0] = rd32(m, 0x1381C2u + (uint32_t)(index * 4));
        uint16_t x = (uint16_t)(0x48u - rd16(m, a4 + 8u));
        uint16_t y = (uint16_t)(0xFE48u - rd16(m, a4 + 12u));
        r->d[0] = set_word(r->d[0], x);
        r->d[1] = set_word(r->d[1], y);
        uint16_t room = rd16(m, a5 + 0x1CF8u);
        if (room) {
            r->a[1] = write_sprite(m, rd32(m, a5 + 0x1D10u), r->a[0],
                                   x, y, 0x7C, 0, 0);
            wr16(m, a5 + 0x1CF8u, (uint16_t)(room - 1u));
            wr32(m, a5 + 0x1D10u, r->a[1]);
        }
    }
    r->a[7] += 4u;                                  /* 0x1381C0 */
}

/* 0x1381DE: draw the active players' badges into queue 2. */
static void draw_badges(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    const uint32_t player[] = {a5 - 0x842u, a5 + 0x9Au};
    if (!rd16(m, a5 + 0x34FEu)) {
        for (unsigned i = 0; i < 2; ++i) {          /* 0x1381E8 / 0x13823C */
            if (!(rd8(m, a5 - 0x6105u) & (1u << i)) || (int16_t)rd16(m, player[i]) >= 0)
                continue;
            int16_t badge = (int16_t)rd16(m, player[i] + 0x4Eu);
            int16_t frame = (int16_t)rd16(m, a4 + 0x36u + 10u * i);
            uint32_t table = rd32(m, 0x138292u + (uint32_t)(badge * 4));
            r->a[0] = rd32(m, table + (uint32_t)(frame * 4));
            uint16_t y = (uint16_t)(0xFE48u - rd16(m, a4 + 12u));
            r->d[0] = set_word(r->d[0], y);
            uint16_t room = rd16(m, a5 + 0x1CF4u);
            if (room) {
                r->a[1] = write_sprite(m, rd32(m, a5 + 0x1D08u), r->a[0],
                                       rd16(m, a4 + 0x32u + 10u * i), y,
                                       (uint16_t)(0x40u + 2u * i), 0, 0);
                wr16(m, a5 + 0x1CF4u, (uint16_t)(room - 1u));
                wr32(m, a5 + 0x1D08u, r->a[1]);
            }
        }
    }
    r->a[7] += 4u;
}

/* 0x137368: integrate the two title coordinates and draw the transition. */
static void advance_transition(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    for (unsigned axis = 0; axis < 2; ++axis) {
        uint32_t pos = a4 + 0x14u + 4u * axis;
        r->d[0] = rd32(m, pos + 8u);
        wr32(m, pos, rd32(m, pos) + r->d[0]);
        wr32(m, pos + 8u, r->d[0] - 0x800u);
    }
    push_long(m, r, 0x13738Cu);
    draw_titles(m, r);
    push_long(m, r, 0x137390u);
    Ea_13807A(m, r);
    push_long(m, r, 0x137394u);                     /* 0x13836A: advance animation phase. */
    wr16(m, a4 + 0x26u, (uint16_t)((rd16(m, a4 + 0x26u) + 1u) & 3u));
    r->a[7] += 4u;
    push_long(m, r, 0x137398u);
    draw_transition(m, r);
    push_long(m, r, 0x13739Cu);
    draw_badges(m, r);
    r->a[7] += 4u;
}

/* 0x0BE034: find an available object and return it in the stack result. */
static void allocate_object(const f3mem_t *m, f3regs_t *r)
{
    push_movem(m, r, 0x0307u);
    uint16_t cursor = rd16(m, 0x41B81Au);
    uint32_t object = 0;
    for (unsigned i = 0; i < 64; ++i) {             /* 0x0BE046 */
        cursor = (uint16_t)((cursor + 1u) & 63u);
        uint32_t slot = 0x41B920u + 128u * cursor;
        if ((int32_t)rd32(m, slot) <= 0) {
            object = slot;
            wr16(m, 0x41B81Au, cursor);
            uint16_t count = (uint16_t)(rd16(m, 0x41B818u) + 1u);
            wr16(m, 0x41B818u, count);
            wr32(m, object + 0x24u, 0);
            wr32(m, 0x41B81Cu + (uint32_t)((int16_t)count * 4), object);
            break;
        }
    }
    wr32(m, r->a[7] + 24u, object);                /* 0x0BE05A / 0x0BE086 */
    r->a[7] += 24u;
}

/* 0x138636: allocate and initialize the transition's next object. */
static int spawn_transition(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 4u;
    push_long(m, r, 0x13863Eu);
    allocate_object(m, r);
    uint32_t object = r->a[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    if (!object)
        return -1;                                 /* 0x138644: yield to scheduler and retry. */
    wr32(m, r->a[5] + 0x3722u, object);
    uint32_t descriptor = r->a[0] = 0x138676u;
    uint32_t callbacks = rd32(m, descriptor);
    wr32(m, object + 0x44u, callbacks);
    wr16(m, object + 0x0Cu, rd16(m, descriptor + 4u));
    wr16(m, object + 0x10u, rd16(m, descriptor + 6u));
    wr16(m, object + 0x0Eu, 0);
    wr16(m, object + 0x12u, 0);
    wr16(m, object + 0x4Cu, rd16(m, descriptor + 8u));
    wr32(m, object, rd32(m, callbacks));
    r->a[7] += 4u;
    return 0;
}

/* 0x001700: release the current task's participation in the marked slots. */
static void release_tasks(const f3mem_t *m, f3regs_t *r, uint32_t mask, uint32_t ret)
{
    push_long(m, r, mask);
    push_word(m, r, 0x00A8u);                      /* Format-0 trap #10 frame. */
    push_long(m, r, ret);
    push_word(m, r, r->sr);
    push_movem(m, r, 0x1007u);
    uint32_t a5 = r->a[5];
    uint16_t task = rd16(m, a5 - 0x7D0Eu);
    if (task <= 15u) {
        uint32_t slots = a5 - 0x7D00u;
        mask &= ~(1u << task);
        for (unsigned i = 0; mask; ++i, mask >>= 1) {
            if (!(mask & 1u))
                continue;
            uint32_t slot = slots + 4u * i;
            uint32_t state = rd32(m, slot);
            if (!(state & 0x40000000u) || !(state & (1u << task)))
                continue;
            state &= ~(1u << task);
            if (!(state & 0xFFFFu)) {
                if (state & 0x20000000u)
                    wr32(m, slot + 0x40u, 0);
                state = (uint32_t)task << 16;
            }
            wr32(m, slot, state);
        }
    }
    r->a[7] += 28u;                                 /* 0x00174C: restore, RTE, discard mask. */
}

int Ea_1373DE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    const uint32_t starts[] = {0x626030u, 0x62B030u, 0x62B430u, 0x62B630u};
    const uint16_t tiles[] = {0xFDu, 0x3002u, 0x3008u, 0x300Bu};
    /* 0x1373DE / 0x137412 / 0x137446 / 0x13747A: place four background tiles. */
    for (unsigned i = 0; i < 4; ++i) {
        int mirrored = rd16(m, a5 - 0x7EC2u) != 0;
        uint32_t tile = starts[i] + (mirrored ? 0x19Eu : 0);
        r->d[1] = set_word(r->d[1], tiles[i]);
        wr16(m, tile, tiles[i]);
        r->a[0] = tile + (mirrored ? 0 : 2u);
        r->d[0] = set_word(r->d[0], 0xFFFFu);
    }
    wr16(m, a4, 0);                                /* 0x1374AE */
    push_long(m, r, 0x1374B6u);
    draw_titles(m, r);
    push_long(m, r, 0x1374BAu);
    advance_transition(m, r);
    push_long(m, r, 0x1374BEu);
    draw_transition(m, r);
    push_long(m, r, 0x1374C2u);
    int result = spawn_transition(m, r);
    if (result)
        return result;
    release_tasks(m, r, 0x10u, 0x1374CAu);          /* 0x1374C8 */
    release_tasks(m, r, 0x20u, 0x1374D4u);          /* 0x1374D2 */
    r->a[7] += 4u;
    return 0;
}
