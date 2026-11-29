/* ROM 0x0039C0: pop one entry off the free-list head at A5-0x60EE.  While the
 * head pointer is below 0x403090, take the block it points at, zero its first
 * long (a no-op when the head is in ROM), advance the head past it and hand
 * the block to Ea_0039E0 (clear 58 longs).  Otherwise just return 0 in D0.
 *
 *   0039C0  movea.l -$60ee(a5), a0
 *   0039C4  cmpa.l  #$403090, a0
 *   0039CA  bcc.b   $39DC
 *   0039CC  movea.l (a0), a4
 *   0039CE  move.l  a4, d0
 *   0039D0  clr.l   (a0)+
 *   0039D2  move.l  a0, -$60ee(a5)
 *   0039D6  bsr.w   $39E0
 *   0039DA  bra.b   $39DE
 *   0039DC  moveq   #$0, d0
 *   0039DE  rts      
 */
#include "ea_auto.h"

int Ea_0039C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = rd32(m, a5 - 0x60EEu);               /* 0x0039C0 */

    r->a[0] = a0;
    if (a0 >= 0x403090u) {                             /* 0x0039C4 cmpa.l / bcc */
        r->d[0] = 0u;                                  /* 0x0039DC moveq #0,d0 */
        r->a[7] += 4u;                                 /* 0x0039DE rts */
        return 0;
    }

    r->a[4] = rd32(m, a0);                             /* 0x0039CC movea.l (a0),a4 */
    r->d[0] = r->a[4];                                 /* 0x0039CE move.l a4,d0 */
    wr32(m, a0, 0u);                                   /* 0x0039D0 clr.l (a0)+ */
    a0 += 4u;
    r->a[0] = a0;
    wr32(m, a5 - 0x60EEu, a0);                         /* 0x0039D2 move.l a0,-$60ee(a5) */

    push_long(m, r, 0x0039DAu);                        /* 0x0039D6 bsr.w $39E0 */
    Ea_0039E0(m, r);

    r->a[7] += 4u;                                     /* 0x0039DA bra $39DE -> rts */
    return 0;
}
