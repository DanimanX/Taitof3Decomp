/* ROM 0x0CC7EC: dispatch the boss routine for the phase byte at A6+0x70. */
#include "bb_auto.h"

int Bb_0CC7EC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t phase = rd8(m, r->a[6] + 0x70u);
    uint32_t handler = rd32(m, 0x000CC7FCu + phase * 4u);
    int status;

    r->d[0] = phase;                                  /* 0x0CC7EC-0x0CC7EE */
    push_long(m, r, 0x000CC7F8u);                      /* 0x0CC7F2 jsr */
    switch (handler) {
    case 0x000CC808u:
        status = Bb_0CC808(m, r);
        break;
    case 0x000CCCBCu:
        status = Bb_0CCCBC(m, r);
        break;
    case 0x000CCD30u:
        status = Bb_0CCD30(m, r);
        break;
    default:
        return -1;
    }
    if (status < 0)
        return status;

    r->a[7] += 4u;                                     /* 0x0CC7F8-0x0CC7FA nop; rts */
    return 0;
}
