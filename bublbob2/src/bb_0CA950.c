/* ROM 0x0CA950: two-phase turn animation for A6+0x6A: in phase 1 pick the next
 * sprite pair out of the 0x60/0xE0/0xA0/0x20 set (A6+0x68 depends on the
 * direction flag A6+0x67) and move to phase 2; phase 2/other returns, then
 * clear the phase when the frame cursor A6+0x64 reached the target A6+0x69. */
#include "bb_auto.h"

int Bb_0CA950(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (rd8(m, a6 + 0x6Au) == 0u) {            /* 0x0CA950 tst.b/beq: idle */
        r->a[7] += 4u;                          /* 0x0CA9CE rts */
        return 0;
    }
    if (rd8(m, a6 + 0x6Au) != 1u)               /* 0x0CA956 cmpi.b #1/bne */
        goto l_9c0;
    wr8(m, a6 + 0x6Au, 2u);                     /* 0x0CA95E */
    if (rd8(m, a6 + 0x67u) == 0u) {             /* 0x0CA964 tst.b/bne */
        if (rd8(m, a6 + 0x68u) == 0x60u) {      /* 0x0CA96A cmpi.b #$60 */
            wr8(m, a6 + 0x68u, 0xE0u);          /* 0x0CA972 */
            wr8(m, a6 + 0x69u, 0x20u);          /* 0x0CA978 */
            goto l_9c0;                         /* 0x0CA97E bra */
        }
        if (rd8(m, a6 + 0x68u) == 0xE0u) {      /* 0x0CA980 cmpi.b #$e0 */
            wr8(m, a6 + 0x68u, 0x60u);          /* 0x0CA988 */
            wr8(m, a6 + 0x69u, 0xA0u);          /* 0x0CA98E */
        }
    } else {
        if (rd8(m, a6 + 0x68u) == 0xA0u) {      /* 0x0CA996 cmpi.b #$a0 */
            wr8(m, a6 + 0x68u, 0x20u);          /* 0x0CA99E */
            wr8(m, a6 + 0x69u, 0xE0u);          /* 0x0CA9A4 */
            goto l_9c0;                         /* 0x0CA9AA bra */
        }
        if (rd8(m, a6 + 0x68u) == 0x20u) {      /* 0x0CA9AC cmpi.b #$20 */
            wr8(m, a6 + 0x68u, 0xA0u);          /* 0x0CA9B4 */
            wr8(m, a6 + 0x69u, 0x60u);          /* 0x0CA9BA */
        }
    }
l_9c0:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a6 + 0x64u); /* 0x0CA9C0 move.b */
    if ((uint8_t)r->d[0] == rd8(m, a6 + 0x69u)) /* 0x0CA9C4 cmp.b/bne */
        wr8(m, a6 + 0x6Au, 0u);                 /* 0x0CA9CA clr.b */
    r->a[7] += 4u;                              /* 0x0CA9CE rts */
    return 0;
}
