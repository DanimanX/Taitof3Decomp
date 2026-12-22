/* ROM 0x0017BC: drive coin meter 1 pulse state machine (4 frames high, 4 frames low)
 * using pending count A5-0x1E5C, phase A5-0x1E58, timer A5-0x1E54, output bit 2 of A5-0x1E7A. */
#include "kk_auto.h"

int Kk_0017BC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 - 0x1E5Cu) != 0u) {                 /* 0x0017BC tst.b -$1e5c(a5) ; 0x0017C0 beq.b $1806 */
        if (rd8(m, a5 - 0x1E58u) == 0u) {             /* 0x0017C2 tst.b -$1e58(a5) ; 0x0017C6 bne.b $17e6 */
            uint8_t cnt = (uint8_t)(rd8(m, a5 - 0x1E54u) + 1u); /* 0x0017C8 addq.b #1, -$1e54(a5) */
            wr8(m, a5 - 0x1E54u, cnt);
            if (cnt == 4u) {                          /* 0x0017CC cmpi.b #4, -$1e54(a5) ; 0x0017D2 beq.b $17dc */
                wr8(m, a5 - 0x1E58u, 1u);             /* 0x0017DC move.b #1, -$1e58(a5) */
                wr8(m, a5 - 0x1E54u, 0u);             /* 0x0017E2 clr.b -$1e54(a5) */
                /* falls through to 0x0017E6 */
            } else {
                wr8(m, a5 - 0x1E7Au,
                    (uint8_t)(rd8(m, a5 - 0x1E7Au) | (1u << 2))); /* 0x0017D4 bset.b #2, -$1e7a(a5) */
                r->a[7] += 4u;                        /* 0x0017DA bra $1806 -> rts */
                return 0;
            }
        }
        {
            uint8_t cnt = (uint8_t)(rd8(m, a5 - 0x1E54u) + 1u); /* 0x0017E6 addq.b #1, -$1e54(a5) */
            wr8(m, a5 - 0x1E54u, cnt);
            if (cnt == 4u) {                          /* 0x0017EA cmpi.b #4, -$1e54(a5) ; 0x0017F0 beq.b $17fa */
                wr8(m, a5 - 0x1E58u, 0u);             /* 0x0017FA clr.b -$1e58(a5) */
                wr8(m, a5 - 0x1E54u, 0u);             /* 0x0017FE clr.b -$1e54(a5) */
                wr8(m, a5 - 0x1E5Cu,
                    (uint8_t)(rd8(m, a5 - 0x1E5Cu) - 1u)); /* 0x001802 subq.b #1, -$1e5c(a5) */
            } else {
                wr8(m, a5 - 0x1E7Au,
                    (uint8_t)(rd8(m, a5 - 0x1E7Au) & ~(1u << 2))); /* 0x0017F2 bclr.b #2, -$1e7a(a5) ; 0x0017F8 bra.b $1806 */
            }
        }
    }
    r->a[7] += 4u;                                    /* 0x001806 rts */
    return 0;
}
