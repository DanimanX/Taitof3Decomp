/* ROM 0x02AA3C: start the command D0.w through 0x02AA22 and wait until the attack ends (D7 bit 31 clear). */
#include "kk_auto.h"
int Kk_02AA22(const f3mem_t *m, f3regs_t *r);

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02AA3C(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02AA40u: goto L_02AA40;
    case 0x02AA48u: goto L_02AA48;
    default: break;
    }
    CALL(Kk_02AA22, 0x02AA22u, 0x02AA40u);                           /* 0x02AA3C jsr $2aa22(pc) */
L_02AA40:
    if (r->d[0] == 0u) goto L_02A518;                                /* 0x02AA40 beq.w $2a518 */
L_02AA44:
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02AA48u);                           /* 0x02AA44 jsr $2a8a2(pc) */
L_02AA48:
    if ((r->d[7] & 0x80000000u) != 0u) goto L_02AA44;                /* 0x02AA48 btst.b #$1f, d7 ; 0x02AA4C bne.b $2aa44 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x02AA4E rts */
    r->a[7] += 4u;
    return 0;
L_02A518:
    r->pc = rd32(m, r->a[7]);                                        /* 0x02A518 rts */
    r->a[7] += 4u;
    return 0;
}
