/* ROM 0x02C208: AI range-approach check via Kk_02AC20 (0x003C00E0), then PRNG & 3 check to exit to 0x02C068. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02C208(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02C218u: goto L_02C218;
    case 0x02C22Cu: goto L_02C22C;
    default: break;
    }
    r->d[0] = set_word(r->d[0], 0x3Cu);                              /* 0x02C208 move.w #$3c, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x02C20C swap d0 */
    r->d[0] = set_word(r->d[0], 0xE0u);                              /* 0x02C20E move.w #$e0, d0 */
    CALL(Kk_02AC20, 0x02AC20u, 0x02C218u);                           /* 0x02C212 jsr $2ac20.l */
L_02C218:
    if (r->d[0] == 0u) { r->pc = 0x02C068u; return 0; }              /* 0x02C218 beq.w $2c068 */
L_02C21C:
    CALL(Kk_001FFA, 0x001FFAu, 0x02C220u);                           /* 0x02C21C jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));           /* 0x02C220 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) { r->pc = 0x02C068u; return 0; }    /* 0x02C224 beq.w $2c068 */
    CALL(Kk_02C378, 0x02C378u, 0x02C22Cu);                           /* 0x02C228 jsr $2c378(pc) */
L_02C22C:
    goto L_02C21C;                                                   /* 0x02C22C bra.b $2c21c */
}
