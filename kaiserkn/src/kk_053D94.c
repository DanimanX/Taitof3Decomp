/* ROM 0x053D94: load player/side byte A5+0x139F (if A2 == 0x41138A) or A5+0x13A1 (otherwise) into D7.b. */
#include "kk_auto.h"

int Kk_053D94(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t val;

    if (r->a[2] == 0x0041138Au) {                                  /* 0x053D98..0x053DA0 cmpa.l #$41138a,a2 ; beq.b $53da2 ; bra.b $53da8 */
        val = rd8(m, a5 + 0x139Fu);                                /* 0x053DA2 move.b $139f(a5),d7 ; 0x053DA6 bra.b $53dac */
    } else {
        val = rd8(m, a5 + 0x13A1u);                                /* 0x053DA8 move.b $13a1(a5),d7 */
    }
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | val;                       /* 0x053D94 move.b #0,d7 ; 0x053DA2/0x053DA8 move.b ...,d7 */
    r->a[7] += 4u;                                                 /* 0x053DAC rts */
    return 0;
}
