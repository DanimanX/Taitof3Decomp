/* ROM 0x173E08: draw the "HARD      " option label of the difficulty row in
 * the hidden 0x173CC4 test panel (the third of the four names at 0x174C85,
 * 0x174C90, 0x174C9B, 0x174CA6, reached from the 0x173DD0 case table).
 *
 *   173E08  pea.l $174c9b          src string
 *   173E0E  jsr (a3)               -> A3 = 0x0069F4, the panel's text stamp
 *   173E10  lea.l $a(a7),a7        drop the three pushed arguments
 *   173E14  movea.l d0,a2          a2 = the end of the stamped run
 *   173E16  bra.w $173fb6          continue the panel loop
 *
 * This entry is the tail of the case body at 0x173E04: the caller has already
 * pushed the two stack arguments this slice consumes through 0x0069F4 --
 * 8(SP) = the destination run (D4+0x492, i.e. 0x61C492) and 0xC(SP) = the
 * colour word D2 (2 or 8, doubled by the stamp into the attribute byte).
 * 0x0069F4 copies "HARD      " there as (colour*2, glyph) byte pairs and
 * returns the first free destination byte in D0.
 *
 * The enclosing 0x173CC4 loop's case bodies all fall into the loop tail at
 * 0x173FB6; this capture is an ABORT capture (F3_EXIT=173FB6
 * F3_INJECT_ABORT=1), so the translation stops at that bra too and leaves
 * A7 = entry SP + 6 (the lea's 0xA past the 4-byte return address).
 *
 * jsr (a3) is data-driven: the enclosing function loads A3 = 0x0069F4 at
 * 0x173CCC, which is the value the recipe pins. Any other target returns -1. */
#include "ea_auto.h"

int Ea_173E08(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];

    push_long(m, r, 0x00174C9Bu);                   /* 0x173E08 pea.l $174c9b */
    push_long(m, r, 0x000173E10u);                  /* 0x173E0E jsr (a3) */
    if (a3 == 0x000069F4u)
        Ea_0069F4(m, r);                            /* A3 = the text stamp */
    else
        return -1;                                  /* a target we do not have */

    r->a[7] += 0x0000000Au;                         /* 0x173E10 lea.l $a(a7),a7 */
    r->a[2] = r->d[0];                              /* 0x173E14 movea.l d0,a2 */
    return 0;                                       /* 0x173E16 bra.w 0x173fb6 */
}
