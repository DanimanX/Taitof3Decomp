/* ROM 0x0ABA68: post-yield loop body of 0x0AB9DE calling Gl_0ABE86 while decrementing D7 and yielding via Gl_0014F2. */
#include "gl_auto.h"

int Gl_0ABA68(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d7w;

    for (;;) {
        r->a[7] += 2u;                               /* 0x0ABA68 addq.l #$2, a7 */
        push_long(m, r, 0x000ABA70u);                /* 0x0ABA6A jsr $abe86.l */
        if (Gl_0ABE86(m, r) < 0)
            return -1;

        d7w = (uint16_t)(r->d[7] - 1u);              /* 0x0ABA70 dbra d7, $aba5e */
        r->d[7] = set_word(r->d[7], d7w);
        if (d7w == 0xFFFFu)
            break;

        push_word(m, r, 1u);                         /* 0x0ABA5E move.w #$1, -(a7) */
        push_long(m, r, 0x000ABA68u);                /* 0x0ABA62 jsr $14f2.l */
        if (Gl_0014F2(m, r) < 0)
            return -1;
        if (r->pc != 0x000ABA68u)
            return 0;
    }

    push_word(m, r, 1u);                             /* 0x0ABA74 move.w #$1, -(a7) */
    push_long(m, r, 0x000ABA7Eu);                    /* 0x0ABA78 jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x000ABA7Eu)
        return 0;

    /* 0x0ABA7E..0x0ABAF2 (no capture resumes past the yield yet, not counted) */
    return -1;
}
