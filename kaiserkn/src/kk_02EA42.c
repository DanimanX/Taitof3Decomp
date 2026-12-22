/* ROM 0x02EA42: roll nonzero RNG step for approach distance via Kk_02AC2E (limit 0x60), then roll RNG sign to exit to 0x02E88C or execute 0x02A96A attack. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02EA42(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02EA5Au: goto L_02EA5A;
    case 0x02EA76u: goto L_02EA76;
    default: break;
    }
L_02EA42:
    CALL(Kk_001FFA, 0x001FFAu, 0x02EA46u);                           /* 0x02EA42 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));           /* 0x02EA46 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_02EA42;                      /* 0x02EA4A beq.b $2ea42 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] << 2));           /* 0x02EA4C lsl.w #$2, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x02EA4E swap d0 */
    r->d[0] = set_word(r->d[0], 0x60u);                              /* 0x02EA50 move.w #$60, d0 */
    CALL(Kk_02AC2E, 0x02AC2Eu, 0x02EA5Au);                           /* 0x02EA54 jsr $2ac2e.l */
L_02EA5A:
    if (r->d[0] == 0u) { r->pc = 0x02E88Cu; return 0; }              /* 0x02EA5A beq.w $2e88c */
L_02EA5E:
    CALL(Kk_001FFA, 0x001FFAu, 0x02EA62u);                           /* 0x02EA5E jsr $1ffa.w */
    if ((int16_t)r->d[0] < 0) { r->pc = 0x02E88Cu; return 0; }       /* 0x02EA62 bmi.w $2e88c */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 7u));           /* 0x02EA66 andi.w #$7, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));      /* 0x02EA6A add.w d0, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x02EA80u + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x02EA6C move.w $2ea80(pc, d0.w), d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02EA76u);                           /* 0x02EA70 jsr $2a96a.l */
L_02EA76:
    CALL(Kk_001FFA, 0x001FFAu, 0x02EA7Au);                           /* 0x02EA76 jsr $1ffa.w */
    if ((int16_t)r->d[0] < 0) goto L_02EA5E;                         /* 0x02EA7A bmi.b $2ea5e */
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02EA7C bra.w $2e88c */
}
