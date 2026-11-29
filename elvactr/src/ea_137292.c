/* ROM 0x137292: entry of the attract "RED AFTER IMAGE" banner object's script:
 * queue sound id 0x66 through 0x2F3A, then fall straight through into the
 * object's per-frame body at 0x13729E (0x137FCA scroll + gfx strip blit, the
 * +0x20 ballistic / +0x24 sine-table branch, 0x137F66 glyph strings,
 * 0x13807A sprite records, 0x13836A frame index and 0x138176 overlay) and let
 * that body's own rts (0x1372E0 / 0x137318) return to our caller.
 *
 *   137292  move.w #$66,-(a7)
 *   137296  jsr    $2f3a.l          ; drops the 2-byte argument itself
 *   13729C  addq.l #$2,a7
 *   13729E  bsr 137FCA ... rts     ; Ea_13729E, entered with a7 = entry SP */
#include "ea_auto.h"

int Ea_137292(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d1_hi = r->d[1] & 0xFFFF0000u;

    push_word(m, r, 0x0066u);                     /* 0x137292 move.w #$66,-(a7) */
    push_long(m, r, 0x13729Cu);                   /* 0x137296 jsr $2f3a.l */
    Ea_002F3A(m, r);                              /* leaves a7 at the argument */
    r->a[7] += 2u;                                /* 0x13729C addq.l #$2,a7 */

    /* 0x13729E: the body is a separate translated function reached by
     * fall-through; a7 now points at our caller's return address, exactly the
     * stack 13729E expects, and its rts pops it (a7 = entry SP + 4). */
    Ea_13729E(m, r);

    /* No instruction of this body writes the high half of D1: 0x138006 does
     * `move.w d0,d1` and every later touch is a .w op, so the high word is
     * still the one we entered with. Ea_13729E's 0x138006 line clears it
     * instead of copying the low word, so put it back. */
    r->d[1] = d1_hi | (r->d[1] & 0x0000FFFFu);
    return 0;
}
