/* ROM 0x02D22A: AI aggressiveness check via Kk_02AE04 and PRNG sign test; on miss update A2+0x11E from difficulty table at 0x02D49A and exit to 0x02C068. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02D22A(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02D256u: goto L_02D256;
    case 0x02D25Eu: goto L_02D25E;
    default: break;
    }
    CALL(Kk_02AE04, 0x02AE04u, 0x02D230u);                           /* 0x02D22A jsr $2ae04.l */
    if ((uint16_t)r->d[0] == 0u) goto L_02D48A;                      /* 0x02D230 beq.w $2d48a */
    CALL(Kk_001FFA, 0x001FFAu, 0x02D238u);                           /* 0x02D234 jsr $1ffa.w */
    if ((int16_t)r->d[0] < 0) goto L_02D48A;                         /* 0x02D238 bmi.w $2d48a */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));           /* 0x02D23C andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_02D25A;                      /* 0x02D240 beq.b $2d25a */
    if ((uint16_t)r->d[0] == 3u) goto L_02D25A;                      /* 0x02D242 cmpi.w #$3, d0 ; 0x02D246 beq.b $2d25a */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 1u));           /* 0x02D248 andi.w #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x1Cu));        /* 0x02D24C addi.w #$1c, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02D256u);                           /* 0x02D250 jsr $2a96a.l */
L_02D256:
    r->pc = 0x02C068u; return 0;                                     /* 0x02D256 bra.w $2c068 */
L_02D25A:
    CALL(Kk_02C3B6, 0x02C3B6u, 0x02D25Eu);                           /* 0x02D25A jsr $2c3b6(pc) */
L_02D25E:
    r->pc = 0x02C068u; return 0;                                     /* 0x02D25E bra.w $2c068 */
L_02D48A:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x13BCu));         /* 0x02D48A move.w $13bc(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));      /* 0x02D48E add.w d0, d0 */
    wr16(m, r->a[2] + 0x11Eu, rd16(m, 0x02D49Au + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x02D490 move.w $2d49a(pc, d0.w), $11e(a2) */
    r->pc = 0x02C068u; return 0;                                     /* 0x02D496 bra.w $2c068 */
}
