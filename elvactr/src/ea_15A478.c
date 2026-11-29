/* ROM 0x15A478: reload the sprite/entry block of the object at A0 from the
 * pointer at A0+0x12: A2 = long A0+0x12; copy word (A2) to A0+0x16, long
 * 2(A2) to A0+0x0E, word 6(A2) to A0+0x0A, word 8(A2) to A0+0x0C, then add
 * the sign-extended word 0xE(A2) to the long at A0+0x12 (D0 = that delta). */
#include "ea_auto.h"

int Ea_15A478(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a0 = r->a[0];
    uint32_t a2, d0;

    a2 = rd32(m, a0 + 0x12u);                       /* 0x15A478 movea.l $12(a0),a2 */
    r->a[2] = a2;
    wr16(m, a0 + 0x16u, rd16(m, a2));               /* 0x15A47C move.w (a2),$16(a0) */
    wr32(m, a0 + 0x0Eu, rd32(m, a2 + 2u));          /* 0x15A480 move.l $2(a2),$e(a0) */
    wr16(m, a0 + 0x0Au, rd16(m, a2 + 6u));          /* 0x15A486 move.w $6(a2),$a(a0) */
    wr16(m, a0 + 0x0Cu, rd16(m, a2 + 8u));          /* 0x15A48C move.w $8(a2),$c(a0) */

    d0 = (uint32_t)(int32_t)(int16_t)rd16(m, a2 + 0x0Eu); /* 0x15A492 move.w ; ext.l */
    r->d[0] = d0;
    wr32(m, a0 + 0x12u,                             /* 0x15A498 add.l d0,$12(a0) */
         rd32(m, a0 + 0x12u) + d0);

    r->a[7] += 4u;                                  /* 0x15A49C rts */
    return 0;
}
