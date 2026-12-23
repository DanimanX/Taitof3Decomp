/* ROM 0x02E9E4: draw nonzero RNG step (1..3) via Kk_001FFA, pack (step<<3)<<16 | 0xE0 into D0, call Kk_02AC20, and branch to 0x02E88C. */
#include "kk_auto.h"

int Kk_02E9E4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0;
    uint16_t d0w;

    if (r->pc == 0x02E9FCu) goto resume;                          /* the task comes back from the yield */

    for (;;) {
        push_long(m, r, 0x0002E9E8u);                              /* 0x02E9E4 jsr $1ffa.w */
        if (Kk_001FFA(m, r) < 0) return -1;
        d0w = (uint16_t)(r->d[0] & 0x0003u);                       /* 0x02E9E8 andi.w #$3, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w != 0u) {                                           /* 0x02E9EC beq.b $2e9e4 */
            break;
        }
    }

    d0w = (uint16_t)(d0w << 3);                                    /* 0x02E9EE lsl.w #$3, d0 */
    d0 = set_word(r->d[0], d0w);
    d0 = (d0 << 16) | (d0 >> 16);                                  /* 0x02E9F0 swap d0 */
    d0 = set_word(d0, 0x00E0u);                                    /* 0x02E9F2 move.w #$e0, d0 */
    r->d[0] = d0;

    push_long(m, r, 0x0002E9FCu);                                  /* 0x02E9F6 jsr $2ac20.l */
    if (Kk_02AC20(m, r) < 0) {
        /* 0x02AC2C -> 0x02ABB0 -> 0x02A8A2 -> 0x000A86 (no capture reaches it yet, not counted) */
        return -1;
    }
    if (r->pc == 0x000A86u) return 0;                              /* yielded inside the callee: the task resumes at 0x02E9FC */

resume:
    { r->pc = 0x02E88Cu; return 0; }                                                      /* 0x02E9FC bra.w $2e88c (stack untouched) */
}
