/* ROM 0x02B850: CPU AI handler (entry 0x20 of the dispatch table at 0x02B5DC,
 * reached by jmp (a0) from 0x02B6B4): pick action 4 or 5 at random
 * (PRNG 0x001FFA & 1, +4), start it with 0x02AA22 (store it in $58(a2) and
 * wait up to 8 frames through 0x02A8A2) and then step frames until the
 * fighter's y word $8(a2) reaches 0x50, then request action 0x2C via
 * 0x02A9E0. Task code: the segment from the entry ends at the first frame
 * yield, jsr $A86 inside 0x02A8A2 (0x02A8A6). The rest of the handler runs
 * after that yield (resume point 0x02A8AA, shared by every AI handler). */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02B850(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02B860u: goto L_02B860;
    case 0x02B86Eu: goto L_02B86E;
    case 0x02B880u: goto L_02B880;
    case 0x02B88Cu: goto L_02B88C;
    default: break;
    }
    CALL(Kk_001FFA, 0x001FFAu, 0x02B854u);                           /* 0x02B850 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 1u));           /* 0x02B854 andi.w #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 4u));           /* 0x02B858 addq.w #$4, d0 */
    CALL(Kk_02AA22, 0x02AA22u, 0x02B860u);                           /* 0x02B85A jsr $2aa22.l */
L_02B860:
    if ((int16_t)rd16(m, r->a[2] + 8u) >= 0x50) goto L_02B876;       /* 0x02B860 cmpi.w #$50, $8(a2) ; 0x02B866 bge.b $2b876 */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02B86Eu);                           /* 0x02B868 jsr $2a8a2.l */
L_02B86E:
    if ((int32_t)r->d[7] >= 0) { r->pc = 0x02AE64u; return 0; }      /* 0x02B86E tst.l d7 ; 0x02B870 bpl.w $2ae64 */
    goto L_02B860;                                                   /* 0x02B874 bra.b $2b860 */
L_02B876:
    r->d[0] = set_word(r->d[0], 0x2Cu);                              /* 0x02B876 move.w #$2c, d0 */
    CALL(Kk_02A9E0, 0x02A9E0u, 0x02B880u);                           /* 0x02B87A jsr $2a9e0.l */
L_02B880:
    if ((int32_t)r->d[7] >= 0) { r->pc = 0x02AE64u; return 0; }      /* 0x02B880 tst.l d7 ; 0x02B882 bpl.w $2ae64 */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02B88Cu);                           /* 0x02B886 jsr $2a8a2.l */
L_02B88C:
    goto L_02B880;                                                   /* 0x02B88C bra.b $2b880 */
}
