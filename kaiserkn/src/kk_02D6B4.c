/* ROM 0x02D6B4: AI task segment: call Kk_02A770 and Kk_001FFA until (D0.w & 3) != 0,
 * shift D0.w left by 3, then enter 0x02AB16 (sets A2+0x58=3, D1.w=D0.w) which yields 1 frame
 * at 0x000A86 via 0x02A8A2. */
#include "kk_auto.h"

int Kk_02D6B4(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;

    if (r->pc != 0x02D6B4u) {
        return -1;                  /* resumes inside 02A8A2 (no capture reaches it yet) */
    }

    for (;;) {
        push_long(m, r, 0x0002D6BAu);                               /* 0x02D6B4 jsr $2a770.l */
        if (Kk_02A770(m, r) < 0) {
            return -1;
        }
        push_long(m, r, 0x0002D6BEu);                               /* 0x02D6BA jsr $1ffa.w */
        if (Kk_001FFA(m, r) < 0) {
            return -1;
        }
        d0w = (uint16_t)(r->d[0] & 0x0003u);                        /* 0x02D6BE andi.w #$3, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w != 0u) {                                            /* 0x02D6C2 beq.b $2d6b4 */
            break;
        }
    }

    d0w = (uint16_t)(d0w << 3);                                     /* 0x02D6C4 lsl.w #$3, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    push_long(m, r, 0x0002D6CCu);                                   /* 0x02D6C6 jsr $2ab16.l */

    /* 0x02AB16: set A2+0x58 = 3, jump to 0x02AB48 -> D1.w = D0.w -> jsr 0x02A8A2 -> yield at 0x000A86 */
    wr16(m, r->a[2] + 0x58u, 0x0003u);                              /* 0x02AB16 move.w #$3, $58(a2) */
    r->d[1] = set_word(r->d[1], d0w);                               /* 0x02AB48 move.w d0, d1 */
    push_long(m, r, 0x0002AB4Eu);                                   /* 0x02AB4A jsr $2a8a2(pc) */
    push_word(m, r, 1u);                                            /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x0002A8AAu);                                   /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}
