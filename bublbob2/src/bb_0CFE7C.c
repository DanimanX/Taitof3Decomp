/* ROM 0x0CFE7C: dispatch on the state byte at A0+0x6C. */
#include "bb_auto.h"

/* 0x0CFFEC: approach and snap to the offset position within ten pixels. */
static int snap_to_target(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6], target = r->a[0];
    uint16_t x, y, distance;

    push_long(m, r, 0x0CFFF0u);                                              /* 0x0CFFEC bsr */
    if (Bb_0D15D2(m, r) < 0)
        return -1;
    x = (uint16_t)(rd16(m, target + 6u) + rd16(m, object + 0x62u));            /* 0x0CFFF0-0x0CFFF4 */
    distance = (uint16_t)(x - rd16(m, object + 6u));                          /* 0x0CFFF8 */
    if (distance & 0x8000u)                                                  /* 0x0CFFFC-0x0CFFFE */
        distance = (uint16_t)-distance;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | distance;
    if ((int16_t)distance > 10)                                               /* 0x0D0000-0x0D0004 */
        goto done;
    y = (uint16_t)(rd16(m, target + 0x0Au) + rd16(m, object + 0x64u));         /* 0x0D0006-0x0D000A */
    distance = (uint16_t)(y - rd16(m, object + 0x0Au));                        /* 0x0D000E */
    if (distance & 0x8000u)                                                  /* 0x0D0012-0x0D0014 */
        distance = (uint16_t)-distance;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | distance;
    if ((int16_t)distance > 10)                                               /* 0x0D0016-0x0D001A */
        goto done;
    x = (uint16_t)(rd16(m, target + 6u) + rd16(m, object + 0x62u));            /* 0x0D001C-0x0D0020 */
    wr16(m, object + 6u, x);                                                  /* 0x0D0024 */
    y = (uint16_t)(rd16(m, target + 0x0Au) + rd16(m, object + 0x64u));         /* 0x0D0028-0x0D002C */
    wr16(m, object + 0x0Au, y);                                               /* 0x0D0030 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | y;
done:
    r->a[7] += 4u;                                                            /* 0x0D0034 rts */
    return 0;
}

int Bb_0CFE7C(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd8(m, r->a[0] + 0x6Cu);        /* 0x0CFE7C-0x0CFE7E */
    push_long(m, r, 0x0CFE88u);                 /* 0x0CFE82 jsr */
    switch (r->d[0]) {
    case 0:
        if (snap_to_target(m, r) < 0)
            return -1;
        break;
    case 1:
        if (Bb_0D0036(m, r) < 0)
            return -1;
        break;
    case 2:
        if (Bb_0D008A(m, r) < 0)
            return -1;
        break;
    default:
        return -1;
    }
    r->a[7] += 4u;                              /* 0x0CFE88 nop, 0x0CFE8A rts */
    return 0;
}
