/* ROM 0x001808: drive coin meter 2 pulse state machine (4 frames high, 4 frames low)
 * using pending count A5-0x1E5B, phase A5-0x1E57, timer A5-0x1E53, output bit 3 of A5-0x1E7A. */
#include "kk_auto.h"

int Kk_001808(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 - 0x1E5Bu) != 0u) {                 /* 0x001808..0x00180C tst.b -$1e5b(a5), beq $1852 */
        if (rd8(m, a5 - 0x1E57u) == 0u) {             /* 0x00180E..0x001812 tst.b -$1e57(a5), bne $1832 */
            uint8_t cnt = (uint8_t)(rd8(m, a5 - 0x1E53u) + 1u); /* 0x001814 addq.b #1, -$1e53(a5) */
            wr8(m, a5 - 0x1E53u, cnt);
            if (cnt == 4u) {                          /* 0x001818..0x00181E cmpi.b #4, -$1e53(a5), beq $1828 */
                wr8(m, a5 - 0x1E57u, 1u);             /* 0x001828 move.b #1, -$1e57(a5) */
                wr8(m, a5 - 0x1E53u, 0u);             /* 0x00182E clr.b -$1e53(a5) */
                /* falls through to 0x001832 */
            } else {
                wr8(m, a5 - 0x1E7Au,
                    (uint8_t)(rd8(m, a5 - 0x1E7Au) | (1u << 3))); /* 0x001820 bset.b #3, -$1e7a(a5) */
                r->a[7] += 4u;                        /* 0x001826 bra $1852 -> rts */
                return 0;
            }
        }
        {
            uint8_t cnt = (uint8_t)(rd8(m, a5 - 0x1E53u) + 1u); /* 0x001832 addq.b #1, -$1e53(a5) */
            wr8(m, a5 - 0x1E53u, cnt);
            if (cnt == 4u) {                          /* 0x001836 cmpi.b #4, -$1e53(a5) */
                wr8(m, a5 - 0x1E57u, 0u);             /* 0x001846 clr.b -$1e57(a5) */
                wr8(m, a5 - 0x1E53u, 0u);             /* 0x00184A clr.b -$1e53(a5) */
                wr8(m, a5 - 0x1E5Bu,
                    (uint8_t)(rd8(m, a5 - 0x1E5Bu) - 1u)); /* 0x00184E subq.b #1, -$1e5b(a5), beq $1852 */
            } else {
                wr8(m, a5 - 0x1E7Au,
                    (uint8_t)(rd8(m, a5 - 0x1E7Au) & ~(1u << 3))); /* 0x00183E bclr.b #3, -$1e7a(a5) */
            }
        }
    }
    r->a[7] += 4u;                                    /* 0x001852 rts */
    return 0;
}
