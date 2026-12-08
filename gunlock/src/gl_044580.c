/* ROM 0x044580: decelerate the sub-block velocity at A4+0x18/+0x1C. If the
 * eighth-step (velocity >> 3) is within [-8,8] on both axes the full velocity
 * is subtracted (hard stop), otherwise only the eighth, then the position at
 * A4+0x08/+0x0C is integrated with the velocity (shared tail 0x0445DA).
 *
 *   044580  movem.l $18(a4),d0-d1 ; asr.l #3,d0 ; asr.l #3,d1
 *   04458A..0445A8  both words of both axes must lie in [-8,8]
 *   0445AA  else D0/D1 = full $18/$1c velocity
 *   0445B2  sub.l d0,$18(a4) ; sub.l d1,$1c(a4) ; bra $445da
 */
#include "gl_auto.h"

int Gl_044580(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1;
    int32_t s0, s1;

    d0 = rd32(m, a4 + 0x18u);                      /* 0x044580 movem.l $18(a4),d0-d1 */
    d1 = rd32(m, a4 + 0x1Cu);
    s0 = (int32_t)d0 >> 3;                         /* 0x044586 asr.l #3,d0 */
    s1 = (int32_t)d1 >> 3;                         /* 0x044588 asr.l #3,d1 */
    if (s0 < -8 || s0 > 8 || s1 < -8 || s1 > 8) {  /* 0x04458A..0x0445A8 */
        d0 = (uint32_t)s0;                         /* 0x04458A/0x044598 path */
        d1 = (uint32_t)s1;
    } else {
        d0 = rd32(m, a4 + 0x18u);                  /* 0x0445AA move.l $18(a4),d0 */
        d1 = rd32(m, a4 + 0x1Cu);                  /* 0x0445AE move.l $1c(a4),d1 */
    }
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) - d0); /* 0x0445B2 sub.l d0,$18(a4) */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) - d1); /* 0x0445B6 sub.l d1,$1c(a4) */

    /* 0x0445BA bra.b $445da (shared tail) */
    d0 = rd32(m, a4 + 0x18u);                      /* 0x0445DA movem.l $18(a4),d0-d1 */
    d1 = rd32(m, a4 + 0x1Cu);
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d0); /* 0x0445E0 add.l d0,$8(a4) */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d1); /* 0x0445E4 add.l d1,$c(a4) */
    r->d[0] = d0;
    r->d[1] = d1;

    r->a[7] += 4u;                                 /* 0x0445E8 rts */
    return 0;
}
