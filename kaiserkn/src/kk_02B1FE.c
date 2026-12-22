/* ROM 0x02B1FE: CPU fighter AI action: pops its return address into A4, picks
 * a random action 0x38..0x3A (RNG & 3, retrying on 3) and starts it through
 * 0x02A96A, which yields one frame (jsr $A86); afterwards it would jmp (a4). */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02B1FE(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02B21Au: goto L_02B21A;
    default: break;
    }
    r->a[4] = rd32(m, r->a[7]);                                      /* 0x02B1FE movem.l (a7)+, a4 */
    r->a[7] += 4u;
L_02B202:
    CALL(Kk_001FFA, 0x001FFAu, 0x02B206u);                           /* 0x02B202 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));           /* 0x02B206 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 3u) goto L_02B202;                      /* 0x02B20A cmpi.w #$3, d0 ; 0x02B20E beq.b $2b202 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x38u));        /* 0x02B210 addi.w #$38, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02B21Au);                           /* 0x02B214 jsr $2a96a.l */
L_02B21A:
    r->pc = r->a[4];                                                 /* 0x02B21A jmp (a4) */
    return 0;
}
