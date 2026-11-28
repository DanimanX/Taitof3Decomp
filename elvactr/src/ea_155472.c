/* ROM 0x155472: tick the stage marker and clear its row range when it expires. */
#include "ea_auto.h"

static int16_t clamp_row(const f3mem_t *m, uint32_t bounds, int16_t row)
{
    int16_t first = (int16_t)rd16(m, bounds);
    int16_t last = (int16_t)rd16(m, bounds + 2u);
    return row < first ? first : row > last ? last : row;
}

/* 0x1503E6, 0x150E5C: fill the inclusive range in ascending order. */
static void fill_rows(const f3mem_t *m, uint32_t table, int16_t first,
                      int16_t last, uint16_t value)
{
    if (first > last) {
        int16_t swap = first;
        first = last;
        last = swap;
    }
    for (int32_t row = first; row <= last; ++row)
        wr16(m, table + (uint32_t)(row * 2), value);
}

/* 0x1503C6: copy the selected marker into the work-RAM row table. */
static void fill_work_rows(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    push_long(m, r, r->a[6]);
    push_movem(m, r, 0x00F0u);
    r->a[0] = rd32(m, sp + 4u);
    fill_rows(m, r->a[0], (int16_t)rd16(m, sp + 8u),
              (int16_t)rd16(m, sp + 10u), rd16(m, sp + 12u));
    r->a[7] = sp + 4u;
}

/* 0x150DF0: mirror the visible intersection into the hardware row table. */
static void fill_video_rows(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5];
    push_long(m, r, r->a[6]);
    push_movem(m, r, 0x00E0u);
    if (!rd16(m, a5 + 0x1C36u)) {                  /* 0x150E00 */
        uint32_t bounds = 0x150E6Eu;
        r->a[0] = rd32(m, sp + 4u) + (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EC0u);
        int16_t first = (int16_t)rd16(m, sp + 8u);
        int16_t last = (int16_t)rd16(m, sp + 10u);
        r->d[0] = set_word(r->d[0], rd16(m, sp + 12u));
        int16_t end = clamp_row(m, bounds, last);
        int16_t start = clamp_row(m, bounds, first);
        if (start == first || (end == last && first != end))
            fill_rows(m, r->a[0], start, end, r->d[0]);
    }
    r->a[7] = sp + 4u;
}

static void call_fill_rows(const f3mem_t *m, f3regs_t *r, uint32_t table,
                           uint32_t ret, int video)
{
    push_word(m, r, 0xBBBBu);
    push_word(m, r, r->d[2]);
    push_word(m, r, r->d[0]);
    push_long(m, r, table);
    push_long(m, r, ret);
    if (video)
        fill_video_rows(m, r);
    else
        fill_work_rows(m, r);
    r->a[7] += 10u;
}

/* 0x155630, 0x1556F0: erase the marker from the work and video row tables. */
static void erase_marker(const f3mem_t *m, f3regs_t *r, int locked)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t table = a5 + 0x4A68u;
    uint32_t bounds = locked ? 0x1557A6u : 0x1556ECu;
    uint16_t scroll = rd16(m, a5 + 0x1BC6u);
    uint16_t flags = rd16(m, a5 + 0x376Au);
    uint16_t bias = 0;
    for (unsigned i = 0; i < 3u; ++i) {
        if (flags & (2u << i))
            bias += rd16(m, a5 + 0x376Cu + i * 2u);
    }
    r->d[3] = bias;
    r->d[1] = set_word(r->d[1], flags);
    r->d[0] = set_word(r->d[0], clamp_row(m, bounds,
                         (int16_t)(rd16(m, a4 + 0xDAu) - scroll + bias - 2u)));
    r->d[2] = set_word(r->d[2], clamp_row(m, bounds,
                         (int16_t)(rd16(m, a4 + 0xDCu) - scroll + bias + 4u)));
    r->a[0] = table;

    /* 0x1556A6, 0x155766: mark the work rows, then mirror to the video rows. */
    push_movem(m, r, 0x0005u);
    call_fill_rows(m, r, table, locked ? 0x15577Au : 0x1556BAu, 0);
    r->d[0] = rd32(m, r->a[7]);
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    uint32_t cell = table + (uint32_t)(2 * (int16_t)r->d[0]);
    if (rd16(m, cell) == 0xBBBBu)
        call_fill_rows(m, r, 0x626200u, locked ? 0x1557A0u : 0x1556E0u, 1);
    if (!locked)
        wr16(m, a5 + 0x3792u, rd16(m, a5 + 0x3792u) - 1u);
    r->a[7] += 4u;
}

/* 0x15547E, 0x1554FA, 0x15551C: replace the marker script and reset its cursor. */
static void set_script(const f3mem_t *m, f3regs_t *r, uint32_t script)
{
    uint32_t a4 = r->a[4];
    wr32(m, a4 + 0x1Cu, script);
    r->a[0] = a4 + 0x34u;
    wr32(m, a4 + 0x20u, r->a[0]);
    wr16(m, a4 + 0x44u, 0);
}

int Ea_155472(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    if (rd16(m, a5 + 0x3790u)) {                   /* 0x15547A */
        push_long(m, r, 0x15547Eu);
        erase_marker(m, r, 1);
        set_script(m, r, 0x1553A2u);
        wr32(m, a4 + 0xCu, 0x003B96u);
        wr16(m, a4 + 0x44u, 1);
        return Ea_003B96(m, r);
    }

    /* 0x1554A6: remove the marker when its vertical extent has left the screen. */
    uint16_t scroll = rd16(m, a5 + 0x1BC6u);
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0xDCu) - scroll);
    if ((int16_t)r->d[0] < 0)
        goto expired;
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0xDAu) - scroll);
    if ((int16_t)r->d[0] >= 0xE8)
        goto expired;

    /* 0x1554CA: select the next script once the marker timer expires. */
    uint16_t timer = rd16(m, a4 + 0x56u);
    if ((int16_t)timer <= 0) {
        r->a[0] = a5 + 0x4A68u;
        int16_t row = (int16_t)(rd16(m, a4 + 0x4Au) - scroll - 8u);
        r->d[0] = set_word(r->d[0], row);
        if (rd16(m, r->a[0] + (uint32_t)(2 * row)) == 0xBBBBu) {
            wr16(m, a5 + 0x3792u, rd16(m, a5 + 0x3792u) - 1u);
            set_script(m, r, 0x15533Eu);
            return Ea_003AAC(m, r);
        }
        wr32(m, a4 + 0xD6u, 0x1558ECu);
        wr16(m, a4 + 0xD4u, rd16(m, 0x1558ECu));
        set_script(m, r, 0x155316u);
    }
    wr16(m, a4 + 0x56u, timer - 1u);                /* 0x15550E */
    return Ea_003AAC(m, r);

expired:                                           /* 0x155536 */
    push_long(m, r, 0x15553Au);
    erase_marker(m, r, 0);
    return Ea_003B96(m, r);
}
