/* ROM 0x0CA8A2: update patrol direction +0x67 and target angles +0x68/+0x69; trigger turn (+0x6A = 1) on wall hit. */
#include "bb_auto.h"

int Bb_0CA8A2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (rd8(m, a6 + 0x6Au) == 0u) {                    /* 0x0CA8A2-0x0CA8A6 */
        uint8_t d0 = rd8(m, a6 + 0x64u);               /* 0x0CA8AA-0x0CA8AC */
        uint8_t h68 = rd8(m, a6 + 0x68u);
        uint8_t h69 = rd8(m, a6 + 0x69u);

        r->d[0] = d0;
        if (rd8(m, a6 + 0x67u) == 0u) {                /* 0x0CA8B0-0x0CA8B4 */
            if (h68 == 0x60u) {                        /* 0x0CA8B6-0x0CA8BC */
                if (d0 == h69) {                       /* 0x0CA8BE-0x0CA8C2 */
                    wr8(m, a6 + 0x67u, 1u);            /* 0x0CA8C4 */
                    wr8(m, a6 + 0x68u, d0);            /* 0x0CA8CA */
                    wr8(m, a6 + 0x69u, 0x60u);         /* 0x0CA8D0 */
                }
            } else if (h68 == 0xE0u && d0 == h69) {    /* 0x0CA8D8-0x0CA8E4 */
                wr8(m, a6 + 0x67u, 1u);                /* 0x0CA8E6 */
                wr8(m, a6 + 0x68u, d0);                /* 0x0CA8EC */
                wr8(m, a6 + 0x69u, 0xE0u);             /* 0x0CA8F2 */
            }
        } else {
            if (h68 == 0xA0u) {                        /* 0x0CA8FA-0x0CA900 */
                if (d0 == h69) {                       /* 0x0CA902-0x0CA906 */
                    wr8(m, a6 + 0x67u, 0u);            /* 0x0CA908 */
                    wr8(m, a6 + 0x68u, d0);            /* 0x0CA90C */
                    wr8(m, a6 + 0x69u, 0xA0u);         /* 0x0CA912 */
                }
            } else if (h68 == 0x20u && d0 == h69) {    /* 0x0CA91A-0x0CA926 */
                wr8(m, a6 + 0x67u, 0u);                /* 0x0CA928 */
                wr8(m, a6 + 0x68u, d0);                /* 0x0CA92C */
                wr8(m, a6 + 0x69u, 0x20u);             /* 0x0CA932 */
            }
        }
        if ((rd8(m, a6 + 1u) & 0x0Cu) != 0u)           /* 0x0CA938-0x0CA946 */
            wr8(m, a6 + 0x6Au, 1u);                    /* 0x0CA948 */
    }
    r->a[7] += 4u;                                     /* 0x0CA94E rts */
    return 0;
}
