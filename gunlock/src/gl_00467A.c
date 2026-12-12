/* ROM 0x00467A: draw the credit count and, when credits are available, the start prompt. 
 * ROM 0x0046C4: Ghidra's thunk entry (bra.w $475a) after the second inline text
 * is translated here, inline (r->pc = 0x00475A). */
#include "gl_auto.h"

/* ROM 0x001E50: draw the two hexadecimal digits in D0.b. */
static void draw_credit_digits(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, (uint16_t)r->d[2]);                 /* 0x001E50 */
    push_word(m, r, 1u);                                /* 0x001E52 */
    r->d[0] = (r->d[0] >> 8) | (r->d[0] << 24);         /* 0x001E56, 0x001E58 */
    uint16_t remaining;
    do {
        r->d[0] = (r->d[0] << 4) | (r->d[0] >> 28);     /* 0x001E74 */
        uint16_t digit = r->d[0] & 0xFu;                /* 0x001E76, 0x001E78 */
        r->d[2] = set_word(r->d[2], digit);
        r->d[1] = (r->d[1] & ~0xFFu) | rd8(m, 0x001E90u + digit); /* 0x001E7C */
        wr16(m, r->a[0], (uint16_t)r->d[1]);            /* 0x001E80 */
        r->a[0] += 0x80u;                               /* 0x001E82 */
        remaining = (uint16_t)(rd16(m, r->a[7]) - 1u);   /* 0x001E86 */
        wr16(m, r->a[7], remaining);
    } while ((int16_t)remaining >= 0);                  /* 0x001E88 */
    r->a[7] += 2u;                                      /* 0x001E8A */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[7]));      /* 0x001E8C */
    r->a[7] += 2u;
    r->a[7] += 4u;                                      /* 0x001E8E */
}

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

int Gl_00467A(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = set_word(r->d[1], 0x4600u);              /* 0x00467A */
    r->a[0] = 0x61C680u;                                /* 0x00467E */
    r->d[0] = (r->d[0] & ~0xFFu) | rd8(m, r->a[5] - 0x5D9Bu); /* 0x004684 */
    push_long(m, r, 0x00468Eu);                         /* 0x004688 */
    draw_credit_digits(m, r);

    if (rd16(m, r->a[5] - 0x5D9Cu) == 0u) {            /* 0x00468E, 0x004692 */
        r->pc = 0x0046F6u;
        return 0;
    }

    if (rd8(m, r->a[5] - 0x5D52u) != 0u) {             /* 0x004694, 0x004698 */
        r->d[1] = set_word(r->d[1], 0x2000u);          /* 0x0046C8 */
        r->a[0] = 0x61C128u;                            /* 0x0046CC */
        push_long(m, r, 0x0046D8u);                     /* 0x0046D2 */
        draw_inline_text(m, r);
        /* 0x0046F2 bra.w */
    } else {
        r->d[1] = set_word(r->d[1], 0x2000u);          /* 0x00469A */
        r->a[0] = 0x61C128u;                            /* 0x00469E */
        push_long(m, r, 0x0046AAu);                     /* 0x0046A4 */
        draw_inline_text(m, r);
        /* 0x0046C4 bra.w */
    }
    r->pc = 0x00475Au;
    return 0;
}
