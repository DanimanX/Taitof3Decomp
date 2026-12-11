/* ROM 0x004B56: build the continue prompt and enter the timer display. */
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

int Gl_004B56(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    push_long(m, r, r->a[6]);                           /* 0x004B56 link.w */
    r->a[6] = r->a[7];
    r->a[7] -= 4u;
    wr8(m, r->a[6] - 4u, rd8(m, a5 - 0x5D77u));        /* 0x004B5A */
    wr8(m, r->a[6] - 3u, rd8(m, a5 - 0x5D75u));        /* 0x004B60 */
    wr8(m, r->a[6] - 2u, rd8(m, a5 - 0x5D9Bu));        /* 0x004B66 */
    r->d[7] = 0x000A003Cu;                              /* 0x004B6C */

    if (rd16(m, 0x0FFFFEu) == 2u)                      /* 0x004B72, 0x004B7A */
        return -1;  /* 0x004C50 (no capture reaches it yet, not counted) */

    uint32_t text_pc;
    if (rd16(m, a5 - 0x5D9Cu) == 0u) {                 /* 0x004B7E, 0x004B82 */
        r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x5D94u)); /* 0x004B84 */
        uint16_t missing = (uint16_t)(r->d[0] - rd16(m, a5 - 0x5D78u));
        r->d[0] = set_word(r->d[0], missing);           /* 0x004B88 */
        text_pc = missing == 1u ? 0x004BA2u : 0x004BD0u; /* 0x004B8C, 0x004B90 */
        /* 0x004B92, 0x004B96, 0x004B9C / 0x004BC0, 0x004BC4, 0x004BCA */
    } else {
        text_pc = rd8(m, a5 - 0x5D52u) == 0u ? 0x004C04u : 0x004C32u; /* 0x004BEE, 0x004BF2 */
        /* 0x004BF4, 0x004BF8, 0x004BFE / 0x004C22, 0x004C26, 0x004C2C */
    }
    r->d[1] = set_word(r->d[1], 0x4000u);
    r->a[0] = 0x61C128u;
    push_long(m, r, text_pc);
    draw_inline_text(m, r);
    /* 0x004BBC, 0x004BEA, 0x004C1E, 0x004C4C bra.w */

    r->d[1] = set_word(r->d[1], 0x4400u);              /* 0x004F66 */
    r->a[0] = 0x61C602u;                                /* 0x004F6A */
    push_long(m, r, 0x004F76u);                         /* 0x004F70 */
    draw_inline_text(m, r);
    r->pc = 0x004F7Cu;
    return 0;
}
