/* ROM 0x00093C: merge player 1/2 join-state bitfields at A5-0x791C/-0x7908 and
 * bit 7 of A5-0x791A/-0x7906 into D6/D7, then store (D7 | D6) & 3 at A5-0x3269. */
#include "bb_auto.h"

int Bb_00093C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0;
    uint8_t d7;

    d0 = (uint32_t)((rd8(m, a5 - 0x791Cu) >> 5) & 3u); /* 0x00093C bfextu -$791c(a5){1:2}, d0 */
    r->d[0] = d0;
    if ((uint8_t)d0 == 3u) {                    /* 0x000942 cmpi.b #$3, d0 ; bne.b $96a */
        d0 = (uint32_t)((rd8(m, a5 - 0x7908u) >> 5) & 3u); /* 0x000948 bfextu -$7908(a5){1:2}, d0 */
        r->d[0] = d0;
        if ((uint8_t)d0 == 3u) {                /* 0x00094E cmpi.b #$3, d0 ; bne.b $96a */
            if (rd8(m, a5 - 0x791Au) & 0x80u) { /* 0x000954 btst.b #$7, -$791a(a5) ; beq.b $960 */
                r->d[6] = 1u;                   /* 0x00095C (no capture reaches it yet, not counted) */
            } else if (rd8(m, a5 - 0x7906u) & 0x80u) { /* 0x000960 btst.b #$7, -$7906(a5) ; beq.b $96a */
                r->d[6] = 0u;                   /* 0x000968 moveq #$0, d6 */
            }
        }
    }

    d7 = (uint8_t)(((uint8_t)r->d[7] | (uint8_t)r->d[6]) & 3u); /* 0x00096A-0x00096C or.b d6, d7 ; andi.b #$3, d7 */
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | d7;
    wr8(m, a5 - 0x3269u, d7);                   /* 0x000970 move.b d7, -$3269(a5) */

    r->a[7] += 4u;                              /* 0x000974 rts */
    return 0;
}
