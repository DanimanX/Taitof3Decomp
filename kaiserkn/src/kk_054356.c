/* ROM 0x054356: run the post-match presentation and advance its frame waits. */
#include "kk_auto.h"

static int yield_frame(const f3mem_t *m, f3regs_t *r, uint16_t frames, uint32_t resume)
{
    push_word(m, r, frames);
    push_long(m, r, resume);
    r->pc = 0x000A86u;
    return 0;
}

/* ROM 0x055870: position the presentation graphics and queue the first palette. */
static int begin_presentation(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t base = r->a[5];
    /* 0x055870, 0x055874, 0x055878, 0x05587C */
    r->d[2] = set_word(r->d[2], rd16(m, base + 0x31D0u) - rd16(m, base + 0x616Au));
    r->d[3] = set_word(r->d[3], rd16(m, base + 0x31D4u) - rd16(m, base + 0x616Eu));
    /* 0x055880, 0x055884, 0x055888, 0x05588C */
    wr16(m, base + 0x632Cu, r->d[2]);
    wr16(m, base + 0x633Au, r->d[2]);
    wr16(m, base + 0x6330u, r->d[3]);
    wr16(m, base + 0x633Eu, r->d[3]);
    /* 0x055890, 0x055894 */
    r->a[1] = base + 0x33CCu;
    push_long(m, r, 0x055898u);
    if (Kk_056A52(m, r) < 0)
        return -1;
    /* 0x055898, 0x05589C */
    return yield_frame(m, r, 1u, 0x0558A0u);
}

/* ROM 0x05C3F8: dispatch the curtain animation according to the ROM region. */
/* ROM 0x05C360: update the international curtain and report its completion. */
static int update_curtain(const f3mem_t *m, f3regs_t *r)
{
    /* 0x05C3F8, 0x05C400 */
    const int japanese = rd16(m, 0x1FFFFEu) == 1u;
    const uint32_t curtain = r->a[5] + 0x672Au;
    const unsigned address_regs = japanese ? 4u : 3u;
    const unsigned last_row = japanese ? 10u : 5u;
    const unsigned columns = japanese ? 20u : 40u;
    const unsigned column_step = japanese ? 4u : 2u;
    const uint16_t draw_frame = japanese ? 2u : 4u;
    uint32_t tilemap = 0x61C442u;

    /* 0x05C360 / 0x05C404 */
    for (unsigned i = address_regs; i > 0; --i)
        push_long(m, r, r->a[i - 1]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);

    /* 0x05C364, 0x05C366, 0x05C36A / 0x05C408, 0x05C40A, 0x05C40E */
    if ((int16_t)r->d[0] < 0) {
        /* 0x05C374, 0x05C378, 0x05C37C, 0x05C380, 0x05C384 /
           0x05C418, 0x05C41C, 0x05C420, 0x05C424, 0x05C428 */
        wr16(m, curtain, 0u);
        wr32(m, curtain + 4u, japanese ? 0x05C66Bu : 0x05C67Fu);
    }
    if (japanese) {
        /* 0x05C42C, 0x05C430, 0x05C432, 0x05C434 */
        uint16_t offset = (r->d[0] & 0xFFu) * 4u;
        r->d[0] = set_word(r->d[0], offset);
        tilemap = rd32(m, 0x05C3E8u + offset) + 1u;
    }
    /* 0x05C388, 0x05C38C, 0x05C38E / 0x05C438, 0x05C43C, 0x05C43E */
    int negative = (int32_t)rd32(m, curtain) < 0;
    if (!negative) {
        /* 0x05C390, 0x05C392, 0x05C396 / 0x05C440, 0x05C442, 0x05C446 */
        uint16_t frame = rd16(m, curtain);
        if (frame == draw_frame) {
            /* 0x05C39A..0x05C3BC / 0x05C44A..0x05C46A */
            uint32_t pattern = rd32(m, curtain + 4u);
            for (unsigned row = 0; row <= last_row; ++row) {
                const uint32_t first = tilemap - row * 0x80u;
                for (unsigned col = 0; col < columns; ++col)
                    wr8(m, first - col * column_step, rd8(m, pattern));
            }
            /* 0x05C3C0, 0x05C3C4, 0x05C3C6, 0x05C3C8 /
               0x05C46E, 0x05C472, 0x05C474, 0x05C476 */
            frame = 0;
            negative = rd8(m, ++pattern) == 0;
            if (!negative) {
                /* 0x05C3CC / 0x05C47A */
                wr32(m, curtain + 4u, pattern);
            }
        }
        if (negative) {
            /* 0x05C3DA, 0x05C3E0, 0x05C3E4 / 0x05C488, 0x05C48E, 0x05C492 */
            wr32(m, curtain, 0xFFFFFFFFu);
            r->d[0] = set_word(r->d[0], 0xFFFFu);
        } else {
            /* 0x05C3D0, 0x05C3D2, 0x05C3D6 / 0x05C47E, 0x05C480, 0x05C484 */
            wr16(m, curtain, frame + 1u);
            r->d[0] = set_word(r->d[0], 0u);
        }
    }

    /* 0x05C36E, 0x05C372 / 0x05C412, 0x05C416 */
    r->a[7] += (address_regs + 3u) * 4u;
    return negative;
}

