/* ROM 0x02C378: pick a taunt/idle action (random 0x2E..0x32, or 7 if either opponent flag is set) and yield. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02C378(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02C3A8u: goto L_02C3A8;
    case 0x02C3B2u: goto L_02C3B2;
    default: break;
    }
    r->a[4] = rd32(m, r->a[7]);                                      /* 0x02C378 movem.l (a7)+, a4 */
    r->a[7] += 4u;
    if ((int8_t)rd8(m, rd32(m, r->a[2] + 0x2Cu) + 1u) < 0) goto L_02C3AA; /* 0x02C37C tst.b ([$2c, a2], $1) ; 0x02C384 bmi.b $2c3aa */
    if ((int8_t)rd8(m, rd32(m, r->a[2] + 0x30u) + 1u) < 0) goto L_02C3AA; /* 0x02C386 tst.b ([$30, a2], $1) ; 0x02C38E bmi.b $2c3aa */
L_02C390:
    CALL(Kk_001FFA, 0x001FFAu, 0x02C394u);                           /* 0x02C390 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 7u));           /* 0x02C394 andi.w #$7, d0 */
    if ((int16_t)r->d[0] >= 5) goto L_02C390;                        /* 0x02C398 cmpi.w #$5, d0 ; 0x02C39C bge.b $2c390 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x2Eu));        /* 0x02C39E addi.w #$2e, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02C3A8u);                           /* 0x02C3A2 jsr $2a96a.l */
L_02C3A8:
    r->pc = r->a[4];                                                 /* 0x02C3A8 jmp (a4) */
    return 0;
L_02C3AA:
    r->d[0] = 7u;                                                    /* 0x02C3AA moveq #$7, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02C3B2u);                           /* 0x02C3AC jsr $2a96a.l */
L_02C3B2:
    r->d[0] = 0u;                                                    /* 0x02C3B2 moveq #$0, d0 */
    r->pc = r->a[4];                                                 /* 0x02C3B4 jmp (a4) */
    return 0;
}
