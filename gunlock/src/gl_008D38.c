/* ROM 0x008D38: allocate the text buffer and queue alternating palettes
 * before the first task yield. */
#include "gl_auto.h"

int Gl_008D38(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->a[6]);                              /* 0x008D38 */
    r->a[6] = r->a[7];
    r->a[7] -= 0x82u;
    wr16(m, r->a[7], 0xFFFFu);                             /* 0x008D3C */
    push_long(m, r, r->a[0]);                              /* 0x008D42 */
    /* 0x008D44..0x008D48: the freshly initialized flag is negative. */
    r->a[2] = 0x3162u;                                     /* 0x008D6C */
    r->d[0] = set_word(r->d[0], 0x408u);                   /* 0x008D70 */
    r->d[1] = 13;                                          /* 0x008D74 */
    r->d[2] = 0;                                           /* 0x008D76 */
    r->d[6] = 15;                                          /* 0x008D78 */
    do {
        r->a[0] = r->a[2];                                 /* 0x008D7A */
        if (r->d[6] & 1u) r->a[0] += 0x1Cu;                /* 0x008D7C..0x008D82 */
        push_long(m, r, 0x008D8Cu);                        /* 0x008D86 */
        if (Gl_002D74(m, r) < 0) return -1;
        r->d[0] = set_word(r->d[0], r->d[0] + 0x40u);      /* 0x008D8C */
        r->d[2] = set_word(r->d[2], r->d[2] + 10u);        /* 0x008D90 */
        r->d[6] = set_word(r->d[6], r->d[6] - 1u);         /* 0x008D94 */
    } while ((uint16_t)r->d[6] != 0xFFFFu);
    r->a[0] = rd32(m, r->a[7]);                            /* 0x008D98 */
    r->a[7] += 4u;
    push_word(m, r, 1);                                    /* 0x008D9A */
    push_long(m, r, 0x008DA4u);                            /* 0x008D9E */
    r->pc = 0x0014F2u;
    return 0;
}