/* ROM 0x05C570: prepare the first tinted palette before yielding. */
static int begin_tint(const f3mem_t *m, f3regs_t *r)
{
    /* 0x05C570, 0x05C574, 0x05C578, 0x05C57C, 0x05C57E */
    push_movem(m, r, 0x1FFFu);
    r->a[0] = 0x05C626u;
    push_long(m, r, r->a[0]);
    r->d[0] = rd32(m, r->a[0]);
    push_long(m, r, 0x05C584u);
    if (Kk_072B96(m, r) < 0)
        return -1;

    /* 0x05C584, 0x05C588, 0x05C58C, 0x05C590, 0x05C594 */
    r->a[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    push_long(m, r, r->a[0]);
    r->a[1] = r->a[5] + 0x6366u;
    r->d[1] = set_word(r->d[1], rd16(m, r->a[5] + 0x6732u) << 5);
    /* 0x05C596, 0x05C59C, 0x05C59E, 0x05C5A2 */
    r->a[0] = 0x0A2000u + (int16_t)r->d[1];
    r->d[1] = set_word(r->d[1], 0x1Fu);
    push_long(m, r, 0x05C5A8u);
    if (Kk_072BBC(m, r) < 0)
        return -1;

    /* 0x05C5A8, 0x05C5AC, 0x05C5B0 */
    r->a[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return yield_frame(m, r, 1u, 0x05C5B4u);
}

/* ROM 0x056324: select the region-specific palette before the tint pass. */
static int select_tint(const f3mem_t *m, f3regs_t *r)
{
    /* 0x056324, 0x056328, 0x05632A, 0x056332, 0x056334 */
    push_long(m, r, r->d[0]);
    uint16_t index = (uint16_t)(r->d[0] * 2u);
    if (rd16(m, 0x1FFFFEu) != 1u)
        ++index;
    r->d[0] = set_word(r->d[0], index);
    /* 0x056336, 0x05633A, 0x05633E, 0x056342 */
    r->d[1] = set_word(r->d[1], rd8(m, 0x05634Eu + (int16_t)index));
    wr16(m, r->a[5] + 0x6732u, r->d[1]);
    push_long(m, r, 0x056348u);
    return begin_tint(m, r);
}

int Kk_054356(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t base = r->a[5];
    switch (r->pc) {
    case 0x054356u:
        /* 0x054356 */
        push_long(m, r, 0x05435Au);
        return begin_presentation(m, r);
    case 0x054362u:
        /* 0x054362, 0x054364, 0x054368 */
        r->a[7] += 2u;
        r->d[0] = set_word(r->d[0], 0xFF03u);
        push_long(m, r, 0x05436Eu);
        update_curtain(m, r);
        break;
    case 0x054384u:
        /* 0x054384, 0x054386 */
        r->a[7] += 2u;
        break;
    default:
        /* Other resume points (no capture reaches them yet). */
        return -1;
    }

    /* 0x05436E, 0x054372, 0x054378 */
    r->d[0] = set_word(r->d[0], 3u);
    push_long(m, r, 0x054378u);
    if (update_curtain(m, r)) {
        /* 0x05438A, 0x05438E, 0x054394, 0x054398 */
        push_long(m, r, 0x05438Eu);
        if (Kk_05539E(m, r) < 0)
            return -1;
        wr16(m, base - 0x7EBCu, 0x78u);
        r->d[0] = set_word(r->d[0], 0u);
        push_long(m, r, 0x05439Cu);
        return select_tint(m, r);
    }

    /* 0x05437C, 0x054380 */
    return yield_frame(m, r, 1u, 0x054384u);
}
