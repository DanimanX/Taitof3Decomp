/* ROM 0x0C94C4: assign target player pointers from 0x0C9B78[A1[i]] to +0x7C of active enemies (16 slots from A0). */
#include "bb_auto.h"

int Bb_0C94C4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a1 = r->a[1], a5 = r->a[5];
    uint32_t d1 = 0u;                          /* 0x0C94C4 moveq #0, d1 */
    uint16_t d0 = 0x000Fu;                     /* 0x0C94C6 move.w #$f, d0 */

    do {
        if (rd8(m, a0) & 0x80u) {              /* 0x0C94CA-0x0C94CE */
            d1 = (d1 & 0xFFFFFF00u) | rd8(m, a1); /* 0x0C94D0 */
            if ((int8_t)d1 < 0) {              /* 0x0C94D2-0x0C94D4 */
                a1 = a5 + 0x6EA6u;             /* 0x0C94D6 */
                d1 = (d1 & 0xFFFFFF00u) | rd8(m, a1); /* 0x0C94DA */
            }
            wr32(m, a0 + 0x7Cu, rd32(m, 0x000C9B78u + (uint32_t)((int32_t)(int16_t)d1 * 4))); /* 0x0C94DC */
            a1 += 1u;                          /* 0x0C94E6 */
        }
        a0 += 0x80u;                           /* 0x0C94EA */
        d0 = (uint16_t)(d0 - 1u);              /* 0x0C94EE dbra */
    } while (d0 != 0xFFFFu);

    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                             /* 0x0C94F2 rts */
    return 0;
}
