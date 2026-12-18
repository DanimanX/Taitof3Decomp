/* ROM 0x00BEC6: decrement (A1); if negative, advance +2(A1) and fall through to Kk_00BED0. */
#include "kk_auto.h"

int Kk_00BEC6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint8_t v = (uint8_t)(rd8(m, a1) - 1u);           /* 0x00BEC6 subq.b #$1, (a1) */

    wr8(m, a1, v);
    if ((v & 0x80u) == 0u) {                          /* 0x00BEC8 bmi.b $becc */
        r->a[7] += 4u;                                /* 0x00BECA rts */
        return 0;
    }

    wr8(m, a1 + 2u, (uint8_t)(rd8(m, a1 + 2u) + 1u)); /* 0x00BECC addq.b #$1, $2(a1) */
    return Kk_00BED0(m, r);                           /* 0x00BED0 fallthrough */
}
