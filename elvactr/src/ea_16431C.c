/* ROM 0x16431C: script-op "set the walk animation" for the object at A4 --
 * store the animation base 8 at A4+0x54, always clear the timer at A4+0x52,
 * then set bit 0 of the byte at A4+0xAD when the word at A4+0xAC is zero and
 * clear that same byte bit when it is non-zero:
 *
 *   16431C  move.w #$8,$54(a4)
 *   164322  bra.b  0x16432A                 (0x164324 is the +$16 alternate entry)
 *   16432A  tst.w  $ac(a4)                  ; .w test over bytes AC,AD
 *   16432E  bne.w  0x164342                 ; non-zero -> clear the flag
 *   164332  move.w #$0,$52(a4)
 *   164338  bset.b #$0,$ad(a4)              ; BYTE op: bit 0 of byte AD = bit 8 of the word
 *   16433E  bra.w  0x16434E
 *   164342  move.w #$0,$52(a4)
 *   164348  bclr.b #$0,$ad(a4)
 *   16434E  rts
 *
 * Leaf: only A4 is read, only Work RAM changes, no other register is touched
 * and the rts pops the caller's PC. The byte at A4+0xAD is the high byte of
 * the word tested at A4+0xAC, so the routine sets the flag when that word is
 * zero (post word 0x0100) and clears it otherwise (0x01FF -> 0x01FE, and
 * 0x0100 -> 0x0100, bits 1-7 of the byte untouched). */
#include "ea_auto.h"

int Ea_16431C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr16(m, a4 + 0x54u, 0x0008u);                 /* 0x16431C move.w #$8,$54(a4) */
    /* 0x164322 bra.b 0x16432A */
    if ((rd16(m, a4 + 0xACu) & 0xFFFFu) == 0u) {  /* 0x16432A tst.w ; 0x16432E bne.w */
        wr16(m, a4 + 0x52u, 0x0000u);             /* 0x164332 move.w #$0,$52(a4) */
        wr8(m, a4 + 0xADu, (uint8_t)(rd8(m, a4 + 0xADu) | 0x01u));  /* 0x164338 bset.b #$0,$ad(a4) */
    } else {
        wr16(m, a4 + 0x52u, 0x0000u);             /* 0x164342 move.w #$0,$52(a4) */
        wr8(m, a4 + 0xADu, (uint8_t)(rd8(m, a4 + 0xADu) & 0xFEu));  /* 0x164348 bclr.b #$0,$ad(a4) */
    }
    r->a[7] += 4u;                                /* 0x16434E rts */
    return 0;
}
