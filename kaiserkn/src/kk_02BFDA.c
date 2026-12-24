/* ROM 0x02BFDA: AI aggressiveness check via Kk_02AE04; on miss update A2+0x11E from difficulty table at 0x02C02A and exit to 0x02AE64. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02BFDA(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x02C01Au: goto L_02C01A;                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02BFFCu: goto L_02BFFC;
    case 0x02C016u: goto L_02C016;
    default: break;
    }
L_02BFDA:
    CALL(Kk_02AE04, 0x02AE04u, 0x02BFE0u);                           /* 0x02BFDA jsr $2ae04.l */
    if ((uint16_t)r->d[0] == 0u) goto L_02C01A;                      /* 0x02BFE0 beq.b $2c01a */
    if (rd16(m, r->a[3] + 0x5Cu) == 5u) { r->pc = 0x02BC76u; return 0; } /* 0x02BFE2 cmpi.w #$5, $5c(a3) ; 0x02BFE8 beq.w $2bc76 */
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02BFEC clr.w $58(a2) */
    CALL(Kk_02A770, 0x02A770u, 0x02BFF6u);                           /* 0x02BFF0 jsr $2a770.l */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02BFFCu);                           /* 0x02BFF6 jsr $2a8a2.l */
L_02BFFC:
    if ((r->d[6] & 0x20000000u) == 0u) { r->pc = 0x02AE64u; return 0; } /* 0x02BFFC btst.b #$1d, d6 ; 0x02C000 beq.w $2ae64 */
    if ((int16_t)rd16(m, r->a[3] + 0x62u) < 0x1A) goto L_02BFDA;     /* 0x02C004 cmpi.w #$1a, $62(a3) ; 0x02C00A blt.b $2bfda */
    r->d[0] = set_word(r->d[0], 0x33u);                              /* 0x02C00C move.w #$33, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02C016u);                           /* 0x02C010 jsr $2a96a.l */
L_02C016:
    r->pc = 0x02AE64u; return 0;                                     /* 0x02C016 bra.w $2ae64 */
L_02C01A:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x13BCu));         /* 0x02C01A move.w $13bc(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));      /* 0x02C01E add.w d0, d0 */
    wr16(m, r->a[2] + 0x11Eu, rd16(m, 0x02C02Au + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x02C020 move.w $2c02a(pc, d0.w), $11e(a2) */
    r->pc = 0x02AE64u; return 0;                                     /* 0x02C026 bra.w $2ae64 */
}
