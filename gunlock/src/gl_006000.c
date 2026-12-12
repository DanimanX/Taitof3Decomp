/* ROM 0x006000: Resume the diagnostic task, draw the color grid and prompt, then yield. */
#include "gl_auto.h"

/* ROM 0x001D58: draw the inline, zero-terminated tile string. */
static void print_inline(const f3mem_t *m, f3regs_t *r)
{
    r->a[1] = rd32(m, r->a[7]);                                  /* 0x001D58 */
    for (;;) {                                                   /* 0x001D64 */
        const uint8_t glyph = rd8(m, r->a[1]++);                 /* 0x001D5A */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | glyph;
        if (glyph == 0u)                                         /* 0x001D5C */
            break;
        wr16(m, r->a[0], (uint16_t)r->d[1]);                    /* 0x001D5E */
        r->a[0] += 0x80u;                                        /* 0x001D60 */
    }
    r->d[0] = (r->a[1] + 1u) & ~1u;                              /* 0x001D66..0x001D6A */
    wr32(m, r->a[7], r->d[0]);                                    /* 0x001D6E */
    r->a[7] += 4u;                                               /* 0x001D70 */
}


int Gl_006000(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x6006u);                           /* 0x006000 */
    if (Gl_0014F2(m, r) < 0) return -1;
    if (r->pc != 0x6006u) return 0;
    r->a[7] += 2u;                                      /* 0x006006 */
    uint32_t p = 0x61C188u;                             /* 0x006008 */
    uint16_t tile = 0x401u;                             /* 0x00600E */
    for (unsigned i = 0; i < 7; ++i) {                 /* 0x006012, 0x006042 */
        for (unsigned j = 0; j < 16; ++j) {            /* 0x006014, 0x00603A */
            wr16(m, p, tile);                           /* 0x006016 */
            wr16(m, p + 2u, tile);                      /* 0x006018 */
            p += 4u;
            wr16(m, p + 0x7Cu, tile);                   /* 0x00601A */
            wr16(m, p + 0x7Eu, tile);                   /* 0x00601E */
            wr16(m, p + 0xFCu, tile);                   /* 0x006022 */
            wr16(m, p + 0xFEu, tile);                   /* 0x006026 */
            ++tile;                                     /* 0x00602A */
            if ((uint8_t)tile >= 16u)                  /* 0x00602C, 0x006030 */
                tile = (tile & 0xFF00u) + 0x201u;       /* 0x006032, 0x006036 */
        }
        p += 0x140u;                                    /* 0x00603E */
    }
    r->d[6] = r->d[7] = 0xFFFFu;
    r->d[0] = set_word(r->d[0], tile);
    r->d[1] = set_word(r->d[1], 0x200u);                /* 0x006046 */
    r->a[0] = 0x61C002u;                                /* 0x00604A */
    push_long(m, r, 0x6056u);                           /* 0x006050 */
    print_inline(m, r);
    push_word(m, r, 1u);                                /* 0x006074 */
    push_long(m, r, 0x607Eu);                           /* 0x006078 */
    if (Gl_0014F2(m, r) < 0) return -1;
    return r->pc == 0x607Eu ? -1 : 0;                   /* 0x006080 reads the input port */
}
