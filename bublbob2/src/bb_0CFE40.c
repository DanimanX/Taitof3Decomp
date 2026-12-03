/* ROM 0x0CFE40: dispatch on the state byte at A0+0x6C. */
#include "bb_auto.h"

/* ROM 0x0CFEBA: initialize the integer coordinates. */
static int initialize_position(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6];

    wr16(m, object + 6u, 0x0164u); /* 0x0CFEBA */
    wr16(m, object + 0x0Au, 0x0094u); /* 0x0CFEC0 */
    r->a[7] += 4u; /* 0x0CFEC6 rts */
    return 0;
}

int Bb_0CFE40(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd8(m, r->a[0] + 0x6Cu);        /* 0x0CFE40-0x0CFE42 */
    push_long(m, r, 0x0CFE4Cu);                 /* 0x0CFE46 jsr */
    switch (r->d[0]) {
    case 0:
        r->a[7] += 4u; /* ROM 0x0CFEB8: immediate return. */
        break;
    case 1:
        if (initialize_position(m, r) < 0)
            return -1;
        break;
    case 2:
        if (Bb_0CFEC8(m, r) < 0)
            return -1;
        break;
    default:
        return -1;
    }
    r->a[7] += 4u;                              /* 0x0CFE4C nop, 0x0CFE4E rts */
    return 0;
}
