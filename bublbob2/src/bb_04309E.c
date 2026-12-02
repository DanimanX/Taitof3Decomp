/* ROM 0x04309E: start the chain-popping animation on bubble A6 and free it if finished. */
#include "bb_auto.h"

int Bb_04309E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    wr8(m, a6 + 0x0Eu, 0u);                                              /* 0x04309E */
    r->d[0] = 0u;                                                        /* 0x0430A4 moveq #0,d0 */
    wr8(m, a6 + 0x2Bu, 6u);                                              /* 0x0430A6 */
    wr32(m, a6 + 0x38u, 0x045064u);                                      /* 0x0430AC */
    wr16(m, a6 + 0x3Eu, 0xFFFFu);                                        /* 0x0430B4 */
    wr16(m, a6 + 0x3Cu, 0u);                                             /* 0x0430BA */
    push_long(m, r, a6);                                                 /* 0x0430C0 */
    push_long(m, r, 0x0430C6u);                                          /* 0x0430C2 bsr.w 0x0431AE */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                                       /* 0x0430C6 */
    push_long(m, r, a6);                                                 /* 0x0430CA */
    push_long(m, r, 0x0430D0u);                                          /* 0x0430CC bsr.w 0x0431AE */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                                       /* 0x0430D0 */
    if (rd8(m, a6 + 2u) & 0x80u) {                                       /* 0x0430D4-0x0430DA */
        /* 0x0430DC (no capture reaches it yet, not counted) */
        wr8(m, a6, rd8(m, a6) & (uint8_t)~0x80u);
        wr16(m, r->a[5] + 0x35Au, (uint16_t)(rd16(m, r->a[5] + 0x35Au) - 1u));
    }
    r->a[7] += 4u;                                                       /* 0x0430E4 rts */
    return 0;
}
