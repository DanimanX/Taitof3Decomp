/* ROM 0x044766: effect-vs-player case 1 handler (hit player A4, set mode 2, play sound)
 * finishing via the player loop tail 0x0448C4. */
#include "bb_auto.h"

int Bb_044766(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4];
    uint16_t d4w = (uint16_t)r->d[4];

    for (;;) {
        wr16(m, a4 + 0x58u, 2u);                                         /* 0x044766 */
        push_long(m, r, a4);                                             /* 0x04476C */
        push_word(m, r, 0u);                                             /* 0x04476E */
        push_long(m, r, 0x044778u);                                      /* 0x044772 jsr 0x01BE54 */
        if (Bb_01BE54(m, r) < 0)
            return -1;
        r->a[7] += 6u;                                                   /* 0x044778 */
        if (rd8(m, a5 + 0x21Cu) == 0u || rd8(m, a5 - 0x326Bu) == 2u) {   /* 0x04477C-0x044788 */
            push_word(m, r, rd16(m, a4 + 0x7Au) == 0u ? 0x0Cu : 0x2Cu);  /* 0x04478A-0x044796 */
            push_long(m, r, 0x0447A0u);                                  /* 0x04479A jsr 0x0F42E6 */
            if (Bb_0F42E6(m, r) < 0)
                return -1;
            r->a[7] += 2u;                                               /* 0x0447A0 */
        }
        r->d[3] += 1u;                                                   /* 0x0448C4 */
        a4 += 0x80u;                                                     /* 0x0448C6 */
        r->a[4] = a4;
        d4w = (uint16_t)(d4w - 1u);                                      /* 0x0448CA dbra d4 */
        r->d[4] = (r->d[4] & 0xFFFF0000u) | d4w;
        if (d4w == 0xFFFFu)
            break;
        /* 0x0446EE (no capture reaches it yet, not counted) */
        return -1;
    }
    r->a[7] += 4u;                                                       /* 0x0448CE rts */
    return 0;
}
