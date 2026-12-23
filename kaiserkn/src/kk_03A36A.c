/* ROM 0x03A36A: advance PRNG via 0x001FFA, pack ((D0 & 0xC) + 4) << 16, and tail-jump to 0x02ABAA. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

/* ROM 0x02ABAA: walk until the opponent is at the distance D0.w (Kk_02ABB0; that one waits at 0x000A86). */
static int s_02ABAA(const f3mem_t *m, f3regs_t *r)
{
    if ((int16_t)r->d[2] < 0)                                        /* 0x02ABAA tst.w d2 ; 0x02ABAC bpl.b $2abb0 */
        r->d[2] = set_word(r->d[2], (uint16_t)-(int32_t)r->d[2]);    /* 0x02ABAE neg.w d2 */
    r->pc = 0x02ABB0u;
    return Kk_02ABB0(m, r);
}

int Kk_03A36A(const f3mem_t *m, f3regs_t *r)
{
    CALL(Kk_001FFA, 0x001FFAu, 0x03A36Eu);                           /* 0x03A36A jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xCu));         /* 0x03A36E andi.w #$c, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 4u));           /* 0x03A372 addq.w #$4, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x03A374 swap d0 */
    r->d[0] = set_word(r->d[0], 0u);                                 /* 0x03A376 move.w #$0, d0 */
    return s_02ABAA(m, r);                                      /* 0x03A37A jmp $2abaa.l */
}
