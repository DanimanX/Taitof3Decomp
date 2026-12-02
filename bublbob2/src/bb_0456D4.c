/* ROM 0x0456D4: round timers: the "hurry up" countdown A5+0x49E ends with
 * 0x0A9B02 and, on the boss stage (A5+0xF8 == A5+0x1E2), a bonus item for
 * each player in play (0x0AA0FC); the blink timer A5+0x49C shows the HUD
 * flag bit 2 of A5-0x7158 in the 2-player attract mode. The flag is always
 * off on the boss stage and on round 0x15. */
#include "bb_auto.h"

int Bb_0456D4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = a5 - 0x7158u;
    uint16_t t;

    r->a[6] = a6;                              /* 0x0456D4 */
    wr8(m, a6, (uint8_t)(rd8(m, a6) & ~0x04u)); /* 0x0456D8 */
    t = rd16(m, a5 + 0x49Eu);
    if (t != 0u) {                             /* 0x0456DC */
        wr16(m, a5 + 0x49Eu, (uint16_t)(t - 1u)); /* 0x0456E2 subq.w #1 ; bne */
        if ((uint16_t)(t - 1u) == 0u)
            return -1;                         /* 0x0456E8 jsr 0x0A9B02 ... 0x045724: not translated yet */
    } else {
        t = rd16(m, a5 + 0x49Cu);
        if (t != 0u) {                         /* 0x045726 */
            wr16(m, a5 + 0x49Cu, (uint16_t)(t - 1u)); /* 0x04572C */
            if (rd8(m, a5 - 0x326Bu) == 2u)    /* 0x045730 */
                wr8(m, a6, (uint8_t)(rd8(m, a6) | 0x04u)); /* 0x045738 */
        }
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 + 0xF8u); /* 0x04573C */
    if (rd16(m, a5 + 0xF8u) == rd16(m, a5 + 0x1E2u) || rd16(m, a5 + 0xF6u) == 0x15u) /* 0x045740-0x045746 */
        wr8(m, a6, (uint8_t)(rd8(m, a6) & ~0x04u)); /* 0x04574E */
    r->a[7] += 4u;                             /* 0x045752 rts */
    return 0;
}
