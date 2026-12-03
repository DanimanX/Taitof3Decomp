/* ROM 0x0BC1DA: initialize object fields, latch +0x6C from X (+6), and set mode 4 via 0x01BE54. */
#include "bb_auto.h"

int Bb_0BC1DA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];

    wr8(m, a6 + 3u, 0x80u);                    /* 0x0BC1DA move.b #$80,$3(a6) */
    wr8(m, a6 + 0x0Fu, 1u);                    /* 0x0BC1E0 move.b #1,$f(a6) */
    wr16(m, a6 + 0x18u, 0x797Au);              /* 0x0BC1E6 move.w #$797a,$18(a6) */
    wr16(m, a6 + 0x16u, 6u);                   /* 0x0BC1EC move.w #6,$16(a6) */
    wr16(m, a6 + 0x10u, 0u);                   /* 0x0BC1F2 clr.w $10(a6) */
    wr16(m, a6 + 0x12u, rd16(m, a5 + 0x6E6Au)); /* 0x0BC1F6 move.w $6e6a(a5),$12(a6) */
    wr16(m, a6 + 0x60u, 1u);                   /* 0x0BC1FC move.w #1,$60(a6) */
    wr16(m, a6 + 0x66u, 0u);                   /* 0x0BC202 clr.w $66(a6) */
    wr32(m, a6 + 0x68u, 0u);                   /* 0x0BC206 clr.l $68(a6) */
    wr32(m, a6 + 0x6Cu, 0u);                   /* 0x0BC20A clr.l $6c(a6) */
    wr16(m, a6 + 0x6Cu, rd16(m, a6 + 6u));     /* 0x0BC20E move.w $6(a6),$6c(a6) */
    push_long(m, r, a6);                       /* 0x0BC214 pea (a6) */
    push_word(m, r, 4u);                       /* 0x0BC216 move.w #4,-(a7) */
    push_long(m, r, 0x000BC220u);              /* 0x0BC21A jsr $1be54 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                             /* 0x0BC220 adda.w #6,a7 */
    r->a[7] += 4u;                             /* 0x0BC224 rts */
    return 0;
}
