/* ROM 0x001BBA: trigger coin meter / lockout pulse every 6 frames while
 * pending count A5-0x1E50 is nonzero, using timer A5-0x1E4F and flag A5-0x1E4E. */
#include "kk_auto.h"

int Kk_001BBA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 - 0x1E50u) != 0u) {                 /* 0x001BBA tst.b -$1e50(a5) ; 0x001BBE beq.b $1bda */
        uint8_t t = rd8(m, a5 - 0x1E4Fu);             /* 0x001BC0 tst.b -$1e4f(a5) */
        if (t == 0u) {                                /* 0x001BC4 bne.b $1bd6 */
            wr8(m, a5 - 0x1E4Fu, 5u);                 /* 0x001BC6 move.b #5, -$1e4f(a5) */
            wr8(m, a5 - 0x1E50u,
                (uint8_t)(rd8(m, a5 - 0x1E50u) - 1u)); /* 0x001BCC subq.b #1, -$1e50(a5) */
            wr8(m, a5 - 0x1E4Eu, 0xFFu);              /* 0x001BD0 st.b -$1e4e(a5) */
        } else {
            wr8(m, a5 - 0x1E4Fu, (uint8_t)(t - 1u));  /* 0x001BD6 subq.b #1, -$1e4f(a5) */
        }
    }
    r->a[7] += 4u;                                    /* 0x001BD4 / 0x001BDA rts */
    return 0;
}
