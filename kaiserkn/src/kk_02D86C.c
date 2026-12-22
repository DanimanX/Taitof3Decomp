/* ROM 0x02D86C: task segment; pop return address into A4, set D0.w to 0x47 (if *(A2+0x30)+0x5A == 0) or 0x16, and call 0x02A96A -> 0x02A8A2 -> jsr $A86. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02D86C(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02D884u: goto L_02D884;
    case 0x02D890u: goto L_02D890;
    default: break;
    }
    r->a[4] = rd32(m, r->a[7]);                                      /* 0x02D86C movem.l (a7)+, a4 */
    r->a[7] += 4u;
    if (rd16(m, rd32(m, r->a[2] + 0x30u) + 0x5Au) != 0u) goto L_02D886; /* 0x02D870 tst.w ([$30, a2], $5a) ; 0x02D878 bne.b $2d886 */
    r->d[0] = set_word(r->d[0], 0x47u);                              /* 0x02D87A move.w #$47, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02D884u);                           /* 0x02D87E jsr $2a96a.l */
L_02D884:
    r->pc = r->a[4];                                                 /* 0x02D884 jmp (a4) */
    return 0;
L_02D886:
    r->d[0] = set_word(r->d[0], 0x16u);                              /* 0x02D886 move.w #$16, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02D890u);                           /* 0x02D88A jsr $2a96a.l */
L_02D890:
    r->d[0] = 0u;                                                    /* 0x02D890 moveq #$0, d0 */
    r->pc = r->a[4];                                                 /* 0x02D892 jmp (a4) */
    return 0;
}
