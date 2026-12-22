/* ROM 0x02C1C0: roll PRNG stride for Kk_02AC20 (0x00s000E0), test Kk_02AE04 trigger, and branch on PRNG to 0x02C068 or yielding attack helpers. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02C1C0(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02C1D8u: goto L_02C1D8;
    case 0x02C1F4u: goto L_02C1F4;
    case 0x02C1F8u: goto L_02C1F8;
    case 0x02C204u: goto L_02C204;
    case 0x02C22Cu: goto L_02C22C;
    default: break;
    }
L_02C1C0:
    CALL(Kk_001FFA, 0x001FFAu, 0x02C1C4u);                           /* 0x02C1C0 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));           /* 0x02C1C4 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_02C1C0;                      /* 0x02C1C8 beq.b $2c1c0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] << 3));           /* 0x02C1CA lsl.w #$3, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x02C1CC swap d0 */
    r->d[0] = set_word(r->d[0], 0xE0u);                              /* 0x02C1CE move.w #$e0, d0 */
    CALL(Kk_02AC20, 0x02AC20u, 0x02C1D8u);                           /* 0x02C1D2 jsr $2ac20.l */
L_02C1D8:
    CALL(Kk_02AE04, 0x02AE04u, 0x02C1DEu);                           /* 0x02C1D8 jsr $2ae04.l */
    if ((uint16_t)r->d[0] == 0u) { r->pc = 0x02C068u; return 0; }    /* 0x02C1DE beq.w $2c068 */
    CALL(Kk_001FFA, 0x001FFAu, 0x02C1E6u);                           /* 0x02C1E2 jsr $1ffa.w */
    if ((int16_t)r->d[0] < 0) goto L_02C21C;                         /* 0x02C1E6 bmi.b $2c21c */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));           /* 0x02C1E8 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] != 0u) { r->pc = 0x02C068u; return 0; }    /* 0x02C1EC bne.w $2c068 */
    CALL(Kk_02C400, 0x02C400u, 0x02C1F4u);                           /* 0x02C1F0 jsr $2c400(pc) */
L_02C1F4:
    CALL(Kk_001FFA, 0x001FFAu, 0x02C1F8u);                           /* 0x02C1F4 jsr $1ffa.w */
L_02C1F8:
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));           /* 0x02C1F8 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] != 0u) { r->pc = 0x02C068u; return 0; }    /* 0x02C1FC bne.w $2c068 */
    CALL(Kk_02C3B6, 0x02C3B6u, 0x02C204u);                           /* 0x02C200 jsr $2c3b6(pc) */
L_02C204:
    r->pc = 0x02C068u; return 0;                                     /* 0x02C204 bra.w $2c068 */
L_02C21C:
    CALL(Kk_001FFA, 0x001FFAu, 0x02C220u);                           /* 0x02C21C jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));           /* 0x02C220 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) { r->pc = 0x02C068u; return 0; }    /* 0x02C224 beq.w $2c068 */
    CALL(Kk_02C378, 0x02C378u, 0x02C22Cu);                           /* 0x02C228 jsr $2c378(pc) */
L_02C22C:
    goto L_02C21C;                                                   /* 0x02C22C bra.b $2c21c */
}
