/* ROM 0x000D0C: clear task slot status words in 0x408362..0x40DF62 and mark current task slot header (0x40E162 - 2) as 0xFF00. */
#include "kk_auto.h"

int Kk_000D0C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6;

    push_long(m, r, r->a[6]);                                      /* 0x000D0C move.l a6,-(a7) */
    a6 = 0x00408362u;                                              /* 0x000D0E lea.l $408362.l,a6 */
    do {
        wr16(m, a6, 0u);                                           /* 0x000D14 clr.w (a6) */
        a6 += 0x0200u;                                             /* 0x000D16 lea.l $200(a6),a6 */
    } while (a6 < 0x0040E162u);                                    /* 0x000D1A..0x000D20 cmpa.l #$40e162,a6 ; bcs.b $d14 */

    a6 = rd32(m, 0x0040E162u);                                     /* 0x000D22 movea.l $40e162.l,a6 */
    wr16(m, a6 - 2u, 0xFF00u);                                     /* 0x000D28 move.w #$ff00,-$2(a6) */
    r->a[6] = rd32(m, r->a[7]);                                    /* 0x000D2E movea.l (a7)+,a6 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                                 /* 0x000D30 rts */
    return 0;
}
