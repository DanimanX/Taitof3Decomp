/* ROM 0x0BCAC8: (re)arm an object's script. +0x4E is set to 1 and +0x58 to 0,
 * the word at +0x5C indexes the long table at 0x0BCAF2 (ext word 0x0418 at
 * 0x0BCADA: base = its own address, index D0.W sign-extended, scale 4), the
 * selected script address goes to +0x1C, A4+0x34 to +0x20, +0x44 is cleared.
 *
 *   0BCAC8  move.w #$1,$4e(a4) ; move.w #$0,$58(a4)
 *   0BCAD4  move.w $5c(a4),d0
 *   0BCAD8  move.l $bcaf2(pc,d0.w*4),d0
 *   0BCAE0  move.l d0,$1c(a4) ; lea.l $34(a4),a0 ; move.l a0,$20(a4)
 *   0BCAEC  clr.w $44(a4) ; rts */
#include "ea_auto.h"

int Ea_0BCAC8(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t d0;

    wr16(m, a4 + 0x004Eu, 0x0001u);                  /* 0x0BCAC8 */
    wr16(m, a4 + 0x0058u, 0x0000u);                  /* 0x0BCACE */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x005Cu)); /* 0x0BCAD4 */

    /* 0x0BCAD8 move.l $bcaf2(pc,d0.w*4),d0 - extension word at 0x0BCADA */
    d0 = rd32(m, 0x000BCAF2u +
              (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0] * 4u);
    r->d[0] = d0;

    wr32(m, a4 + 0x001Cu, d0);                       /* 0x0BCAE0 */
    r->a[0] = a4 + 0x0034u;                          /* 0x0BCAE4 lea.l $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);                  /* 0x0BCAE8 */
    wr16(m, a4 + 0x0044u, 0x0000u);                  /* 0x0BCAEC clr.w $44(a4) */

    r->a[7] += 4u;                                   /* 0x0BCAF0 rts */
    return 0;
}
