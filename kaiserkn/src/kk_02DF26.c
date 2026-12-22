/* ROM 0x02DF26: AI attack/wait routine; rolls PRNG via Kk_001FFA, sets A2+0x58 to 4 or 5, enters 0x02AA22 wait loop (yielding 1 frame via 0x02A8A2 -> 0x000A86). */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02DF26(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02DF36u: goto L_02DF36;
    case 0x02DF44u: goto L_02DF44;
    case 0x02DF56u: goto L_02DF56;
    case 0x02DF62u: goto L_02DF62;
    default: break;
    }
    CALL(Kk_001FFA, 0x001FFAu, 0x02DF2Au);                           /* 0x02DF26 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 1u));           /* 0x02DF2A andi.w #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 4u));           /* 0x02DF2E addq.w #$4, d0 */
    CALL(Kk_02AA22, 0x02AA22u, 0x02DF36u);                           /* 0x02DF30 jsr $2aa22.l */
L_02DF36:
    if ((int16_t)rd16(m, r->a[2] + 8u) >= 0x50) goto L_02DF4C;       /* 0x02DF36 cmpi.w #$50, $8(a2) ; 0x02DF3C bge.b $2df4c */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02DF44u);                           /* 0x02DF3E jsr $2a8a2.l */
L_02DF44:
    if ((int32_t)r->d[7] >= 0) { r->pc = 0x02D4D8u; return 0; }      /* 0x02DF44 tst.l d7 ; 0x02DF46 bpl.w $2d4d8 */
    goto L_02DF36;                                                   /* 0x02DF4A bra.b $2df36 */
L_02DF4C:
    r->d[0] = set_word(r->d[0], 0x2Cu);                              /* 0x02DF4C move.w #$2c, d0 */
    CALL(Kk_02A9E0, 0x02A9E0u, 0x02DF56u);                           /* 0x02DF50 jsr $2a9e0.l */
L_02DF56:
    if ((int32_t)r->d[7] >= 0) { r->pc = 0x02D4D8u; return 0; }      /* 0x02DF56 tst.l d7 ; 0x02DF58 bpl.w $2d4d8 */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02DF62u);                           /* 0x02DF5C jsr $2a8a2.l */
L_02DF62:
    goto L_02DF56;                                                   /* 0x02DF62 bra.b $2df56 */
}
