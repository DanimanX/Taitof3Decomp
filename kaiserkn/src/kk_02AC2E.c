/* ROM 0x02AC2E: return -1 in D0 if |D2.w| <= D0.w, else walk to that distance through 0x02ABB0. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

/* tail jump into another routine, whose rts goes back to our caller */
static int tail(const f3mem_t *m, f3regs_t *r, int (*fn)(const f3mem_t *, f3regs_t *), uint32_t target)
{
    uint32_t ret = rd32(m, r->a[7]);
    r->pc = target;
    if (fn(m, r) < 0) return -1;
    if (r->pc != 0x000A86u) r->pc = ret;
    return 0;
}

int Kk_02AC2E(const f3mem_t *m, f3regs_t *r)
{
    if ((int16_t)r->d[2] >= 0) goto L_02AC34;                        /* 0x02AC2E tst.w d2 ; 0x02AC30 bpl.b $2ac34 */
    r->d[2] = set_word(r->d[2], (uint16_t)-(int32_t)r->d[2]);        /* 0x02AC32 neg.w d2 */
L_02AC34:
    if ((uint16_t)r->d[2] <= (uint16_t)r->d[0]) goto L_02A516;       /* 0x02AC34 cmp.w d0, d2 ; 0x02AC36 bls.w $2a516 */
    return tail(m, r, Kk_02ABB0, 0x02ABB0u);                         /* 0x02AC3A bra.w $2abb0 */
L_02A516:
    r->d[0] = 0xFFFFFFFFu;                                           /* 0x02A516 moveq #$ff, d0 */
    r->sr = (uint16_t)((r->sr & 0xFFF0u) | 8u);                      /* its flags: a beq / bmi after the rts reads them */
    r->pc = rd32(m, r->a[7]);                                        /* 0x02A518 rts */
    r->a[7] += 4u;
    return 0;
}
