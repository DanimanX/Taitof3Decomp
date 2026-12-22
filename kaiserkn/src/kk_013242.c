/* ROM 0x013242: fighter move code reached by a branch (bpl 0x0126E4): 0x013242 (animation 0x4F). */
#include "kk_auto.h"

int Kk_013242(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xF7u));         /* 0x013242 bclr.b #$3, $3(a2) */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x0Cu));                  /* 0x013248 move.w $c(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] ^ 0x0100u)); /* 0x01324C eori.w #$100, d0 */
    wr16(m, r->a[3] + 0x0Cu, (uint16_t)r->d[0]);                       /* 0x013250 move.w d0, $c(a3) */
    wr16(m, r->a[3] + 0x1Au, 0x0010u);                                 /* 0x013254 move.w #$10, $1a(a3) */
    wr16(m, a2 + 0x5Au, 0x004Fu);                                      /* 0x01325A move.w #$4f, $5a(a2) */
    wr16(m, r->a[3] + 0x5Au, 0u);                                      /* 0x013260 clr.w $5a(a3) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x013264 move.w #$b, $10(a2) */
    wr16(m, r->a[3] + 0x10u, 0x000Au);                                 /* 0x01326A move.w #$a, $10(a3) */
    wr16(m, a2 + 0xB0u, 0xFFD8u);                                      /* 0x013270 move.w #$ffd8, $b0(a2) */
    wr16(m, a2 + 0xB2u, 0x0050u);                                      /* 0x013276 move.w #$50, $b2(a2) */
    wr16(m, a2 + 0xB4u, 0x000Au);                                      /* 0x01327C move.w #$a, $b4(a2) */
    wr16(m, a2 + 0xB4u, 0x000Au);                                      /* 0x013282 move.w #$a, $b4(a2) */
    wr32(m, a2 + 0xB8u, 0x1329Au);                                     /* 0x013288 move.l #$1329a, $b8(a2) */
    wr16(m, a2 + 0xBEu, 0x00CFu);                                      /* 0x013290..0x013296 move.w #$cf, $be(a2) ; jmp $6360.w */
    r->pc = 0x006360u; return 0;
}
