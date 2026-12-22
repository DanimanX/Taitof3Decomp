/* ROM 0x02B1E0: CPU fighter AI action: pops its return address into A4, picks
 * a random action 0x33..0x35 (RNG & 3, retrying on 3) and starts it through
 * 0x02A96A, which yields one frame (jsr $A86); afterwards it would jmp (a4). */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02B1E0(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02B1FCu: goto L_02B1FC;
    default: break;
    }
    r->a[4] = rd32(m, r->a[7]);                                      /* 0x02B1E0 movem.l (a7)+, a4 */
    r->a[7] += 4u;
L_02B1E4:
    CALL(Kk_001FFA, 0x001FFAu, 0x02B1E8u);                           /* 0x02B1E4 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));           /* 0x02B1E8 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 3u) goto L_02B1E4;                      /* 0x02B1EC cmpi.w #$3, d0 ; 0x02B1F0 beq.b $2b1e4 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x33u));        /* 0x02B1F2 addi.w #$33, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02B1FCu);                           /* 0x02B1F6 jsr $2a96a.l */
L_02B1FC:
    r->pc = r->a[4];                                                 /* 0x02B1FC jmp (a4) */
    return 0;
}
