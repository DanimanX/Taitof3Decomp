/* ROM 0x0ABC8C: print the region-dependent copyright and rights-reserved text. */
#include "gl_auto.h"

/* 0x001D58: print the zero-terminated inline string at (SP) and advance return PC. */
static void print_inline(const f3mem_t *m, f3regs_t *r)
{
    r->a[1] = rd32(m, r->a[7]);                         /* 0x001D58 */
    for (;;) {
        uint8_t ch = rd8(m, r->a[1]++);                /* 0x001D5A */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | ch;
        if (ch == 0u)                                  /* 0x001D5C */
            break;
        wr16(m, r->a[0], (uint16_t)r->d[1]);          /* 0x001D5E */
        r->a[0] += 0x80u;                              /* 0x001D60, 0x001D64 */
    }
    r->d[0] = (r->a[1] + 1u) & ~1u;                   /* 0x001D66..0x001D6A */
    wr32(m, r->a[7], r->d[0]);                         /* 0x001D6E */
    r->a[7] += 4u;                                     /* 0x001D70 */
}

int Gl_0ABC8C(const f3mem_t *m, f3regs_t *r)
{
    uint16_t region;

    r->d[1] = set_word(r->d[1], 0x2000u);              /* 0x0ABC8C */
    region = rd16(m, 0x000FFFEu);                      /* 0x0ABC90 */
    r->d[0] = set_word(r->d[0], region);

    if (region == 0u || (((region - 1u) & 3u) == 0u)) { /* 0x0ABC96..0x0ABCA4 */
        /* 0x0ABCB0 (no capture reaches it yet, not counted) */
        r->a[0] = 0x0061C10Au;
        push_long(m, r, 0x000ABCBCu);
        print_inline(m, r);
    } else if (((region - 1u) & 3u) == 1u) {
        /* 0x0ABCDA (no capture reaches it yet, not counted) */
        r->a[0] = 0x0061C08Au;
        push_long(m, r, 0x000ABCE6u);
        print_inline(m, r);
    } else {
        r->a[0] = 0x0061C10Au;                         /* 0x0ABD04 */
        push_long(m, r, 0x000ABD10u);                  /* 0x0ABD0A */
        print_inline(m, r);
    }

    r->a[0] = 0x0061C286u;                             /* 0x0ABD2A */
    push_long(m, r, 0x000ABD36u);                      /* 0x0ABD30 */
    print_inline(m, r);

    r->a[7] += 4u;                                     /* 0x0ABD4A */
    return 0;
}
