/* ROM 0x062D96: task: step channel 0 of the background script (0x05DBD6) every frame, for ever. */
#include "kk_auto.h"

/* jsr: push the return address, run the callee */
static int call(const f3mem_t *m, f3regs_t *r, uint32_t ret, int (*fn)(const f3mem_t *, f3regs_t *))
{
    push_long(m, r, ret);
    return fn(m, r);
}

/* move.w #frames,-(a7) ; jsr $a86.w: end of the segment, the task goes on at resume */
static int yield(const f3mem_t *m, f3regs_t *r, uint16_t frames, uint32_t resume)
{
    push_word(m, r, frames);
    push_long(m, r, resume);
    r->pc = 0x00000A86u;
    return 0;
}

int Kk_062D96(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x062D96u: goto L_062D96;
    case 0x062DAAu: goto L_062DAA;
    default: return -1;
    }

L_062D96:
    r->d[0] = 0x00008002u;                                          /* 0x062D96 move.l #$8002, d0 */
    if (call(m, r, 0x00062DA2u, Kk_05DBD6) < 0) return -1;          /* 0x062D9C jsr $5dbd6.l */
    return yield(m, r, 0x0001u, 0x00062DAAu);                       /* 0x062DA2..0x062DA6 move.w #$1, -(a7) ; jsr $a86.w */
L_062DAA:
    r->a[7] += 2u; goto L_062D96;                                   /* 0x062DAA addq.l #$2, a7 ; 0x062DAC bra.w $62d96 */
}
