/* ROM 0x0CEACC: tick boss hit-flash timer A6+0x6F, apply damage when bit 4 of
 * A6+3 is set (decrementing A6+0x60 and A5+0x6F0C), and when HP A6+0x60 <= 0
 * switch *(A4) to 0x0CE550, set anim 0x0CDF2C, A5+0x6EFD = 1, A6+0x6C = 0. */
#include "bb_auto.h"

int Bb_0CEACC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint8_t f6f = rd8(m, a6 + 0x6Fu);
    uint16_t hp;

    if (!(f6f & 0x80u) && f6f != 0u)            /* 0x0CEACC..0x0CEAD2 */
        wr8(m, a6 + 0x6Fu, (uint8_t)(f6f - 1u)); /* 0x0CEAD4 subq.b #$1,$6f(a6) */
    if (rd8(m, a6 + 3u) & 0x10u) {              /* 0x0CEAD8 btst.b #$4,$3(a6) */
        wr16(m, a6 + 0x60u, (uint16_t)(rd16(m, a6 + 0x60u) - 1u)); /* 0x0CEAE0 */
        wr16(m, a5 + 0x6F0Cu, (uint16_t)(rd16(m, a5 + 0x6F0Cu) - 1u)); /* 0x0CEAE4 */
        wr8(m, a6 + 0x6Fu, 4u);                 /* 0x0CEAE8 move.b #$4,$6f(a6) */
        wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) & ~0x10u)); /* 0x0CEAEE bclr.b #$4,$3(a6) */
    }
    hp = rd16(m, a6 + 0x60u);                   /* 0x0CEAF4 tst.w $60(a6) */
    if (hp == 0u || (hp & 0x8000u)) {           /* 0x0CEAF8 beq / 0x0CEAFA bpl */
        wr32(m, r->a[4], 0x000CE550u);          /* 0x0CEAFC move.l #$ce550,(a4) */
        wr32(m, a6 + 0x26u, 0x000CDF2Cu);       /* 0x0CEB02 */
        wr32(m, a6 + 0x2Au, 0x000CDF2Cu);       /* 0x0CEB0A */
        wr16(m, a6 + 0x2Eu, 0u);                /* 0x0CEB12 clr.w $2e(a6) */
        wr8(m, a5 + 0x6EFDu, 1u);               /* 0x0CEB16 move.b #$1,$6efd(a5) */
        wr8(m, a6 + 0x6Cu, 0u);                 /* 0x0CEB1C clr.b $6c(a6) */
    }
    r->a[7] += 4u;                              /* 0x0CEB20 rts */
    return 0;
}
