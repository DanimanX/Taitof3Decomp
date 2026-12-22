/* ROM 0x02BDA6: AI aggressiveness check via Kk_02AE04 and PRNG sign test; on miss update A2+0x11E from difficulty table at 0x02C02A and exit to 0x02AE64. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02BDA6(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02BDD2u: goto L_02BDD2;
    case 0x02BDDAu: goto L_02BDDA;
    default: break;
    }
    CALL(Kk_02AE04, 0x02AE04u, 0x02BDACu);                           /* 0x02BDA6 jsr $2ae04.l */
    if ((uint16_t)r->d[0] == 0u) goto L_02C01A;                      /* 0x02BDAC beq.w $2c01a */
    CALL(Kk_001FFA, 0x001FFAu, 0x02BDB4u);                           /* 0x02BDB0 jsr $1ffa.w */
    if ((int16_t)r->d[0] < 0) goto L_02C01A;                         /* 0x02BDB4 bmi.w $2c01a */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));           /* 0x02BDB8 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_02BDD6;                      /* 0x02BDBC beq.b $2bdd6 */
    if ((uint16_t)r->d[0] == 3u) goto L_02BDD6;                      /* 0x02BDBE cmpi.w #$3, d0 ; 0x02BDC2 beq.b $2bdd6 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 1u));           /* 0x02BDC4 andi.w #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x1Cu));        /* 0x02BDC8 addi.w #$1c, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02BDD2u);                           /* 0x02BDCC jsr $2a96a.l */
L_02BDD2:
    r->pc = 0x02AE64u; return 0;                                     /* 0x02BDD2 bra.w $2ae64 */
L_02BDD6:
    CALL(Kk_02B1E0, 0x02B1E0u, 0x02BDDAu);                           /* 0x02BDD6 jsr $2b1e0(pc) */
L_02BDDA:
    r->pc = 0x02AE64u; return 0;                                     /* 0x02BDDA bra.w $2ae64 */
L_02C01A:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x13BCu));         /* 0x02C01A move.w $13bc(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));      /* 0x02C01E add.w d0, d0 */
    wr16(m, r->a[2] + 0x11Eu, rd16(m, 0x02C02Au + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x02C020 move.w $2c02a(pc, d0.w), $11e(a2) */
    r->pc = 0x02AE64u; return 0;                                     /* 0x02C026 bra.w $2ae64 */
}
