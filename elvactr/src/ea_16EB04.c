/* ROM 0x16EB04: seed the animation/coordinate word at A4+0xE8 from the facing
 * flag at A4+0xAC: -1 (0xFFFF) when the flag is non-zero, +1 when it is zero.
 *
 *   16EB04  tst.w $ac(a4)
 *   16EB08  beq.b $16EB12
 *   16EB0A  move.w #$ffff,$e8(a4)
 *   16EB10  bra.b $16eb18
 *   16EB12  move.w #$1,$e8(a4)
 *   16EB18  rts
 *
 * No register changes: tst.w sets the condition codes only and both moves
 * target memory, so the only visible effect is the word at A4+0xE8. */
#include "ea_auto.h"

int Ea_16EB04(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];

    if (rd16(m, a4 + 0xACu) == 0u) {                   /* 0x16EB04 tst.w ; beq */
        wr16(m, a4 + 0xE8u, 0x0001u);                  /* 0x16EB12 */
    } else {
        wr16(m, a4 + 0xE8u, 0xFFFFu);                  /* 0x16EB0A */
    }

    r->a[7] = sp + 4u;                                 /* 0x16EB18 rts */
    return 0;
}
