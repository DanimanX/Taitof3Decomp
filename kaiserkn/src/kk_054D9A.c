/* ROM 0x054D9A: call Kk_054D64 with A0=0x61172C, D0=9, D1=0x13 */
#include "kk_auto.h"

int Kk_054D9A(const f3mem_t *m, f3regs_t *r)
{
    /* 0x054D9A: movea.l #$61172C, A0 */
    r->a[0] = 0x0061172Cu;

    /* 0x054DA0: move.w #$9, D0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0009u;

    /* 0x054DA4: move.w #$13, D1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0013u;

    /* 0x054DA8: jsr $54D64 */
    push_long(m, r, 0x054DAEu);
    Kk_054D64(m, r);

    /* 0x054DAE: rts */
    r->a[7] += 4u;
    return 0;
}
