/* ROM 0x0B6F9C: write the currently selected name-entry character into the high-score slot. */
#include "pb_auto.h"

int Pb_0B6F9C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t d0;
    uint16_t w;

    push_long(m, r, a1);                                /* 0x0B6F9C movem.l a1,-(a7) */

    w = (uint16_t)(((uint16_t)rd8(m, 0x0041F870u) - 1u) << 4); /* 0x0B6FA0..0x0B6FAC */
    a1 += (uint32_t)(int32_t)(int16_t)w;                /* 0x0B6FAE */

    w = (uint16_t)((uint16_t)rd8(m, 0x0041F86Fu) + 5u); /* 0x0B6FB0..0x0B6FB8 */
    a1 += (uint32_t)(int32_t)(int16_t)w;                /* 0x0B6FBC */

    w = (uint16_t)rd8(m, 0x0041F86Eu);                  /* 0x0B6FBE..0x0B6FC0 */
    d0 = (uint32_t)rd8(m, 0x000B6F2Eu + (uint32_t)(int32_t)(int16_t)w); /* 0x0B6FC6 */
    wr8(m, a1, (uint8_t)d0);                            /* 0x0B6FCC */

    r->d[0] = d0;
    r->a[1] = rd32(m, r->a[7]);                         /* 0x0B6FCE movem.l (a7)+,a1 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                      /* 0x0B6FD2 rts */
    return 0;
}
