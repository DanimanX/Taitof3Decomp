/* ROM 0x01B4A0: draw a sequence of text blocks via 0x01B434 from a list
 * at SP+4: word count-1 followed by (long dest, word attr, long src) records.
 * Fixed (r6 stack check): the list count lives in D0 (0x01B4A8 move.w (a0)+,d0)
 * as in the ROM, so 0x01B434's movem frame saves the count, not the caller's D0. */
#include "bb_auto.h"

static int s_01B4A0(const f3mem_t *m, f3regs_t *r)
{
    /* the wrapper already wrote the 0x01B4A0 movem.l d0/a0 frame */
    uint32_t a0 = rd32(m, r->a[7] + 0xCu);      /* 0x01B4A4 movea.l $c(a7),a0 */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a0); /* 0x01B4A8 move.w (a0)+,d0 */
    a0 += 2u;
    for (;;) {
        uint16_t d0 = (uint16_t)r->d[0];
        uint32_t dest = rd32(m, a0);            /* 0x01B4AA move.l (a0)+,-(a7) */
        uint16_t attr = rd16(m, a0 + 4u);       /* 0x01B4AC move.w (a0)+,-(a7) */
        uint32_t src = rd32(m, a0 + 6u);        /* 0x01B4AE move.l (a0)+,-(a7) */

        a0 += 10u;
        r->a[7] -= 10u;
        wr32(m, r->a[7] + 6u, dest);
        wr16(m, r->a[7] + 4u, attr);
        wr32(m, r->a[7], src);
        r->a[0] = a0;                           /* 0x01B4AA-0x01B4AE (a0)+ postincrements */
        push_long(m, r, 0x0001B4B4u);           /* 0x01B4B0 bsr.w $1b434 */
        Bb_01B434_copy(m, r);
        r->a[7] += 10u;                         /* 0x01B4B4 lea $a(a7),a7 */
        d0 = (uint16_t)(d0 - 1u);               /* 0x01B4B8 dbra d0,$1b4aa */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        if (d0 == 0xFFFFu)
            break;
    }
    /* 0x01B4BC movem.l (a7)+,d0/a0 ; 0x01B4C0 rts: the wrapper restores both
     * from the frame it wrote. */
    return 0;
}

/* prologue/epilogue restore: the ROM saves d0/a0 at entry (movem.l d0/a0,-(a7))
 * and pops it before the rts; the body is s_01B4A0 (unchanged translation). */
int Bb_01B4A0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7];
    int rc;

    r->a[7] = sp0 - 0x8u;                    /* movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0x00u, r->d[0]);
    wr32(m, r->a[7] + 0x04u, r->a[0]);
    rc = s_01B4A0(m, r);
    /* 0x01B4BC movem.l (a7)+,d0/a0: both come back from the entry frame */
    r->d[0] = rd32(m, sp0 - 0x8u);
    r->a[0] = rd32(m, sp0 - 0x4u);
    r->a[7] = sp0 + 4u;                     /* 0x01B4C0 rts */
    return rc;
}
