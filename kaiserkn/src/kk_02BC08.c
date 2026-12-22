/* ROM 0x02BC08: AI aggressiveness check via Kk_02AE04; on miss update A2+0x11E from difficulty table at 0x02C02A and exit to 0x02AE64. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02BC08(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02BC1Cu: goto L_02BC1C;
    case 0x02BC2Au: goto L_02BC2A;
    case 0x02BC32u: goto L_02BC32;
    default: break;
    }
    CALL(Kk_02AE04, 0x02AE04u, 0x02BC0Eu);                           /* 0x02BC08 jsr $2ae04.l */
    if ((uint16_t)r->d[0] == 0u) goto L_02C01A;                      /* 0x02BC0E beq.w $2c01a */
    CALL(Kk_001FFA, 0x001FFAu, 0x02BC16u);                           /* 0x02BC12 jsr $1ffa.w */
    if ((int16_t)r->d[0] < 0) goto L_02BC2E;                         /* 0x02BC16 bmi.b $2bc2e */
    CALL(Kk_02B1FE, 0x02B1FEu, 0x02BC1Cu);                           /* 0x02BC18 jsr $2b1fe(pc) */
L_02BC1C:
    if (r->d[0] == 0u) { r->pc = 0x02AE64u; return 0; }              /* 0x02BC1C beq.w $2ae64 */
    r->d[0] = set_word(r->d[0], 0x17u);                              /* 0x02BC20 move.w #$17, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02BC2Au);                           /* 0x02BC24 jsr $2a96a.l */
L_02BC2A:
    r->pc = 0x02AE64u; return 0;                                     /* 0x02BC2A bra.w $2ae64 */
L_02BC2E:
    CALL(Kk_02B1E0, 0x02B1E0u, 0x02BC32u);                           /* 0x02BC2E jsr $2b1e0(pc) */
L_02BC32:
    r->pc = 0x02AE64u; return 0;                                     /* 0x02BC32 bra.w $2ae64 */
L_02C01A:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x13BCu));         /* 0x02C01A move.w $13bc(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));      /* 0x02C01E add.w d0, d0 */
    wr16(m, r->a[2] + 0x11Eu, rd16(m, 0x02C02Au + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x02C020 move.w $2c02a(pc, d0.w), $11e(a2) */
    r->pc = 0x02AE64u; return 0;                                     /* 0x02C026 bra.w $2ae64 */
}
