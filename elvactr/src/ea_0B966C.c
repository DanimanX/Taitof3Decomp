/* ROM 0x0B966C: tail of the actor "clean cell" gate at 0x0B965E (the jsr
 * 0x0BD546 at 0x0B9666 returns here, which is why the PC trace seeds a
 * function at this address).  When the flags left by the caller are not
 * "equal" it answers 0xFFFF; otherwise it takes the actor's world X (A2+4),
 * subtracts the camera X at A5+0x1BC4 and range-tests the difference against
 * the signed bounds {0xFFF6, 0x014A} = [-10, 330] at 0x0B9688 (cmp2.w carries
 * a full-format PC EA, so its table sits two bytes past capstone's target):
 * D0.w = 0 inside, 0xFFFF (bcs) outside.  Only the low word of D0 changes.
 *
 *   0B966C  bne.b 0B9682
 *   0B966E  move.w $4(A2),D0
 *   0B9672  sub.w $1BC4(A5),D0
 *   0B9676  cmp2.w (0B9686,PC),D0      ; bounds 0B9688: FFF6, 014A
 *   0B967C  bcs.b 0B9682
 *   0B967E  clr.w D0
 *   0B9680  rts
 *   0B9682  move.w #$FFFF,D0
 *   0B9686  rts
 *
 * No other register, no memory, is touched; A7 = entry SP + 4 after the rts. */
#include "ea_auto.h"

/* cmp2.w bounds {lo, hi} at ea: C (bcs) set when v is outside, signed and
 * inclusive at both ends. */
static int cmp2_w_outside(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea), hi = (int16_t)rd16(m, ea + 2u);
    return (int16_t)v < lo || (int16_t)v > hi;
}

int Ea_0B966C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2], a5 = r->a[5];
    uint32_t d0 = r->d[0];
    uint16_t t;

    /* 0x0B966C bne.b 0x0B9682: the Z flag on entry decides it (0x0BD546 left
     * it Z=1 for a free cell, Z=0 for a blocked one). The capture must carry
     * the SR column - F3_SRCOL=1 and F3_EXITPC=1, see elvactr/work/recipes/
     * 0B966C.env - so that r->sr holds the caller's flags. */
    if (!(r->sr & 0x0004u)) {
        d0 = set_word(d0, 0xFFFFu);                 /* 0x0B9682 move.w #$ffff,d0 */
        r->d[0] = d0;
        r->a[7] += 4u;                              /* 0x0B9686 rts */
        return 0;
    }

    t = (uint16_t)(rd16(m, a2 + 4u) - rd16(m, a5 + 0x1BC4u)); /* 0x0B966E..0x0B9672 */
    if (cmp2_w_outside(m, 0x0B9688u, t)) {          /* 0x0B9676 cmp2 ; 0x0B967C bcs */
        d0 = set_word(d0, 0xFFFFu);                 /* 0x0B9682 move.w #$ffff,d0 */
    } else {
        d0 = set_word(d0, 0x0000u);                 /* 0x0B967E clr.w d0 */
    }
    r->d[0] = d0;
    r->a[7] += 4u;                                  /* 0x0B9680 / 0x0B9686 rts */
    return 0;
}
