/* ROM 0x008EA2: Insert a glyph in the scrolling text ring and redraw its trail. */
#include "gl_auto.h"

int Gl_008EA2(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = set_word(r->d[1], 0x2000u);                 /* 0x008EA2 */
    if (rd8(m, r->a[0]) == 0u) {                          /* 0x008EA6..0x008EA8 */
        --r->a[0];                                       /* 0x008EAA */
        r->a[3] -= 0x80u;                                 /* 0x008EAC */
    }
    wr32(m, r->a[1], r->a[3]);                            /* 0x008EB0 */
    r->a[3] += 0x80u;                                     /* 0x008EB2 */
    wr32(m, r->a[1] + 4u, r->a[0]);                       /* 0x008EB6 */
    ++r->a[0];                                           /* 0x008EBA */
    push_long(m, r, r->a[1]);                             /* 0x008EBC */
    push_long(m, r, r->a[0]);

    r->a[1] -= 8u;                                       /* 0x008EC0 */
    if (r->a[1] < r->a[2])                                /* 0x008EC2..0x008EC4 */
        r->a[1] = r->a[6] - 8u;                          /* 0x008EC6 */
    r->a[0] = 0u;                                        /* 0x008ECA */
    r->d[6] = 15u;                                       /* 0x008ECC */
    do {
        r->d[2] = rd32(m, r->a[1]);                       /* 0x008ECE */
        if (r->d[2] != 0u && r->d[2] != r->a[0]) {        /* 0x008ED0..0x008ED4 */
            r->a[0] = r->d[2];                            /* 0x008ED6 */
            uint8_t glyph = rd8(m, rd32(m, r->a[1] + 4u)); /* 0x008ED8 */
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | glyph;
            uint16_t tile = (uint16_t)r->d[1];
            if ((int16_t)rd16(m, r->a[6] - 0x82u) < 0) { /* 0x008EDE..0x008EE2 */
                uint16_t palette = tile & 0x7E00u;        /* 0x008EE4..0x008EE6 */
                r->d[0] = set_word(r->d[0], palette);
                if (palette == 0x2000u) {                /* 0x008EEA..0x008EEE */
                    tile = 0x4000u | glyph;              /* 0x008EF0..0x008EF4 */
                    r->d[0] = set_word(r->d[0], tile);
                }
            }
            wr16(m, r->a[0], tile);                       /* 0x008EF6..0x008EFA */
        }
        r->d[1] = set_word(r->d[1], r->d[1] + 0x200u);    /* 0x008EFC */
        r->a[1] -= 8u;                                   /* 0x008F00 */
        if (r->a[1] < r->a[2])                            /* 0x008F02..0x008F04 */
            r->a[1] = r->a[6] - 8u;                      /* 0x008F06 */
        r->d[6] = set_word(r->d[6], r->d[6] - 1u);       /* 0x008F0A */
    } while ((uint16_t)r->d[6] != 0xFFFFu);

    r->a[0] = rd32(m, r->a[7]);                           /* 0x008F0E */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[4] = rd32(m, r->a[1]);                           /* 0x008F12 */
    r->a[4] += 0x80u;                                     /* 0x008F14 */
    r->a[1] -= 8u;                                       /* 0x008F18 */
    if (r->a[1] < r->a[2])                                /* 0x008F1A..0x008F1C */
        r->a[1] = r->a[6] - 8u;                          /* 0x008F1E */
    r->a[7] += 4u;                                       /* 0x008F22 */
    return 0;
}
