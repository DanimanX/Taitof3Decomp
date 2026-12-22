/* ROM 0x02FA60: AI guard loop: while D6 bit 29 is set, refresh the stick byte (Kk_02A770), request action 0x1B in A2+0x58 and yield a frame through 0x02A8A2; else leave to 0x02E88C. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02FA60(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02FA7Au: goto L_02FA7A;
    default: break;
    }
L_02FA60:
    if ((r->d[6] & 0x20000000u) == 0u) { r->pc = 0x02E88Cu; return 0; } /* 0x02FA60 btst.b #$1d, d6 ; 0x02FA64 beq.w $2e88c */
    CALL(Kk_02A770, 0x02A770u, 0x02FA6Eu);                           /* 0x02FA68 jsr $2a770.l */
    wr16(m, r->a[2] + 0x58u, 0x1Bu);                                 /* 0x02FA6E move.w #$1b, $58(a2) */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02FA7Au);                           /* 0x02FA74 jsr $2a8a2.l */
L_02FA7A:
    goto L_02FA60;                                                   /* 0x02FA7A bra.b $2fa60 */
}
