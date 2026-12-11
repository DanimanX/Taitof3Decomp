/* ROM 0x007798: draw the HIGH SCORE and 2P labels before 0x0077C2. */
#include "gl_auto.h"

/* ROM 0x001D58: draw the inline text and replace the stacked return PC. */
static void draw_inline_text(const f3mem_t *m, f3regs_t *r)
{
    r->a[1] = rd32(m, r->a[7]);                         /* 0x001D58 */
    for (;;) {
        uint8_t glyph = rd8(m, r->a[1]++);              /* 0x001D5A */
        r->d[1] = (r->d[1] & ~0xFFu) | glyph;
        if (glyph == 0u)                                /* 0x001D5C */
            break;
        wr16(m, r->a[0], (uint16_t)r->d[1]);            /* 0x001D5E */
        r->a[0] += 0x80u;                               /* 0x001D60, 0x001D64 */
    }
    r->d[0] = (r->a[1] + 1u) & ~1u;                    /* 0x001D66..0x001D6A */
    wr32(m, r->a[7], r->d[0]);                          /* 0x001D6E */
    r->a[7] += 4u;                                      /* 0x001D70 */
}

int Gl_007798(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = set_word(r->d[1], 0x4600u);              /* 0x007798 */
    push_long(m, r, 0x000077A2u);                       /* 0x00779C "HIGH SCORE  " */
    draw_inline_text(m, r);

    /* ROM 0x0077B0: draw the 2P label. */
    r->d[1] = set_word(r->d[1], 0x4400u);              /* 0x0077B0 */
    push_long(m, r, 0x000077BAu);                       /* 0x0077B4 "  2P   " */
    draw_inline_text(m, r);
    r->pc = 0x000077C2u;
    return 0;
}
