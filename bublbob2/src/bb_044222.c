/* ROM 0x044222: advance bubble A6 animation twice from timer 0 and free it if finished. */
#include "bb_auto.h"

int Bb_044222(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    wr16(m, a6 + 0x3Cu, 0u);                                             /* 0x044222 */
    push_long(m, r, a6);                                                 /* 0x044228 */
    push_long(m, r, 0x04422Eu);                                          /* 0x04422A bsr.w 0x0431AE */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                                       /* 0x04422E */
    push_long(m, r, a6);                                                 /* 0x044232 */
    push_long(m, r, 0x044238u);                                          /* 0x044234 bsr.w 0x0431AE */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                                       /* 0x044238 */
    if (rd8(m, a6 + 2u) & 0x80u) {                                       /* 0x04423C-0x044242 */
        /* 0x044244 (no capture reaches it yet, not counted) */
        wr16(m, r->a[5] + 0x35Au, (uint16_t)(rd16(m, r->a[5] + 0x35Au) - 1u));
        wr8(m, a6, rd8(m, a6) & (uint8_t)~0x80u);
    }
    r->a[7] += 4u;                                                       /* 0x04424C rts */
    return 0;
}
