/* ROM 0x0C3D00: run the object's "invulnerable flash" countdown. While the
 * A4+0xB2 word is non-zero it keeps re-arming the sprite attribute at A0+2
 * with 0x28, then decrements the A4+0xB4 timer; when the timer drops to zero
 * or below both A4+0xB4 and A4+0xB2 are cleared. D0 = -1 on every path.
 *
 *   0C3D00  tst.w $b2(a4) ; beq.b 0C3D0C
 *   0C3D06  move.w #$28,$2(a0)
 *   0C3D0C  tst.w $b2(a4) ; beq.b 0C3D20
 *   0C3D12  subq.w #1,$b4(a4) ; bgt.b 0C3D20
 *   0C3D18  clr.w $b4(a4) ; clr.w $b2(a4)
 *   0C3D20  moveq #$ff,d0 ; rts */
#include "ea_auto.h"

int Ea_0C3D00(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a0 = r->a[0];

    if (rd16(m, a4 + 0x00B2u) != 0u)               /* 0x0C3D00 tst.w / 0x0C3D04 beq */
        wr16(m, a0 + 0x0002u, 0x0028u);            /* 0x0C3D06 */

    if (rd16(m, a4 + 0x00B2u) != 0u) {             /* 0x0C3D0C tst.w / 0x0C3D10 beq */
        uint16_t v = (uint16_t)(rd16(m, a4 + 0x00B4u) - 1u); /* 0x0C3D12 subq.w */

        wr16(m, a4 + 0x00B4u, v);
        if ((int16_t)v <= 0) {                     /* 0x0C3D16 bgt.b */
            wr16(m, a4 + 0x00B4u, 0u);             /* 0x0C3D18 clr.w */
            wr16(m, a4 + 0x00B2u, 0u);             /* 0x0C3D1C clr.w */
        }
    }

    r->d[0] = 0xFFFFFFFFu;                         /* 0x0C3D20 moveq #$ff (sign-extended) */
    r->a[7] += 4u;                                 /* 0x0C3D22 rts */
    return 0;
}
