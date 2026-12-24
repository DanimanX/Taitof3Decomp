/* ROM 0x016270: initialize throw state 0x5A on attacker A2 / victim A3 with script 0x162B2 and tail-jump to 0x005D7A. */
#include "kk_auto.h"

int Kk_016270(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];

    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) | 0x08u));           /* 0x016270 bset.b #$3, $3(a2) */
    wr16(m, a3 + 0x0Cu, rd16(m, a2 + 0x0Cu));                      /* 0x016276 move.w $c(a2), $c(a3) */
    wr16(m, a3 + 0x0Cu, (uint16_t)(rd16(m, a3 + 0x0Cu) ^ 0x0100u));/* 0x01627C eori.w #$100, $c(a3) */
    wr16(m, a3 + 0x1Au, 0x0023u);                                  /* 0x016282 move.w #$23, $1a(a3) */
    wr16(m, a2 + 0x5Au, 0x005Au);                                  /* 0x016288 move.w #$5a, $5a(a2) */
    wr16(m, a3 + 0x5Au, 0u);                                       /* 0x01628E clr.w $5a(a3) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x016292 move.w #$b, $10(a2) */
    wr16(m, a3 + 0x10u, 0x000Au);                                  /* 0x016298 move.w #$a, $10(a3) */
    wr16(m, a2 + 0xB0u, 0u);                                       /* 0x01629E clr.w $b0(a2) */
    wr16(m, a2 + 0xB2u, 0u);                                       /* 0x0162A2 clr.w $b2(a2) */
    wr32(m, a2 + 0xB8u, 0x000162B2u);                              /* 0x0162A6 move.l #$162b2, $b8(a2) */
    return (r->pc = 0x005D7Au, Kk_005D7A(m, r));                                       /* 0x0162AE jmp $5d7a.w */
}
