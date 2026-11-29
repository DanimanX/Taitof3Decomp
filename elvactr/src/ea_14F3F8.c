/* ROM 0x14F3F8: when A5+0x1BD9 is clear and (D0 = A4+0xD2 + 0x200) is below
 * the A5+0x1BAC limit, mark the object's A4+0x5E status word with the two
 * "out of bounds" bits: BFSET {1:1} (bit 14) and BFSET {2:1} (bit 13).
 *
 *   14F3F8  tst.b $1bd9(a5) ; bne 0x14F41C
 *   14F400  d0.w = word $d2(a4) + 0x200 ; cmp.w $1bac(a5),d0 ; bge 0x14F41C
 *   14F410  bfset $5e(a4){1:1} ; 14F416 bfset $5e(a4){2:1} ; rts */
#include "ea_auto.h"

int Ea_14F3F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t d0;

    if (rd8(m, a5 + 0x1BD9u) != 0u) {               /* 0x14F3F8 tst.b ; 0x14F3FC bne */
        r->a[7] += 4u;                              /* 0x14F41C rts */
        return 0;
    }

    d0 = (uint16_t)(rd16(m, a4 + 0x00D2u) + 0x0200u); /* 0x14F400 move.w $d2(a4),d0 */
    r->d[0] = set_word(r->d[0], d0);                  /* 0x14F404 addi.w #$200 */

    if ((int16_t)d0 >= (int16_t)rd16(m, a5 + 0x1BACu)) { /* 0x14F408 cmp.w ; 0x14F40C bge */
        r->a[7] += 4u;                              /* 0x14F41C rts */
        return 0;
    }

    /* BFSET {1:1} / {2:1} at A4+0x5E: memory bitfields count from the MSB of
     * the first byte, so offsets 1 and 2 are word bits 14 and 13. */
    wr16(m, a4 + 0x005Eu, rd16(m, a4 + 0x005Eu) | 0x4000u); /* 0x14F410 */
    wr16(m, a4 + 0x005Eu, rd16(m, a4 + 0x005Eu) | 0x2000u); /* 0x14F416 */
    r->a[7] += 4u;                                  /* 0x14F41C rts */
    return 0;
}
