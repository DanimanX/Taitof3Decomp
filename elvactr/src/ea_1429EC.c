/* ROM 0x1429EC: animation-frame countdown on the object in A4: decrement the
 * word at $36(A4); when it drops to <= 0 advance the 2-bit phase at $34(A4)
 * (wrapping 0..3) and reload $36(A4) from the 4-entry word table at 0x142A0E.
 *
 *   1429EC  subq.w #$1,$36(A4)
 *   1429F0  bgt.w 142A0C                ; still counting -> rts
 *   1429F4  addq.w #$1,$34(A4)
 *   1429F8  andi.w #$3,$34(A4)
 *   1429FE  move.w $34(A4),D0
 *   142A02  move.w $142A0E(PC,D0.w),$36(A4)   ; ext word at 142A04, disp 0x0A
 *   142A08  nop ; 142A0A nop ; 142A0C rts
 *
 * Table at 0x142A0E: 0008 0008 0008 0008 */
#include "ea_auto.h"

int Ea_1429EC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;
    int32_t idx;

    w = (uint16_t)(rd16(m, a4 + 0x0036u) - 1u);       /* 0x1429EC subq.w #1,$36(A4) */
    wr16(m, a4 + 0x0036u, w);
    if ((int16_t)w > 0)                               /* 0x1429F0 bgt.w */
        goto l_rts;

    wr16(m, a4 + 0x0034u, (uint16_t)(rd16(m, a4 + 0x0034u) + 1u)); /* 0x1429F4 */
    wr16(m, a4 + 0x0034u, (uint16_t)(rd16(m, a4 + 0x0034u) & 0x0003u)); /* 0x1429F8 */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)rd16(m, a4 + 0x0034u); /* 0x1429FE */
    idx = (int32_t)(int16_t)(uint16_t)r->d[0];        /* d8(PC,D0.w): word index */
    /* 0x142A02 move.w (0x142A04+0x0A,D0.w),$36(A4) */
    wr16(m, a4 + 0x0036u, rd16(m, (uint32_t)(0x142A04 + 0x0A + idx * 2)));

l_rts:
    r->a[7] = r->a[7] + 4u;                           /* 0x142A0C rts */
    return 0;
}
