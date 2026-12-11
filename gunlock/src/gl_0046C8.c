/* ROM 0x0046C8: draw the 1P-only start prompt and jump to the attract display loop. */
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

int Gl_0046C8(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = set_word(r->d[1], 0x2000u);              /* 0x0046C8 */
    r->a[0] = 0x0061C128u;                              /* 0x0046CC */
    push_long(m, r, 0x000046D8u);                       /* 0x0046D2 */
    draw_inline_text(m, r);
    r->pc = 0x0000475Au;                                /* 0x0046F2 bra.w $475a */
    return 0;
}
