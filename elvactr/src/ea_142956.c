/* ROM 0x142956: state 5 of the effect-object dispatcher at 0x142760
 * (A4+0x1C indexes that table; entry 4 is 0x14290C, 5 this one, 6 0x14297A,
 * 7 0x14295C). It is the 0x14290C "swinging shadow" tick preceded by one
 * step of the vertical integrator:
 *
 *   142956  bsr.w $1429ae   ; A4+0x1E += A4+0x26 ; A4+0x26 += 0x400
 *   14295A  bra.b $14290c   ; tail entry into Ea_14290C (same A4/A5, no
 *                           ; return address pushed: its rts pops the
 *                           ; caller's PC, like this entry's own rts would)
 *
 * The bsr leaves D0 = the pre-step A4+0x26; 0x14290C only writes D0.w, so the
 * high half of D0 survives from 0x1429AE into the returned register file. */
#include "ea_auto.h"

int Ea_142956(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0014295Au);                  /* 0x142956 bsr.w $1429ae */
    Ea_1429AE(m, r);                               /* pops its return address */

    return Ea_14290C(m, r);                        /* 0x14295A bra.b $14290c */
}
