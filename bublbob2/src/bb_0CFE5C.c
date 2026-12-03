/* ROM 0x0CFE5C: dispatch on the state byte at A0+0x6C. */
#include "bb_auto.h"

/* 0x0CFFD2: follow A0 using the signed coordinate offsets in A6. */
static int follow_position(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6], target = r->a[0];
    uint16_t x = (uint16_t)(rd16(m, target + 6u) + rd16(m, object + 0x62u)); /* 0x0CFFD2-0x0CFFD6 */
    uint16_t y;

    wr16(m, object + 6u, x);                                                /* 0x0CFFDA */
    y = (uint16_t)(rd16(m, target + 0x0Au) + rd16(m, object + 0x64u));        /* 0x0CFFDE-0x0CFFE2 */
    wr16(m, object + 0x0Au, y);                                            /* 0x0CFFE6 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | y;
    r->a[7] += 4u;                                                         /* 0x0CFFEA rts */
    return 0;
}

int Bb_0CFE5C(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd8(m, r->a[0] + 0x6Cu);        /* 0x0CFE5C-0x0CFE5E */
    push_long(m, r, 0x0CFE68u);                 /* 0x0CFE62 jsr */
    switch (r->d[0]) {
    case 0:
        if (Bb_0CFF2A(m, r) < 0)
            return -1;
        break;
    case 1:
        if (Bb_0CFF66(m, r) < 0)
            return -1;
        break;
    case 2:
        if (Bb_0CFF80(m, r) < 0)
            return -1;
        break;
    case 3:
        if (follow_position(m, r) < 0)
            return -1;
        break;
    default:
        return -1;
    }
    r->a[7] += 4u;                              /* 0x0CFE68 nop, 0x0CFE6A rts */
    return 0;
}
