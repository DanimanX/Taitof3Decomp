/* ROM 0x14FD52: recycle an object into the first free slot of the A5+0x4DCA
 * list (eight long slots): for each non-zero slot take its object, run the
 * box-overlap test Ea_150172 and, if it reports a hit, store the argument A0 at
 * object+0xD4, clear object+0x56 and the slot itself, and leave D0 = the flag.
 * When no slot answers it clears D0. */
#include "ea_auto.h"

int Ea_14FD52(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t a0 = rd32(m, r->a[7] + 4u);             /* 0x14FD52 movea.l $4(a7),a0 */
    uint32_t a1 = a5 + 0x4DCAu;                      /* 0x14FD56 lea.l $4dca(a5),a1 */
    uint32_t d3 = set_word(r->d[3], 7u);             /* 0x14FD5A move.w #$7,d3 */

    r->a[0] = a0;
    for (;;) {
        r->a[1] = a1;
        r->d[3] = d3;
        if (rd32(m, a1) != 0u) {                     /* 0x14FD5E tst.l ; beq.w $14fd84 */
            uint32_t a4;
            r->a[4] = rd32(m, a1);                   /* 0x14FD64 movea.l (a1),a4 */
            r->d[0] = 0u;                            /* 0x14FD66 moveq #$0,d0 */
            push_long(m, r, 0x14FD6Cu);              /* 0x14FD68 bsr.w $150172 */
            (void)Ea_150172(m, r);
            if ((uint16_t)r->d[0] != 0u) {           /* 0x14FD6C tst.w ; beq.w */
                a4 = r->a[4];
                wr32(m, a4 + 0x00D4u, a0);           /* 0x14FD72 move.l a0,$d4(a4) */
                wr16(m, a4 + 0x0056u, 0u);           /* 0x14FD76 */
                wr32(m, a1, 0u);                     /* 0x14FD7C move.l #$0,(a1) */
                r->a[1] = a1;
                r->a[7] += 4u;                       /* 0x14FD8E rts */
                return 0;
            }
        }
        a1 += 4u;                                    /* 0x14FD84 lea.l $4(a1),a1 */
        d3 = set_word(d3, (uint16_t)(d3 - 1u));      /* 0x14FD88 dbra d3 */
        if ((uint16_t)d3 == 0xFFFFu) {               /* count exhausted */
            r->a[1] = a1;
            r->d[3] = d3;
            r->d[0] = 0u;                            /* 0x14FD8C moveq #$0,d0 */
            r->a[7] += 4u;                           /* 0x14FD8E rts */
            return 0;
        }
    }
}
