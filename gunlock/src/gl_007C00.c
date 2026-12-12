/* ROM 0x007C00: Synthetic entry inside CMP at 0x007BFE. Draw two strings. */
#include "gl_auto.h"

/* ROM 0x001D72: draw a NUL-terminated string with D1 attributes. */
static void print_text(const f3mem_t *m, f3regs_t *r)
{
    for (;;) {
        uint8_t ch = rd8(m, r->a[1]++);       /* 0x001D72 */
        r->d[1] = (r->d[1] & ~255u) | ch;
        if (!ch) break;                        /* 0x001D74 */
        wr16(m, r->a[0], r->d[1]);             /* 0x001D76 */
        r->a[0] += 0x80u;                     /* 0x001D78, 0x001D7C */
    }
    r->a[7] += 4u;                            /* 0x001D7E */
}

int Gl_007C00(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] |= 0x2Au;                         /* 0x007C00 */
    r->d[1] = set_word(r->d[1], 0x4200u);    /* 0x007C04 */
    r->a[0] = 0x61C848u;                      /* 0x007C08 */
    r->a[1] = 0x007B8Du;                      /* 0x007C0E */
    push_long(m, r, 0x007C1Au);               /* 0x007C14 */
    print_text(m, r);
    r->a[0] = 0x61C846u;                      /* 0x007C1A */
    r->a[1] = 0x007B4Cu;                      /* 0x007C20 */
    push_long(m, r, 0x007C2Cu);               /* 0x007C26 */
    print_text(m, r);
    r->pc = rd32(m, r->a[7]);                 /* 0x007C2C */
    r->a[7] += 4u;
    return 0;
}
