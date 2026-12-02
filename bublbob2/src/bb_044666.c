/* ROM 0x044666: set bubble A6 to bursting state 6, step animation twice, and free if done. */
#include "bb_auto.h"

int Bb_044666(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    wr8(m, a6 + 0x2Bu, 6u);                                              /* 0x044666 */
    wr32(m, a6 + 0x38u, 0x045064u);                                      /* 0x04466C */
    wr16(m, a6 + 0x3Eu, 0xFFFFu);                                        /* 0x044674 */
    wr16(m, a6 + 0x3Cu, 0u);                                             /* 0x04467A */
    push_long(m, r, a6);                                                 /* 0x044680 */
    push_long(m, r, 0x044686u);                                          /* 0x044682 bsr.w 0x0431AE */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                                       /* 0x044686 */
    push_long(m, r, a6);                                                 /* 0x04468A */
    push_long(m, r, 0x044690u);                                          /* 0x04468C bsr.w 0x0431AE */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                                       /* 0x044690 */
    if (rd8(m, a6 + 2u) & 0x80u) {                                       /* 0x044694-0x04469A */
        /* 0x04469C (no capture reaches it yet, not counted) */
        wr16(m, r->a[5] + 0x35Au, (uint16_t)(rd16(m, r->a[5] + 0x35Au) - 1u));
        wr8(m, a6, rd8(m, a6) & (uint8_t)~0x80u);
    }
    r->a[7] += 4u;                                                       /* 0x0446A4 rts */
    return 0;
}
