/* ROM 0x0AAA7C: if the "leave" flag (bit 13 of the word at A4+0x5E) is set,
 * clear it and decrement the word counter at A5-0x60B4; then arm A4+0x52 = 0
 * and A4+0x54 = 2 and return.
 *
 *   0AAA7C  bftst $5e(a4){13:1} ; 0AAA82 beq.b $aaa8e
 *   0AAA84  bfclr $5e(a4){13:1}      (bit 2 of the word at A4+0x5E)
 *   0AAA8A  subq.w #$1,-$60b4(a5)
 *   0AAA8E  clr.w $52(a4) ; 0AAA92 move.w #$2,$54(a4) ; 0AAA98 rts */
#include "ea_auto.h"

int Ea_0AAA7C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t w;

    /* 0x0AAA7C bftst $5e(a4){13:1} ; 0x0AAA82 beq.b $aaa8e
     * word field: bit 15-13 = 2 -> mask 0x0004 */
    w = rd16(m, a4 + 0x005Eu);
    if ((w & 0x0004u) != 0u) {
        wr16(m, a4 + 0x005Eu, (uint16_t)(w & (uint16_t)~0x0004u)); /* 0x0AAA84 bfclr */
        wr16(m, a5 - 0x60B4u, (uint16_t)(rd16(m, a5 - 0x60B4u) - 1u)); /* 0x0AAA8A */
    }
    wr16(m, a4 + 0x0052u, 0u);                   /* 0x0AAA8E clr.w $52(a4) */
    wr16(m, a4 + 0x0054u, 0x0002u);              /* 0x0AAA92 move.w #$2,$54(a4) */

    r->a[7] += 4u;                               /* 0x0AAA98 rts */
    return 0;
}
