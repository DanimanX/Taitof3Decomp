/* ROM 0x00052C: Initialize the character set, text plane and paired rows of line RAM. */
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

int Gl_00052C(const f3mem_t *m, f3regs_t *r)
{
    static const uint16_t next[] = {           /* 0x00056A..0x000596 */
        0x056E, 0x0576, 0x057A, 0x0582, 0x0586, 0x058E, 0x0592, 0x059A
    };
    push_long(m, r, 0x000532u);                /* 0x00052C */
    if (Gl_000824(m, r) < 0) return -1;
    wr16(m, 0x660018u, 0xFFA0u);               /* 0x000532 */
    wr16(m, 0x66001Au, 0);                     /* 0x00053A */
    push_long(m, r, 0x000548u);                /* 0x000542 */
    clear_text_plane(m, r);
    wr16(m, 0x4A0000u, 0);                     /* 0x000548 */
    r->a[1] = 0x624000u;                       /* 0x00054E */
    r->d[0] = 7;
    r->d[1] = 0;                               /* 0x000554..0x000558 */
    do {
        for (unsigned i = 0; i < 8; ++i) {
            push_long(m, r, next[i]);
            if (Gl_00055A(m, r) < 0) return -1; /* 0x00055A..0x000568 */
            if (!(i & 1)) r->a[1] += 0x180u;
        }
        r->a[1] += 0x800u;                     /* 0x00059A */
        r->d[0] = set_word(r->d[0], r->d[0] - 1u);
    } while ((uint16_t)r->d[0] != 0xFFFFu);    /* 0x00059E */
    for (unsigned i = 0; i < 8; i += 2)        /* 0x0005A2..0x0005B4 */
        wr16(m, r->a[5] - 0x7F34u + i, 0x80u);
    wr8(m, 0x4022E5u, 0);                      /* 0x0005BA */
    wr16(m, 0x4A0000u, 0);                     /* 0x0005C0 */
    r->a[4] = 0x0005CEu;                       /* 0x0005C6 */
    r->pc = 0x0008D8u;                         /* 0x0005CA */
    return 0;
}
