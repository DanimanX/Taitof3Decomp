/* ROM 0x0149E8: fighter move code reached by a branch (bpl 0x01413E): 0x0149E8 (animation 0x55). */
#include "kk_auto.h"

int Kk_0149E8(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) | 0x08u));         /* 0x0149E8 bset.b #$3, $3(a2) */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x0Cu));                  /* 0x0149EE move.w $c(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] ^ 0x0100u)); /* 0x0149F2 eori.w #$100, d0 */
    wr16(m, r->a[3] + 0x0Cu, (uint16_t)r->d[0]);                       /* 0x0149F6 move.w d0, $c(a3) */
    wr16(m, r->a[3] + 0x1Au, 0x0010u);                                 /* 0x0149FA move.w #$10, $1a(a3) */
    wr16(m, a2 + 0x5Au, 0x0055u);                                      /* 0x014A00 move.w #$55, $5a(a2) */
    wr16(m, r->a[3] + 0x5Au, 0u);                                      /* 0x014A06 clr.w $5a(a3) */
    wr16(m, a2 + 0x10u, 0x000Au);                                      /* 0x014A0A move.w #$a, $10(a2) */
    wr16(m, r->a[3] + 0x10u, 0x000Bu);                                 /* 0x014A10 move.w #$b, $10(a3) */
    wr16(m, a2 + 0xB0u, 0xFFD8u);                                      /* 0x014A16 move.w #$ffd8, $b0(a2) */
    wr16(m, a2 + 0xB2u, 0x0050u);                                      /* 0x014A1C move.w #$50, $b2(a2) */
    wr16(m, a2 + 0xB4u, 0x000Eu);                                      /* 0x014A22 move.w #$e, $b4(a2) */
    wr32(m, a2 + 0xB8u, 0x14A3Au);                                     /* 0x014A28 move.l #$14a3a, $b8(a2) */
    wr16(m, a2 + 0xBEu, 0x00CFu);                                      /* 0x014A30..0x014A36 move.w #$cf, $be(a2) ; jmp $6150.w */
    r->pc = 0x006150u; return 0;
}
