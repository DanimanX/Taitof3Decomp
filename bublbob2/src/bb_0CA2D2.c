/* ROM 0x0CA2D2: when state +0x64 is zero and timer +0x6A reaches 0x1E, reset +0x6A and set +0x64 = 3. */
#include "bb_auto.h"

int Bb_0CA2D2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (rd8(m, a6 + 0x64u) == 0u &&                    /* 0x0CA2D2-0x0CA2D6 */
        rd8(m, a6 + 0x6Au) == 0x1Eu) {                 /* 0x0CA2D8-0x0CA2DE */
        wr8(m, a6 + 0x6Au, 0u);                        /* 0x0CA2E0 */
        wr8(m, a6 + 0x64u, 3u);                        /* 0x0CA2E4 */
    }
    r->a[7] += 4u;                                     /* 0x0CA2EA rts */
    return 0;
}
