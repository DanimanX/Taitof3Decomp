/* ROM 0x0AE008: draw sprite A1 at (D0.w, D1.w) + playfield screen offsets with attr D2.w / D3.w. */
#include "pb_auto.h"

int Pb_0AE008(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0, d1;

    r->a[7] -= 16u;                                     /* 0x0AE008 movem.l d0-d3,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);

    d0 = (uint16_t)(r->d[0] + rd16(m, 0x0041F784u));    /* 0x0AE00C */
    d1 = (uint16_t)(r->d[1] + rd16(m, 0x0041F786u));    /* 0x0AE012 */
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);

    push_word(m, r, (uint16_t)r->d[3]);                 /* 0x0AE018 */
    push_word(m, r, (uint16_t)r->d[2]);                 /* 0x0AE01A */
    push_word(m, r, d1);                                /* 0x0AE01C */
    push_word(m, r, d0);                                /* 0x0AE01E */
    push_word(m, r, 0u);                                /* 0x0AE020 */
    push_long(m, r, r->a[1]);                           /* 0x0AE024 */
    push_long(m, r, 0x000AE02Cu);                       /* 0x0AE026 jsr $2a70 */
    if (Pb_002A70(m, r) < 0)
        return -1;
    r->a[7] += 14u;                                     /* 0x0AE02C */

    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x0AE030 movem.l (a7)+,d0-d3 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[7] += 4u;                                      /* 0x0AE034 rts */
    return 0;
}
