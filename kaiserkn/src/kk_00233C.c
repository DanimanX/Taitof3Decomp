/* ROM 0x00233C: unsigned 16-bit divide D4/D7; if remainder is zero, copy low byte of D5 to D6 */
#include "kk_auto.h"

int Kk_00233C(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    uint32_t d4 = r->d[4];
    uint32_t d7 = r->d[7];
    uint32_t d5 = r->d[5];
    uint32_t d6 = r->d[6];
    uint32_t a0 = r->a[0];

    /* 0x00233C  divu.w d7, d4 */
    {
        uint32_t dividend = d4;
        uint32_t divisor  = d7 & 0xFFFFu;
        if (divisor != 0u) {
            uint32_t q = dividend / divisor;
            uint32_t rem = dividend % divisor;
            if (q <= 0xFFFFu) {
                d4 = (rem << 16) | (q & 0xFFFFu);
            }
            /* overflow: D4 unchanged */
        }
    }

    /* 0x00233E  bne.b $2344 — branch if remainder != 0 (Z flag from divu) */
    if ((d4 & 0xFFFF0000u) != 0u) {
        /* 0x002344  rts — skip the move.b */
    } else {
        /* 0x002340  move.b d5, d6 — low byte only */
        d6 = (d6 & 0xFFFFFF00u) | (d5 & 0xFFu);
        /* 0x002342  bra.b $234C */
    }

    /* 0x00234C  rts */
    r->d[4] = d4;
    r->d[6] = d6;
    r->a[0] = a0 - 2u;
    r->a[7] = r->a[7] + 4u;
    return 0;
}
