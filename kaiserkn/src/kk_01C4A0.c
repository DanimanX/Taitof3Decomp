/* ROM 0x01C4A0: parts of a fighter move, entered by branches of its neighbours. */
#include "kk_auto.h"

int Kk_01C4A0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) | 0x08u));         /* 0x01C4A0 bset.b #$3, $3(a2) */
    wr16(m, r->a[3] + 0x0Cu, rd16(m, a2 + 0x0Cu));                     /* 0x01C4A6 move.w $c(a2), $c(a3) */
    wr16(m, r->a[3] + 0x0Cu, (uint16_t)(rd16(m, r->a[3] + 0x0Cu) ^ 0x0100u)); /* 0x01C4AC eori.w #$100, $c(a3) */
    wr16(m, r->a[3] + 0x1Au, 0x0010u);                                 /* 0x01C4B2 move.w #$10, $1a(a3) */
    wr16(m, a2 + 0x5Au, 0x0059u);                                      /* 0x01C4B8 move.w #$59, $5a(a2) */
    wr16(m, r->a[3] + 0x5Au, 0u);                                      /* 0x01C4BE clr.w $5a(a3) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x01C4C2 move.w #$b, $10(a2) */
    wr16(m, r->a[3] + 0x10u, 0x000Au);                                 /* 0x01C4C8 move.w #$a, $10(a3) */
    wr16(m, a2 + 0xB0u, 0xFFE0u);                                      /* 0x01C4CE move.w #$ffe0, $b0(a2) */
    wr16(m, a2 + 0xB2u, 0x0054u);                                      /* 0x01C4D4 move.w #$54, $b2(a2) */
    wr16(m, a2 + 0xB4u, 0x000Eu);                                      /* 0x01C4DA move.w #$e, $b4(a2) */
    wr16(m, a2 + 0xBEu, 0x00CFu);                                      /* 0x01C4E0 move.w #$cf, $be(a2) */
    wr32(m, a2 + 0xB8u, 0u);                                           /* 0x01C4E6..0x01C4EA clr.l $b8(a2) ; jmp $6150.w */
    r->pc = 0x006150u; return 0;
}
