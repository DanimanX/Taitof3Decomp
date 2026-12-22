/* ROM 0x02AFEC: check distance >= 0xE0 via Kk_02AC20, roll AI trigger via Kk_02AE04, check A3+0x2C[1] and A3+0x5C, and exit to 0x02AE64. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02AFEC(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02AFFCu: goto L_02AFFC;
    case 0x02B020u: goto L_02B020;
    case 0x02B03Au: goto L_02B03A;
    default: break;
    }
    r->d[0] = set_word(r->d[0], 0x78u);                              /* 0x02AFEC move.w #$78, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x02AFF0 swap d0 */
    r->d[0] = set_word(r->d[0], 0xE0u);                              /* 0x02AFF2 move.w #$e0, d0 */
    CALL(Kk_02AC20, 0x02AC20u, 0x02AFFCu);                           /* 0x02AFF6 jsr $2ac20.l */
L_02AFFC:
    CALL(Kk_02AE04, 0x02AE04u, 0x02B002u);                           /* 0x02AFFC jsr $2ae04.l */
    if ((uint16_t)r->d[0] == 0u) { r->pc = 0x02AE64u; return 0; }    /* 0x02B002 beq.w $2ae64 */
    if (rd8(m, rd32(m, r->a[3] + 0x2Cu) + 1u) != 0u) { r->pc = 0x02AE64u; return 0; } /* 0x02B006 tst.b ([$2c, a3], $1) ; 0x02B00E bne.w $2ae64 */
    if (rd16(m, r->a[3] + 0x5Cu) == 1u) { r->pc = 0x02AE64u; return 0; } /* 0x02B012 cmpi.w #$1, $5c(a3) ; 0x02B018 beq.w $2ae64 */
    CALL(Kk_02B174, 0x02B174u, 0x02B020u);                           /* 0x02B01C jsr $2b174(pc) */
L_02B020:
    CALL(Kk_02B3E6, 0x02B3E6u, 0x02B024u);                           /* 0x02B020 jsr $2b3e6(pc) */
    if (r->d[0] == 0u) { r->pc = 0x02B5B0u; return 0; }              /* 0x02B024 beq.w $2b5b0 */
    CALL(Kk_001FFA, 0x001FFAu, 0x02B02Cu);                           /* 0x02B028 jsr $1ffa.w */
    if ((int16_t)r->d[0] < 0) { r->pc = 0x02AE64u; return 0; }       /* 0x02B02C bmi.w $2ae64 */
    r->d[0] = set_word(r->d[0], 0x3Cu);                              /* 0x02B030 move.w #$3c, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02B03Au);                           /* 0x02B034 jsr $2a96a.l */
L_02B03A:
    r->pc = 0x02AE64u; return 0;                                     /* 0x02B03A bra.w $2ae64 */
}
