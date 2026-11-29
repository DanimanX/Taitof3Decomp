/* ROM 0x0B02E2: when A4+0x04 holds a live object, clear its +0x10 word unless
 * bit 5 of that byte is set, arm the sub-state 2 at A4+0x56 and (when bit 14
 * of A4+0x5E is set) add 6 to it. */
#include "ea_auto.h"

int Ea_0B02E2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = rd32(m, a4 + 4u);                /* 0x0B02E2 move.l $4(a4),d0 */

    r->d[0] = d0;
    if (d0 == 0u)                                  /* 0x0B02E6 beq */
        goto done;
    r->a[0] = d0;                                  /* 0x0B02E8 movea.l d0,a0 */
    if ((rd8(m, d0 + 0x10u) & 0x20u) == 0u)        /* 0x0B02EA btst.b #$5,$10(a0) ; bne */
        wr16(m, d0 + 0x10u, 0u);                   /* 0x0B02F2 clr.w $10(a0) */
    wr16(m, a4 + 0x56u, 2u);                       /* 0x0B02F6 move.w #$2,$56(a4) */
    if ((rd16(m, a4 + 0x5Eu) & 0x0002u) != 0u)     /* 0x0B02FC bftst $5e(a4){14:1} ; beq */
        wr16(m, a4 + 0x56u, (uint16_t)(rd16(m, a4 + 0x56u) + 6u)); /* 0x0B0304 */
done:
    r->a[7] += 4u;                                 /* 0x0B0308 rts */
    return 0;
}
