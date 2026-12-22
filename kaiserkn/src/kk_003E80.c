/* ROM 0x003E80: show sprite D0 for D1 frames. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_003E80(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x003E90u: goto L_003E90;
    default: break;
    }
    r->a[7] -= 4u;                                                   /* 0x003E80 movem.w d0-d1, -(a7) */
    wr16(m, r->a[7], (uint16_t)r->d[0]);
    wr16(m, r->a[7] + 2u, (uint16_t)r->d[1]);
L_003E84:
    CALL(Kk_003E3C, 0x003E3Cu, 0x003E88u);                           /* 0x003E84 jsr $3e3c(pc) */
    push_word(m, r, 1u);                                             /* 0x003E88 move.w #$1, -(a7) */
    push_long(m, r, 0x003E90u);                                      /* 0x003E8C jsr $a86.w */
    r->pc = 0x000A86u; return 0;
L_003E90:
    r->a[7] += 2u;                                                   /* 0x003E90 addq.l #$2, a7 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));                   /* 0x003E92 move.w (a7), d0 */
    wr16(m, r->a[7] + 2u, rd16(m, r->a[7] + 2u) - 1u);               /* 0x003E94 subq.w #$1, $2(a7) */
    if (rd16(m, r->a[7] + 2u) != 0u) goto L_003E84;                  /* 0x003E98 bne.b $3e84 */
    r->a[7] += 4u;                                                   /* 0x003E9A addq.l #$4, a7 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x003E9C rts */
    r->a[7] += 4u;
    return 0;
}
