/* ROM 0x02EA26: call Kk_02A770 and draw RNG via Kk_001FFA until (D0 & 3) != 0, shift left 3, then call Kk_02AB1E (yields at 0x000A86 via 0x02A8A2). */
#include "kk_auto.h"

int Kk_02EA26(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;

    for (;;) {
        push_long(m, r, 0x0002EA2Cu);                              /* 0x02EA26 jsr $2a770.l */
        if (Kk_02A770(m, r) < 0) return -1;

        push_long(m, r, 0x0002EA30u);                              /* 0x02EA2C jsr $1ffa.w */
        if (Kk_001FFA(m, r) < 0) return -1;

        d0w = (uint16_t)(r->d[0] & 0x0003u);                       /* 0x02EA30 andi.w #$3, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w != 0u) {                                           /* 0x02EA34 beq.b $2ea26 */
            break;
        }
    }

    d0w = (uint16_t)(d0w << 3);                                    /* 0x02EA36 lsl.w #$3, d0 */
    r->d[0] = set_word(r->d[0], d0w);

    push_long(m, r, 0x0002EA3Eu);                                  /* 0x02EA38 jsr $2ab1e.l */
    r->pc = 0x02AB1Eu;
    return Kk_02AB1E(m, r);                                        /* yields at 0x000A86 via 0x02A8A2 */
}
