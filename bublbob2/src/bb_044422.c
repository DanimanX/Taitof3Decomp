/* ROM 0x044422: (mid-function entry) restart an object's animation script,
 * step it twice through 0x0431AE, and retire it when bit 7 of +2 is set.
 * Fixed (Codewhale, stack check): bsr.w return addresses corrected (4-byte bsr: +2).
 */

#include "bb_auto.h"

int Bb_044422(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0x0Eu;   /* 0x044422 ori.b #$E,D0 */
    r->d[0] = 0u;                                /* 0x044426 moveq #0,D0 */
    wr8(m, a6 + 0x2Bu, 6u);                      /* 0x044428 move.b #6,$2B(A6) */
    wr32(m, a6 + 0x38u, 0x045064u);              /* 0x04442E move.l #$45064,$38(A6) */
    wr16(m, a6 + 0x3Eu, 0xFFFFu);                /* 0x044436 move.w #$FFFF,$3E(A6) */
    wr16(m, a6 + 0x3Cu, 0u);                     /* 0x04443C move.w #0,$3C(A6) */
    push_long(m, r, a6);                         /* 0x044442 pea.l (A6) */
    push_long(m, r, 0x044448u);                  /* 0x044444 bsr.w $431AE */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                               /* 0x044448 adda.w #4,A7 */
    push_long(m, r, a6);                         /* 0x04444C pea.l (A6) */
    push_long(m, r, 0x044452u);                  /* 0x04444E bsr.w $431AE */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                               /* 0x044452 adda.w #4,A7 */
    if (rd8(m, a6 + 2u) & 0x80u) {               /* 0x044456 btst.b #7,$2(A6) */
        wr16(m, a5 + 0x35Au, (uint16_t)(rd16(m, a5 + 0x35Au) - 1u)); /* 0x04445E subq.w */
        wr8(m, a6, (uint8_t)(rd8(m, a6) & ~0x80u)); /* 0x044462 bclr.b #7,(A6) */
    }
    r->a[7] += 4u;                               /* 0x044466 rts */
    return 0;
}
