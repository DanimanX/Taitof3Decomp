/* ROM 0x00F7E8: first throw of this character (action 0x54): the opponent faces the thrower and takes hit 0x23, then the common throw task 0x005D7A. */
#include "kk_auto.h"

int Kk_00F7E8(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, r->a[2] + 3u, rd8(m, r->a[2] + 3u) | 0x08u);              /* 0x00F7E8 bset.b #$3, $3(a2) */
    wr16(m, r->a[3] + 0xCu, rd16(m, r->a[2] + 0xCu));                /* 0x00F7EE move.w $c(a2), $c(a3) */
    wr16(m, r->a[2] + 0xCu, rd16(m, r->a[2] + 0xCu) ^ 0x100u);       /* 0x00F7F4 eori.w #$100, $c(a2) */
    wr16(m, r->a[3] + 0x1Au, 0x23u);                                 /* 0x00F7FA move.w #$23, $1a(a3) */
    wr16(m, r->a[2] + 0x5Au, 0x54u);                                 /* 0x00F800 move.w #$54, $5a(a2) */
    wr16(m, r->a[3] + 0x5Au, 0u);                                    /* 0x00F806 clr.w $5a(a3) */
    wr16(m, r->a[2] + 0x10u, 0xBu);                                  /* 0x00F80A move.w #$b, $10(a2) */
    wr16(m, r->a[3] + 0x10u, 0xAu);                                  /* 0x00F810 move.w #$a, $10(a3) */
    wr16(m, r->a[2] + 0xB0u, 0u);                                    /* 0x00F816 clr.w $b0(a2) */
    wr16(m, r->a[2] + 0xB2u, 0u);                                    /* 0x00F81A clr.w $b2(a2) */
    wr32(m, r->a[2] + 0xB8u, 0xF83Cu);                               /* 0x00F81E move.l #$f83c, $b8(a2) */
    r->pc = 0x005D7Au; return 0;                                     /* 0x00F826 jmp $5d7a.w */
}
