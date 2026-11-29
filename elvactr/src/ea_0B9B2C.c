/* ROM 0x0B9B2C: walk the 16-byte records at A0 while their first word is
 * non-negative and the running threshold (A5+0x1BC6 + 0xA8) does not exceed
 * word +4; each step stores -1 at A5-0x862. */
#include "ea_auto.h"

int Ea_0B9B2C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t d0 = r->d[0];
    uint16_t w;

    w = (uint16_t)(rd16(m, a5 + 0x1BC6u) + 0x00A8u);    /* 0x0B9B2C move.w / 0x0B9B30 addi.w */
    for (;;) {
        if ((int16_t)rd16(m, a0) < 0)                   /* 0x0B9B34 tst.w (a0) / 0x0B9B36 blt */
            break;
        if ((int16_t)w > (int16_t)rd16(m, a0 + 0x0004u)) /* 0x0B9B38 cmp.w $4(a0),d0 / 0x0B9B3C bgt */
            break;
        a0 += 0x0010u;                                  /* 0x0B9B3E lea $10(a0),a0 */
        wr16(m, a5 - 0x0862u, 0xFFFFu);                 /* 0x0B9B42 move.w #$ffff,-$862(a5) */
    }
    r->d[0] = (d0 & 0xFFFF0000u) | (uint32_t)w;
    r->a[0] = a0;
    r->a[7] += 4u;                                      /* 0x0B9B4A rts */
    return 0;
}
