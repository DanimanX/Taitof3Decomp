/* ROM 0x02FCE2: check AI aggression trigger via Kk_02AE04; on miss, set attack cooldown A2+0x11E from difficulty table 0x02FDA0 and exit to 0x02E88C. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02FCE2(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02FCF2u: goto L_02FCF2;
    case 0x02FD08u: goto L_02FD08;
    default: break;
    }
    CALL(Kk_02AE04, 0x02AE04u, 0x02FCE8u);                           /* 0x02FCE2 jsr $2ae04.l */
    if ((uint16_t)r->d[0] == 0u) goto L_02FD90;                      /* 0x02FCE8 beq.w $2fd90 */
L_02FCEC:
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02FCF2u);                           /* 0x02FCEC jsr $2a8a2.l */
L_02FCF2:
    if ((int32_t)r->d[6] >= 0) { r->pc = 0x02E88Cu; return 0; }      /* 0x02FCF2 tst.l d6 ; 0x02FCF4 bpl.w $2e88c */
    if ((uint16_t)r->d[2] > 0x9Au) goto L_02FCEC;                    /* 0x02FCF8 cmpi.w #$9a, d2 ; 0x02FCFC bhi.b $2fcec */
    r->d[0] = set_word(r->d[0], 0x39u);                              /* 0x02FCFE move.w #$39, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02FD08u);                           /* 0x02FD02 jsr $2a96a.l */
L_02FD08:
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02FD08 bra.w $2e88c */
L_02FD90:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x13BCu));         /* 0x02FD90 move.w $13bc(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));      /* 0x02FD94 add.w d0, d0 */
    wr16(m, r->a[2] + 0x11Eu, rd16(m, 0x02FDA0u + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x02FD96 move.w $2fda0(pc, d0.w), $11e(a2) */
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02FD9C bra.w $2e88c */
}
