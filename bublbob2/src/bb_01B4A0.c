/* ROM 0x01B4A0: draw a sequence of text blocks via 0x01B434 from a list
 * at SP+4: word count-1 followed by (long dest, word attr, long src) records. */
#include "bb_auto.h"

int Bb_01B4A0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sv_d0 = r->d[0], sv_a0 = r->a[0];
    uint32_t a0 = rd32(m, r->a[7] + 4u);        /* 0x01B4A0 movem.l d0/a0,-(a7); 0x01B4A4 movea.l $c(a7),a0 */
    uint16_t d0 = rd16(m, a0);                  /* 0x01B4A8 move.w (a0)+,d0 */

    r->a[7] -= 8u;
    wr32(m, r->a[7], sv_d0);
    wr32(m, r->a[7] + 4u, sv_a0);
    a0 += 2u;
    for (;;) {
        uint32_t dest = rd32(m, a0);            /* 0x01B4AA move.l (a0)+,-(a7) */
        uint16_t attr = rd16(m, a0 + 4u);       /* 0x01B4AC move.w (a0)+,-(a7) */
        uint32_t src = rd32(m, a0 + 6u);        /* 0x01B4AE move.l (a0)+,-(a7) */

        a0 += 10u;
        r->a[7] -= 10u;
        wr32(m, r->a[7] + 6u, dest);
        wr16(m, r->a[7] + 4u, attr);
        wr32(m, r->a[7], src);
        push_long(m, r, 0x0001B4B4u);           /* 0x01B4B0 bsr.w $1b434 */
        Bb_01B434_copy(m, r);
        r->a[7] += 10u;                         /* 0x01B4B4 lea $a(a7),a7 */
        d0 = (uint16_t)(d0 - 1u);               /* 0x01B4B8 dbra d0,$1b4aa */
        if (d0 == 0xFFFFu)
            break;
    }
    r->d[0] = sv_d0;                            /* 0x01B4BC movem.l (a7)+,d0/a0 */
    r->a[0] = sv_a0;
    r->a[7] += 12u;                             /* 0x01B4C0 rts */
    return 0;
}
