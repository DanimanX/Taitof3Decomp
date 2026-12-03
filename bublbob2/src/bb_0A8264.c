/* ROM 0x0A8264: check whether target A2 is within vertical and horizontal attack range of enemy A6; returns 1 or 0 in D0.b. */
#include "bb_auto.h"

int Bb_0A8264(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2], a6 = r->a[6];
    uint16_t d0 = (uint16_t)(rd16(m, a2 + 0x0Au) - rd16(m, a6 + 0x0Au)); /* 0x0A8264-0x0A8268 */
    int16_t limit;

    if ((int16_t)d0 < 0)                               /* 0x0A826C bge */
        d0 = (uint16_t)(0u - d0);                      /* 0x0A826E neg.w */
    r->d[0] = set_word(r->d[0], d0);
    if ((int8_t)rd8(m, a6 + 0x77u) >= 3)               /* 0x0A8270-0x0A8276 */
        limit = 0x0090;                                /* 0x0A8282 */
    else
        limit = 0x0023;                                /* 0x0A827A */
    if ((int16_t)d0 > limit) {                         /* 0x0A827E / 0x0A8286 bgt */
        r->d[0] &= 0xFFFFFF00u;                        /* 0x0A82B0 */
        r->a[7] += 4u;                                 /* 0x0A82B4 */
        return 0;
    }
    d0 = (uint16_t)(rd16(m, a2 + 0x06u) - rd16(m, a6 + 0x06u)); /* 0x0A8288-0x0A828C */
    r->d[0] = set_word(r->d[0], d0);
    if (rd8(m, a6 + 0x03u) & 0x01u) {                  /* 0x0A8290-0x0A8296 */
        if (d0 > 0xFFC0u)                              /* 0x0A8298-0x0A829C bhi */
            r->d[0] &= 0xFFFFFF00u;                    /* 0x0A82B0 */
        else
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | 1u;    /* 0x0A829E */
    } else {
        if (d0 < 0x0040u)                              /* 0x0A82A4-0x0A82A8 bcs */
            r->d[0] &= 0xFFFFFF00u;                    /* 0x0A82B0 */
        else
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | 1u;    /* 0x0A82AA */
    }
    r->a[7] += 4u;                                     /* 0x0A82A2 / 0x0A82AE / 0x0A82B4 rts */
    return 0;
}
