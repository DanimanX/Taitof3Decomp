/* ROM 0x026170: reset the two 0x61C000/0x61CC00 sprite blocks to their idle
 * frames (two 0x80-byte rows each, plus the two mirrored 0xE2xx/0xE4xx rows)
 * and point the two A5 task slots (-0x342C, -0x332C) at the 0x026220 state
 * with a zero counter. */
#include "gl_auto.h"

int Gl_026170(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0;

    a0 = 0x0061C000u;                                                  /* 0x026170 lea.l $61c000.l,a0 */
    wr16(m, a0 + 0x000u, 0x6208u);                                     /* 0x026176 move.w #$6208,(a0) */
    wr16(m, a0 + 0x002u, 0x6206u);                                     /* 0x02617A move.w #$6206,2(a0) */
    wr16(m, a0 + 0x080u, 0x6209u);                                     /* 0x026180 move.w #$6209,$80(a0) */
    wr16(m, a0 + 0x082u, 0x6207u);                                     /* 0x026186 move.w #$6207,$82(a0) */
    wr16(m, a0 + 0x084u, 0x6205u);                                     /* 0x02618C move.w #$6205,$84(a0) */
    wr16(m, a0 + 0x086u, 0x0000u);                                     /* 0x026192 clr.w $86(a0) */
    wr16(m, a0 + 0x100u, 0xE209u);                                     /* 0x026196 move.w #$e209,$100(a0) */
    wr16(m, a0 + 0x102u, 0xE207u);                                     /* 0x02619C move.w #$e207,$102(a0) */
    wr16(m, a0 + 0x104u, 0xE205u);                                     /* 0x0261A2 move.w #$e205,$104(a0) */
    wr16(m, a0 + 0x106u, 0x0000u);                                     /* 0x0261A8 clr.w $106(a0) */
    wr16(m, a0 + 0x180u, 0xE208u);                                     /* 0x0261AC move.w #$e208,$180(a0) */
    wr16(m, a0 + 0x182u, 0xE206u);                                     /* 0x0261B2 move.w #$e206,$182(a0) */

    a0 = 0x0061CC00u;                                                  /* 0x0261B8 lea.l $61cc00.l,a0 */
    wr16(m, a0 + 0x000u, 0x6408u);                                     /* 0x0261BE move.w #$6408,(a0) */
    wr16(m, a0 + 0x002u, 0x6406u);                                     /* 0x0261C2 move.w #$6406,2(a0) */
    wr16(m, a0 + 0x080u, 0x6409u);                                     /* 0x0261C8 move.w #$6409,$80(a0) */
    wr16(m, a0 + 0x082u, 0x6407u);                                     /* 0x0261CE move.w #$6407,$82(a0) */
    wr16(m, a0 + 0x084u, 0x6405u);                                     /* 0x0261D4 move.w #$6405,$84(a0) */
    wr16(m, a0 + 0x086u, 0x0000u);                                     /* 0x0261DA clr.w $86(a0) */
    wr16(m, a0 + 0x100u, 0xE409u);                                     /* 0x0261DE move.w #$e409,$100(a0) */
    wr16(m, a0 + 0x102u, 0xE407u);                                     /* 0x0261E4 move.w #$e407,$102(a0) */
    wr16(m, a0 + 0x104u, 0xE405u);                                     /* 0x0261EA move.w #$e405,$104(a0) */
    wr16(m, a0 + 0x106u, 0x0000u);                                     /* 0x0261F0 clr.w $106(a0) */
    wr16(m, a0 + 0x180u, 0xE408u);                                     /* 0x0261F4 move.w #$e408,$180(a0) */
    wr16(m, a0 + 0x182u, 0xE406u);                                     /* 0x0261FA move.w #$e406,$182(a0) */

    wr32(m, r->a[5] - 0x342Cu, 0x00026220u);                           /* 0x026200 move.l #$26220,-$342c(a5) */
    wr16(m, r->a[5] - 0x3428u, 0x0000u);                               /* 0x026208 clr.w -$3428(a5) */
    wr32(m, r->a[5] - 0x332Cu, 0x00026220u);                           /* 0x02620C move.l #$26220,-$332c(a5) */
    wr16(m, r->a[5] - 0x3328u, 0x0000u);                               /* 0x026214 clr.w -$3328(a5) */

    r->a[0] = a0;                                                      /* lea leaves A0 = 0x61CC00 */
    r->a[7] += 4u;                                                     /* 0x026218 rts */
    return 0;
}
