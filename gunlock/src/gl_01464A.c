/* ROM 0x01464A: Queue successively brighter palettes, yielding between steps. */
#include "gl_auto.h"

int Gl_01464A(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = 30u;                                      /* 0x01464A */
    r->d[2] = set_word(r->d[2], 0xC0u);                 /* 0x01464C */
    do {
        r->d[0] = set_word(r->d[0], 0x2004u);           /* 0x014650 */
        r->a[0] = 0x134DEu;                             /* 0x014654 */
        push_long(m, r, 0x1465Cu);                      /* 0x014658 */
        if (Gl_002D74(m, r) < 0) return -1;
        push_word(m, r, 1u);                            /* 0x01465C */
        push_long(m, r, 0x14666u);                      /* 0x014660 */
        if (Gl_0014F2(m, r) < 0) return -1;
        if (r->pc != 0x14666u) return 0;
        r->a[7] += 2u;                                  /* 0x014666 */
        r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - 3u)); /* 0x014668 */
    } while (!(r->d[2] & 0x8000u));                     /* 0x01466A */
    return -1;                                          /* 0x01466C (no capture reaches it yet, not counted) */
}
