/* ROM 0x000D06: reinitialize playfields, sprite buffers, scroll and text palette. */
#include "gl_auto.h"

/* ROM 0x002914: clear a word range starting at A0. */
static int clear_words(const f3mem_t *m, f3regs_t *r)
{
    /* 0x002914, 0x002916, 0x002918 */
    r->d[0] = set_word(r->d[0], 0);
    r->d[1] >>= 1;
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));
    do {
        /* 0x00291A, 0x00291C */
        wr16(m, r->a[0], 0);
        r->a[0] += 2u;
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));
    } while ((uint16_t)r->d[1] != 0xFFFFu);
    r->a[7] += 4u; /* 0x002920 */
    return 0;
}

/* ROM 0x00273A: clear the tile RAM at 0x61C000. */
static int clear_text_plane(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x61C000u; /* 0x00273A */
    r->d[1] = 0x2000u;   /* 0x002740 */
    return clear_words(m, r); /* 0x002746 */
}

/* ROM 0x00274A: clear all four playfields and the text plane. */
static int clear_playfields(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00274Eu); /* 0x00274A */
    if (Gl_0026AA(m, r) < 0)
        return -1;
    push_long(m, r, 0x002752u); /* 0x00274E */
    if (Gl_0026C8(m, r) < 0)
        return -1;
    push_long(m, r, 0x002756u); /* 0x002752 */
    if (Gl_0026E6(m, r) < 0)
        return -1;
    push_long(m, r, 0x00275Au); /* 0x002756 */
    if (Gl_002710(m, r) < 0)
        return -1;
    return clear_text_plane(m, r); /* 0x00275A */
}

/* ROM 0x009A16: initialize the layer parameters before deriving the scroll pointers. */
static int init_layer_params(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    /* 0x009A16, 0x009A1A, 0x009A1E, 0x009A22 */
    for (unsigned i = 0; i < 4; ++i)
        wr8(m, a5 - 0x5CD0u + i, 0);
    /* 0x009A26, 0x009A2A, 0x009A2E, 0x009A32 */
    for (unsigned i = 0; i < 3; ++i)
        wr16(m, a5 - 0x5CCCu + 2u * i, 0x0F00u);
    /* 0x009A36, 0x009A38, 0x009A3C */
    wr16(m, a5 - 0x5C9Cu, 0);
    wr16(m, a5 - 0x5C9Au, 0);
    /* 0x009A40, 0x009A44, 0x009A48, 0x009A4C, 0x009A50 */
    for (unsigned i = 0; i < 4; ++i)
        wr16(m, a5 - 0x5C98u + 2u * i, 0x3Fu);
    /* 0x009A54, 0x009A58, 0x009A5C, 0x009A60, 0x009A64 */
    r->d[0] = 0x80u;
    for (unsigned i = 0; i < 4; ++i)
        wr16(m, a5 - 0x7F34u + 2u * i, 0x80u);
    return Gl_009A6C(m, r); /* 0x009A68 */
}

/* ROM 0x00275C: reset the playfields, scroll pointers and scroll offsets. */
static int init_playfields(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x002760u); /* 0x00275C */
    if (clear_playfields(m, r) < 0)
        return -1;
    push_long(m, r, 0x002766u); /* 0x002760 */
    if (init_layer_params(m, r) < 0)
        return -1;
    return Gl_0028D0(m, r); /* 0x002766 */
}

/* ROM 0x00269C: fill D0.w + 1 sprite entries with four copies of D1 each. */
static int fill_sprites(const f3mem_t *m, f3regs_t *r)
{
    do {
        /* 0x00269C, 0x00269E, 0x0026A0, 0x0026A2 */
        for (unsigned i = 0; i < 4; ++i) {
            wr32(m, r->a[0], r->d[1]);
            r->a[0] += 4u;
        }
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u)); /* 0x0026A4 */
    } while ((uint16_t)r->d[0] != 0xFFFFu);
    r->a[7] += 4u; /* 0x0026A8 */
    return 0;
}

/* ROM 0x002678: clear both sprite buffers and initialize their control words. */
static int init_sprites(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = 0; /* 0x002678 */
    /* 0x00267A, 0x002680, 0x002684 */
    r->a[0] = 0x600000u;
    r->d[0] = set_word(r->d[0], 0x3FFu);
    push_long(m, r, 0x002688u);
    fill_sprites(m, r);
    /* 0x002688, 0x00268E, 0x002692 */
    r->a[0] = 0x608000u;
    r->d[0] = set_word(r->d[0], 0x3FFu);
    push_long(m, r, 0x002696u);
    fill_sprites(m, r);
    return Gl_00083E(m, r); /* 0x002696 */
}

/* ROM 0x000824: copy the text tilemap before jumping to the continuation. */
static int copy_text_tilemap(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = rd32(m, r->a[7]); /* 0x000824 */
    r->a[7] += 4u;
    r->a[2] = 0x0D857Cu; /* 0x000826 */
    r->a[1] = 0x61E000u; /* 0x00082C */
    r->d[0] = set_word(r->d[0], 0x7FFu); /* 0x000832 */
    do {
        /* 0x000836, 0x000838 */
        wr32(m, r->a[1], rd32(m, r->a[2]));
        r->a[1] += 4u;
        r->a[2] += 4u;
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));
    } while ((uint16_t)r->d[0] != 0xFFFFu);
    return 0; /* 0x00083C */
}

int Gl_000D06(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000D0Au); /* 0x000D06 */
    if (init_playfields(m, r) < 0)
        return -1;
    push_long(m, r, 0x000D0Eu); /* 0x000D0A */
    if (init_sprites(m, r) < 0)
        return -1;
    push_long(m, r, 0x000D12u); /* 0x000D0E */
    if (Gl_0008D6(m, r) < 0)
        return -1;
    wr16(m, r->a[5] - 0x7F36u, 0); /* 0x000D12 */
    wr16(m, r->a[5] - 0x7F38u, 0); /* 0x000D16 */
    push_long(m, r, 0x000D1Eu); /* 0x000D1A */
    if (Gl_000DA6(m, r) < 0)
        return -1;
    wr32(m, 0x440000u, 0); /* 0x000D1E */
    r->a[1] = 0x440044u; /* 0x000D24 */
    r->a[2] = 0x000D3Au; /* 0x000D2A */
    r->d[1] = 14u;       /* 0x000D2E */
    do {
        /* 0x000D30, 0x000D32 */
        wr32(m, r->a[1], rd32(m, r->a[2]));
        r->a[1] += 4u;
        r->a[2] += 4u;
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));
    } while ((uint16_t)r->d[1] != 0xFFFFu);
    return copy_text_tilemap(m, r); /* 0x000D36 */
}
