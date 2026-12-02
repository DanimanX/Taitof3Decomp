/* ROM 0x043F5E: start the burst animation for special bubble A6 and spawn its effect if done. */
#include "bb_auto.h"

int Bb_043F5E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    wr8(m, a6 + 0x0Eu, 0u);                                              /* 0x043F5E */
    wr8(m, a6 + 0x2Bu, 6u);                                              /* 0x043F64 */
    wr32(m, a6 + 0x38u, 0x045064u);                                      /* 0x043F6A */
    wr16(m, a6 + 0x3Eu, 0xFFFFu);                                        /* 0x043F72 */
    wr16(m, a6 + 0x3Cu, 0u);                                             /* 0x043F78 */
    push_long(m, r, a6);                                                 /* 0x043F7E */
    push_long(m, r, 0x043F84u);                                          /* 0x043F80 bsr.w 0x0431AE */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                                       /* 0x043F84 */
    push_long(m, r, a6);                                                 /* 0x043F88 */
    push_long(m, r, 0x043F8Eu);                                          /* 0x043F8A bsr.w 0x0431AE */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                                       /* 0x043F8E */
    if (rd8(m, a6 + 2u) & 0x80u) {                                       /* 0x043F92-0x043F98 */
        /* 0x043F9A (no capture reaches it yet, not counted) */
        return -1;
    }
    r->a[7] += 4u;                                                       /* 0x043FCE rts */
    return 0;
}
