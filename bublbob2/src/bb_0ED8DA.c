/* ROM 0x0ED8DA: age the 64 timed flags at A5-0x7D5C (16 bytes apart): an
 * active one (byte 0) is cleared when its countdown +2 goes negative. */
#include "bb_auto.h"

int Bb_0ED8DA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[5] - 0x7D5Cu;
    int i;

    for (i = 0; i < 64; i++) {                 /* 0x0ED8DE moveq #$3f,d7 ... dbra */
        if (rd8(m, a0) != 0u) {                /* 0x0ED8E0 */
            uint8_t t = (uint8_t)(rd8(m, a0 + 2u) - 1u);

            wr8(m, a0 + 2u, t);                /* 0x0ED8E4 subq.b #1 ; bpl */
            if (t & 0x80u)
                wr8(m, a0, 0u);                /* 0x0ED8EA */
        }
        a0 += 0x10u;                           /* 0x0ED8EC */
    }
    r->d[7] = (r->d[7] & 0xFFFF0000u) | 0xFFFFu;
    r->a[0] = a0;
    r->a[7] += 4u;                             /* 0x0ED8F4 rts */
    return 0;
}
