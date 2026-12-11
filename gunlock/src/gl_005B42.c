/* ROM 0x005B42: install three 15-colour palettes from ROM. */
#include "gl_auto.h"

/* ROM 0x005B76: convert and write the 15 entries of one palette. */
static int write_palette(const f3mem_t *m, f3regs_t *r)
{
    r->d[7] = 14u;                                      /* 0x005B76 */
    do {
        push_long(m, r, 0x005B7Cu);                     /* 0x005B78 */
        if (Gl_000672(m, r) < 0)
            return -1;
        r->d[7] = set_word(r->d[7], (uint16_t)r->d[7] - 1u); /* 0x005B7C */
    } while ((uint16_t)r->d[7] != 0xFFFFu);
    r->a[7] += 4u;                                       /* 0x005B80 */
    return 0;
}

int Gl_005B42(const f3mem_t *m, f3regs_t *r)
{
    /* 0x005B42 movem.l d0-d2/d7/a0-a1,-(a7) */
    push_movem(m, r, 0x0387u);

    r->a[1] = 0x005B82u;                                 /* 0x005B46 */
    r->a[0] = 0x440044u;                                 /* 0x005B4A */
    push_long(m, r, 0x005B54u);                          /* 0x005B50 */
    if (write_palette(m, r) < 0)
        return -1;

    r->a[1] = 0x005BA0u;                                 /* 0x005B54 */
    r->a[0] = 0x440084u;                                 /* 0x005B58 */
    push_long(m, r, 0x005B62u);                          /* 0x005B5E */
    if (write_palette(m, r) < 0)
        return -1;

    r->a[1] = 0x005BBEu;                                 /* 0x005B62 */
    r->a[0] = 0x4400C4u;                                 /* 0x005B66 */
    push_long(m, r, 0x005B70u);                          /* 0x005B6C */
    if (write_palette(m, r) < 0)
        return -1;

    /* 0x005B70 movem.l (a7)+,d0-d2/d7/a0-a1 */
    for (unsigned i = 0; i < 3; ++i) {
        r->d[i] = rd32(m, r->a[7]);
        r->a[7] += 4u;
    }
    r->d[7] = rd32(m, r->a[7]);
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                                       /* 0x005B74 */
    return 0;
}
