/* ROM 0x002032: D0.l = D0.l / D1.w, unsigned, with a 32-bit quotient. Nothing known calls it. */
#include "kk_auto.h"

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_002032(const f3mem_t *m, f3regs_t *r)
{
    uint32_t dv = (uint16_t)r->d[1], n, q;

    push_word(m, r, (uint16_t)r->d[0]);                              /* 0x002032 move.w d0, -(a7) */
    n = r->d[0] >> 16;                                               /* 0x002034 clr.w d0 ; 0x002036 swap d0 */
    q = n / dv;                                                      /* 0x002038 divu.w d1, d0 */
    r->d[1] = (q << 16) | dv;                                        /* 0x00203A swap d1 ; 0x00203C move.w d0, d1 ; 0x00203E swap d1 */
    n = ((n % dv) << 16) | rd16(m, r->a[7]);                         /* 0x002040 move.w (a7)+, d0 */
    r->a[7] += 2u;
    r->d[0] = n / dv;                                                /* 0x002042 divu.w d1, d0 ; 0x002044 swap d0 ; 0x002046 clr.w d0 ; 0x002048 swap d0 */
    r->d[1] &= 0xFFFF0000u;                                          /* 0x00204A clr.w d1 */
    r->d[0] += r->d[1];                                              /* 0x00204C add.l d1, d0 */
    return rts(m, r);                                                /* 0x00204E rts */
}
