/* ROM 0x02C400: pop return address into A4, pick random action ID 0x3C..0x3E using RNG (0x001FFA), call Kk_02A96A (which yields via jsr $A86). */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02C400(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02C41Cu: goto L_02C41C;
    default: break;
    }
    r->a[4] = rd32(m, r->a[7]);                                      /* 0x02C400 movem.l (a7)+, a4 */
    r->a[7] += 4u;
L_02C404:
    CALL(Kk_001FFA, 0x001FFAu, 0x02C408u);                           /* 0x02C404 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));           /* 0x02C408 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 3u) goto L_02C404;                      /* 0x02C40C cmpi.w #$3, d0 ; 0x02C410 beq.b $2c404 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x3Cu));        /* 0x02C412 addi.w #$3c, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02C41Cu);                           /* 0x02C416 jsr $2a96a.l */
L_02C41C:
    r->pc = r->a[4];                                                 /* 0x02C41C jmp (a4) */
    return 0;
}
