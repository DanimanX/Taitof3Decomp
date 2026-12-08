/* ROM 0x095092: count how many of the 12 signed words at A4+0xA0 (stride $1E) are >= 0. */
#include "gl_auto.h"

int Gl_095092(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[4] + 0x000000A0u;   /* 095092 lea.l $a0(a4),a0 */
    uint32_t d0 = 0u;                       /* 095096 moveq #$0,d0 */
    uint32_t d1;
    uint16_t c;
    int16_t v;

    /* 095098 move.w #$b,d1 : only the low word is loaded, the high word is kept */
    d1 = (r->d[1] & 0xFFFF0000u) | 0x000Bu;

    for (;;) {
        /* 09509C tst.w (a0) */
        v = (int16_t)rd16(m, a0);

        /* 09509E bmi.b $950A2 */
        if (v >= 0) {
            /* 0950A0 addq.w #$1,d0 */
            d0 = (d0 + 1u) & 0xFFFFu;
        }

        /* 0950A2 lea.l $1e(a0),a0 */
        a0 += 0x0000001Eu;

        /* 0950A6 dbra d1,$9509C : decrement, loop while the result is not -1 */
        c = (uint16_t)(d1 - 1u);
        d1 = (d1 & 0xFFFF0000u) | c;
        if (c == 0xFFFFu) break;
    }

    r->a[0] = a0;
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] = sp + 4u;                      /* 0950AC rts */
    return 0;
}
