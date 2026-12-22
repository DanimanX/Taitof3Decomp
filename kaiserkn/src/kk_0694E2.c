/* ROM 0x0694E2: move sprite script 3/0x9C (0x05FB8A) */
#include "kk_auto.h"

/* jsr: push the return address, run the callee */
static int call(const f3mem_t *m, f3regs_t *r, uint32_t ret, int (*fn)(const f3mem_t *, f3regs_t *))
{
    push_long(m, r, ret);
    return fn(m, r);
}

int Kk_0694E2(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0694E2u: goto L_0694E2;
    default: return -1;
    }

L_0694E2:
    r->d[4] = set_word(r->d[4], 0x0000u);                           /* 0x0694E2 move.w #$0, d4 */
    r->d[0] = 0x0003009Cu;                                          /* 0x0694E6 move.l #$3009c, d0 */
    if (call(m, r, 0x000694F2u, Kk_05FB8A) < 0) return -1;          /* 0x0694EC jsr $5fb8a.l */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;              /* 0x0694F2 rts */
}
