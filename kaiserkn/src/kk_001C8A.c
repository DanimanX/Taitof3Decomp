/* ROM 0x001C8A: render (D0.w + 1) menu strings from A0 backwards as 0x8500|char tile words into GFX RAM A1 (step -0x80 per row), popping caller's saved A0 before rts. */
#include "kk_auto.h"

int Kk_001C8A(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];

    for (;;) {
        d1 = set_word(d1, 0x8500u);                                /* 0x001C8A move.w #$8500,d1 */
        push_long(m, r, a1);                                       /* 0x001C8E move.l a1,-(a7) */
        a1 -= 2u;                                                  /* 0x001C90 move.w d1,-(a1) */
        wr16(m, a1, (uint16_t)d1);

        for (;;) {
            uint8_t ch = rd8(m, a0);                               /* 0x001C92 move.b (a0)+,d1 */
            a0 += 1u;
            d1 = (d1 & 0xFFFFFF00u) | ch;
            if (ch == 0u) {                                        /* 0x001C94 beq.b $1c9a */
                break;
            }
            a1 -= 2u;                                              /* 0x001C96 move.w d1,-(a1) */
            wr16(m, a1, (uint16_t)d1);                             /* 0x001C96 ; 0x001C98 bra.b $1c92 */
        }

        d1 = (a0 + 5u) & ~1u;                                      /* 0x001C9A..0x001C9E move.l a0,d1 ; addq.l #5,d1 ; bclr #0,d1 */
        a0 = d1;                                                   /* 0x001CA2 movea.l d1,a0 */
        a1 = rd32(m, r->a[7]);                                     /* 0x001CA4 movea.l (a7)+,a1 */
        r->a[7] += 4u;
        a1 -= 0x80u;                                               /* 0x001CA6 suba.w #$80,a1 */

        d0w = (uint16_t)(d0w - 1u);                                /* 0x001CAA dbra d0,$1c8a */
        if (d0w == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = d1;
    r->a[1] = a1;
    r->a[0] = rd32(m, r->a[7]);                                    /* 0x001CAE movea.l (a7)+,a0 */
    r->a[7] += 8u;                                                 /* pop saved A0 + 0x001CB0 rts */
    return 0;
}
