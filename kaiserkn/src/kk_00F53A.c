/* ROM 0x00F53A: play sound 0xAB via 0x007C16, set animation index 0x2E on fighter A2, and tail-jump to 0x005BF0. */
#include "kk_auto.h"

int Kk_00F53A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    push_long(m, r, r->d[0]);                                      /* 0x00F53A movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00ABu);                          /* 0x00F53E move.w #$ab,d0 */
    push_long(m, r, 0x0000F548u);                                  /* 0x00F542 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x00F548 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    wr16(m, a2 + 0x5Au, 0x002Eu);                                  /* 0x00F54C move.w #$2e,$5a(a2) */
    return (r->pc = 0x005BF0u, Kk_005BF0(m, r));                                       /* 0x00F552 jmp $5bf0.w */
}
