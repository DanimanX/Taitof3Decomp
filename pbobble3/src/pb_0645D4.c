/* ROM 0x0645D4: check object A4 bounds/flags against offsets (D0.w, D1.w), returning -1 or 0 in D0.l. */
#include "pb_auto.h"

int Pb_0645D4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t off = rd16(m, a4 + 0x46u);
    int16_t x = (int16_t)((uint16_t)(0u - (uint16_t)r->d[0]) + off); /* 0x0645D4..0x0645D6 */
    int16_t y = (int16_t)((uint16_t)r->d[1] + off); /* 0x0645DA */

    r->d[1] = set_word(r->d[1], (uint16_t)y);
    if (x < (int16_t)rd16(m, a4 + 0xC0u)) {         /* 0x0645DE..0x0645E2 */
        if (rd16(m, a4 + 0xC4u) == 0u) {            /* 0x0645F2..0x0645F6 */
            r->d[0] = 0u;                           /* 0x0645FC */
            r->a[7] += 4u;                          /* 0x0645FE rts */
            return 0;
        }
        r->d[0] = 0xFFFFFFFFu;                      /* 0x0645F8 */
        r->a[7] += 4u;                              /* 0x0645FA rts */
        return 0;
    }
    if (y < (int16_t)rd16(m, a4 + 0xC2u)) {         /* 0x0645E4..0x0645E8 */
        r->d[0] = 0u;                               /* 0x0645FC */
        r->a[7] += 4u;                              /* 0x0645FE rts */
        return 0;
    }
    if (rd16(m, a4 + 0xC6u) == 0u) {                /* 0x0645EA..0x0645EE */
        r->d[0] = 0u;                               /* 0x0645FC */
        r->a[7] += 4u;                              /* 0x0645FE rts */
        return 0;
    }
    r->d[0] = 0xFFFFFFFFu;                          /* 0x0645F0..0x0645F8 */
    r->a[7] += 4u;                                  /* 0x0645FA rts */
    return 0;
}
