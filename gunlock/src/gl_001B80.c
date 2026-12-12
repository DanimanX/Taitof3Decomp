/* ROM 0x001B80: clear the exception window and print the privilege violation message. */
#include "gl_auto.h"

/* ROM 0x002922: clear D0 columns of D1 tiles, descending within each column. */
static void clear_window(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, (uint16_t)r->d[7]);                 /* 0x002922 */
    r->d[7] = set_word(r->d[7], 0);                    /* 0x002924 */
    uint16_t rows = (uint16_t)(r->d[1] - 1u);          /* 0x002926 */
    uint16_t cols = (uint16_t)(r->d[0] - 1u);          /* 0x002928 */
    r->a[0] += 2u;                                     /* 0x00292A */
    do {
        push_long(m, r, r->a[0]);                      /* 0x00292C */
        push_word(m, r, rows);                         /* 0x00292E */
        do {
            r->a[0] -= 2u;
            wr16(m, r->a[0], 0);                       /* 0x002930 */
        } while (rows-- != 0);                         /* 0x002932 */
        rows = rd16(m, r->a[7]);                       /* 0x002936 */
        r->a[0] = rd32(m, r->a[7] + 2u) + 0x80u;      /* 0x002938, 0x00293A */
        r->a[7] += 6u;
    } while (cols-- != 0);                             /* 0x00293E */
    r->d[0] = set_word(r->d[0], cols);
    r->d[1] = set_word(r->d[1], rows);
    r->d[7] = set_word(r->d[7], rd16(m, r->a[7]));    /* 0x002942 */
    r->a[7] += 6u;                                     /* 0x002944 */
}

/* ROM 0x001D58: print an inline diagnostic string. */
static void print_inline(const f3mem_t *m, f3regs_t *r)
{
    r->a[1] = rd32(m, r->a[7]);                          /* 0x001D58 */
    for (;;) {
        uint8_t glyph = rd8(m, r->a[1]++);              /* 0x001D5A */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | glyph;
        if (glyph == 0u)                               /* 0x001D5C */
            break;
        wr16(m, r->a[0], (uint16_t)r->d[1]);           /* 0x001D5E */
        r->a[0] += 0x80u;                               /* 0x001D60, 0x001D64 */
    }
    r->d[0] = (r->a[1] + 1u) & ~1u;                    /* 0x001D66..0x001D6A */
    wr32(m, r->a[7], r->d[0]);                          /* 0x001D6E */
    r->a[7] += 4u;                                      /* 0x001D70 */
}

int Gl_001B80(const f3mem_t *m, f3regs_t *r)
{
    r->sr |= 0x0700u;                                  /* 0x001B80 */
    r->a[0] = 0x61C0B4u;                               /* 0x001B84 */
    r->d[0] = set_word(r->d[0], 25u);                 /* 0x001B8A */
    r->d[1] = set_word(r->d[1], 14u);                 /* 0x001B8E */
    push_long(m, r, 0x001B98u);                      /* 0x001B92 */
    clear_window(m, r);
    r->d[1] = set_word(r->d[1], 0x0200u);             /* 0x001B98 */
    r->a[0] = 0x61C3B0u;                               /* 0x001B9C */
    push_long(m, r, 0x001BA8u);                      /* 0x001BA2 */
    print_inline(m, r);
    r->pc = 0x001C6Cu;                                 /* 0x001BB8 bra.w */
    return 0;
}
