/* ROM 0x0A81BA: store a direction word (+8, or -8 when the flag word at
 * A4+0xAC is non-zero) into A4+0x52:
 *
 *   0A81BA  move.w #8,D0
 *   0A81BE  tst.w A4+0xAC
 *   0A81C2  beq.b 0A81C6      ; flag clear -> keep +8
 *   0A81C4  neg.w D0          ; flag set   -> -8
 *   0A81C6  move.w D0,A4+0x52
 *   0A81CA  rts
 *
 * Only the low word of D0 changes; every other register is untouched. */
#include "ea_auto.h"

int Ea_0A81BA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d0w;

    d0w = 0x0008u;                                  /* 0x0A81BA move.w #$8,D0 */

    if (rd16(m, a4 + 0x00ACu) != 0u)                /* 0x0A81BE tst.w / 0x0A81C2 beq.b */
        d0w = (uint16_t)-d0w;                       /* 0x0A81C4 neg.w D0 */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    wr16(m, a4 + 0x0052u, d0w);                     /* 0x0A81C6 move.w D0,A4+$52 */

    r->a[7] = r->a[7] + 4u;                         /* 0x0A81CA rts */
    return 0;
}
