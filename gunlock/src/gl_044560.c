/* ROM 0x044560: ease the sub-block velocity at A4+0x18/+0x1C one eighth of the
 * way toward the targets at A4+0x88/+0x8C, then integrate the position at
 * A4+0x08/+0x0C with the new velocity (shared tail 0x0445DA).
 *
 *   044560  movem.l $88(a4),d0-d1      D0 = target x, D1 = target y
 *   044566  move.l d0,d2 ; move.l d1,d3
 *   04456A  sub.l $18(a4),d0 ; sub.l $1c(a4),d1
 *   044572  asr.l #3,d0 ; asr.l #3,d1
 *   044576  add.l d0,$18(a4) ; add.l d1,$1c(a4)
 *   04457E  bra.b $445da                (shared tail)
 *   0445DA  movem.l $18(a4),d0-d1
 *   0445E0  add.l d0,$8(a4) ; add.l d1,$c(a4) ; rts
 */
#include "gl_auto.h"

int Gl_044560(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1;

    d0 = rd32(m, a4 + 0x88u);                      /* 0x044560 movem.l $88(a4),d0-d1 */
    d1 = rd32(m, a4 + 0x8Cu);
    r->d[2] = d0;                                  /* 0x044566 move.l d0,d2 */
    r->d[3] = d1;                                  /* 0x044568 move.l d1,d3 */
    d0 -= rd32(m, a4 + 0x18u);                     /* 0x04456A sub.l $18(a4),d0 */
    d1 -= rd32(m, a4 + 0x1Cu);                     /* 0x04456E sub.l $1c(a4),d1 */
    d0 = (uint32_t)((int32_t)d0 >> 3);             /* 0x044572 asr.l #3,d0 */
    d1 = (uint32_t)((int32_t)d1 >> 3);             /* 0x044574 asr.l #3,d1 */
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + d0); /* 0x044576 add.l d0,$18(a4) */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + d1); /* 0x04457A add.l d1,$1c(a4) */

    /* 0x04457E bra.b $445da (shared tail) */
    d0 = rd32(m, a4 + 0x18u);                      /* 0x0445DA movem.l $18(a4),d0-d1 */
    d1 = rd32(m, a4 + 0x1Cu);
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d0); /* 0x0445E0 add.l d0,$8(a4) */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d1); /* 0x0445E4 add.l d1,$c(a4) */
    r->d[0] = d0;
    r->d[1] = d1;

    r->a[7] += 4u;                                 /* 0x0445E8 rts */
    return 0;
}
