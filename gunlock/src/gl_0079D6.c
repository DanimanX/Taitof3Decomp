/* ROM 0x0079D6: draw the 1P TO START / TO CONTINUE suffix at 0x61C046. */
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

int Gl_0079D6(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x0061C046u;                              /* 0x0079D6 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] - 0x5D1Au)); /* 0x0079DC */
    /* 0x0079E0 bra.w $7aec */

    /* ROM 0x007AEC: draw TO CONTINUE or TO START based on D0.b. */
    if ((uint8_t)r->d[0] != 0u) {                       /* 0x007AEC, 0x007AEE */
        push_long(m, r, 0x00007AF6u);                   /* 0x007AF0 "TO CONTINUE " */
        draw_inline_text(m, r);
        r->a[7] += 4u;                                  /* 0x007B04 rts */
    } else {
        push_long(m, r, 0x00007B0Cu);                   /* 0x007B06 "TO START    " */
        draw_inline_text(m, r);
        r->a[7] += 4u;                                  /* 0x007B1A rts */
    }
    return 0;
}
