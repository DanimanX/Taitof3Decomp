/* ROM 0x018B86: play sound 0x54 via Kk_007C16, pop saved D0, set A2+0x5A to 0x1E, and tail-jump to 0x005B7A. */
#include "kk_auto.h"

int Kk_018B86(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    r->d[0] = set_word(r->d[0], 0x0054u);                          /* 0x018B86 move.w #$54, d0 */
    push_long(m, r, 0x00018B90u);                                  /* 0x018B8A jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }

    r->d[0] = rd32(m, r->a[7]);                                    /* 0x018B90 movem.l (a7)+, d0 */
    r->a[7] += 4u;

    wr16(m, a2 + 0x5Au, 0x001Eu);                                  /* 0x018B94 move.w #$1e, $5a(a2) */
    r->pc = 0x00005B7Au;                                           /* 0x018B9A jmp $5b7a.w */
    return 0;
}
