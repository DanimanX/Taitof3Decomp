/* ROM 0x015AEC: type 0 collision handler: walls into the spare x A5+0x210
 * (0x015FD4) and floor/ceiling into the spare y A5+0x212 (0x016152), then the
 * object position takes the spare value when the hit flag says so. */
#include "bb_auto.h"

int Bb_015AEC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    push_long(m, r, 0x00015AF0u);               /* 0x015AEC bsr.w 0x015FD4 */
    if (Bb_015FD4(m, r) < 0)
        return -1;
    push_long(m, r, 0x00015AF4u);               /* 0x015AF0 bsr.w 0x016152 */
    if (Bb_016152(m, r) < 0)
        return -1;
    if (rd8(m, a6 + 1u) & 0x02u)                /* 0x015AF4 btst #1,$1(a6) ; 0x015AFA beq.s */
        wr16(m, a6 + 6u, rd16(m, r->a[5] + 0x210u)); /* 0x015AFC move.w $210(a5),$6(a6) */
    if (rd8(m, a6 + 1u) & 0x01u)                /* 0x015B02 btst #0,$1(a6) ; 0x015B08 beq.s */
        wr16(m, a6 + 0x0Au, rd16(m, r->a[5] + 0x212u)); /* 0x015B0A move.w $212(a5),$A(a6) */
    r->a[7] += 4u;                              /* 0x015B10 rts */
    return 0;
}
