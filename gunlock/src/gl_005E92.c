/* ROM 0x005E92: prepare diagnostic text graphics up to the first task yield. */
#include "gl_auto.h"

/* ROM 0x002914: clear D1 bytes in words. */
static void clear_words(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], 0);                         /* 0x002914 */
    r->d[1] >>= 1;                                         /* 0x002916 */
    r->d[1] = set_word(r->d[1], r->d[1] - 1u);             /* 0x002918 */
    do {
        wr16(m, r->a[0], 0);                                /* 0x00291A */
        r->a[0] += 2u;
        r->d[1] = set_word(r->d[1], r->d[1] - 1u);         /* 0x00291C */
    } while ((uint16_t)r->d[1] != 0xFFFFu);
    r->a[7] += 4u;                                         /* 0x002920 */
}

/* ROM 0x00273A: select the text plane. */
static void clear_text(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x61C000u;                                   /* 0x00273A */
    r->d[1] = 0x2000u;                                     /* 0x002740 */
    clear_words(m, r);                                     /* 0x002746 */
}

int Gl_005E92(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x005E98u);                            /* 0x005E92 */
    clear_text(m, r);
    push_long(m, r, 0x005E9Eu);                            /* 0x005E98 */
    if (Gl_000824(m, r) < 0) return -1;
    push_word(m, r, 1);                                    /* 0x005E9E */
    push_long(m, r, 0x005EA8u);                            /* 0x005EA2 */
    r->pc = 0x0014F2u;
    return 0;
}
