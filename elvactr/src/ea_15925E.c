/* ROM 0x15925E: advance the scrolling-caption script kept at A1+0x5A2..0x5AE.
 * A0 = the current caption record (A1+0x5AA), D0 = the next delta from the
 * word table at 0x1595D0 indexed by A1+0x5A6 (0xFFFF terminates). The record
 * is emitted only when the field at A4+0xBE is the "no clamp" marker 0x8010 or
 * the new x (+0x46 + delta) has passed it; otherwise the index is parked at 5.
 * Emitting copies the template at A1+0x5A2 into the record, bumps the script
 * pointer/index and widens the box (+0x70 -= 0x20, +0x76 += 0x20).
 *
 *   15925E  a0 = $5aa(a1) ; d0 = $5a6(a1) ; a2 = 0x1595D0
 *   15926C  d0 = (a2,d0.w*2) ; cmpi.w #$ffff,d0 ; beq 1592D6 (rts)
 *   159278  cmpi.w #$8010,$be(a4) ; beq 159290
 *   159282  d1 = $46(a4) ; add.w d0,d1 ; cmp.w $be(a4),d1 ; ble 1592D0
 *   159290  (a0) = $ffff ; $2(a0) = d0 ; $6(a0) = 0 ; $12(a0) = 0
 *           a2 = $5a2(a1) ; $e(a0) = $2(a2) ; $16(a0) = (a2)
 *           $5aa(a1) += $24 ; $5ae(a1)++ ; $5a6(a1)++
 *           $70(a4) -= $20 ; $76(a4) += $20 ; rts
 *   1592D0  $5a6(a1) = 5 ; rts */
#include "ea_auto.h"

/* .w writes to a data register leave the upper half alone (the captures show
 * D0's 0x0040 high word surviving the table read). */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

int Ea_15925E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1], a4 = r->a[4];
    uint32_t a0, a2, d0, d1;
    uint16_t delta;

    a0 = rd32(m, a1 + 0x05AAu);                   /* 0x15925E movea.l $5aa(a1),a0 */
    d0 = wset(r->d[0], rd16(m, a1 + 0x05A6u));    /* 0x159262 move.w $5a6(a1),d0 */
    d1 = r->d[1];
    a2 = 0x001595D0u;                             /* 0x159266 lea $1595d0(pc),a2 */
    delta = rd16(m, a2 + 2u * (uint32_t)(int32_t)(int16_t)(uint16_t)d0); /* 0x15926C */
    d0 = wset(d0, delta);

    r->d[0] = d0;
    r->a[0] = a0;
    r->a[2] = a2;

    if (delta == 0xFFFFu) {                       /* 0x159270 cmpi/beq.w */
        r->a[7] += 4u;                            /* 0x1592D6 rts */
        return 0;
    }

    if (rd16(m, a4 + 0x00BEu) != 0x8010u) {       /* 0x159278 cmpi/beq.w */
        d1 = wset(d1, rd16(m, a4 + 0x0046u));     /* 0x159282 move.w $46(a4),d1 */
        d1 = wset(d1, (uint16_t)((uint16_t)d1 + delta)); /* 0x159286 add.w d0,d1 */
        r->d[1] = d1;
        if ((int16_t)d1 <= (int16_t)rd16(m, a4 + 0x00BEu)) { /* 0x159288 ble.w */
            wr16(m, a1 + 0x05A6u, 5u);            /* 0x1592D0 move.w #5 */
            r->a[7] += 4u;                        /* 0x1592D6 rts */
            return 0;
        }
    }

    wr16(m, a0 + 0x0000u, 0xFFFFu);               /* 0x15929A move.w #$ffff */
    wr16(m, a0 + 0x0002u, delta);                 /* 0x159290 move.w d0,$2(a0) */
    wr16(m, a0 + 0x0006u, 0u);                    /* 0x159294 move.w #0,$6(a0) */
    wr16(m, a0 + 0x0012u, 0u);                    /* 0x15929E move.w #0,$12(a0) */

    a2 = rd32(m, a1 + 0x05A2u);                   /* 0x1592A4 movea.l $5a2(a1),a2 */
    wr32(m, a0 + 0x000Eu, rd32(m, a2 + 0x2u));    /* 0x1592A8 move.l $2(a2),$e(a0) */
    wr16(m, a0 + 0x0016u, rd16(m, a2));           /* 0x1592AE move.w (a2),$16(a0) */
    r->a[2] = a2;

    wr32(m, a1 + 0x05AAu, rd32(m, a1 + 0x05AAu) + 0x24u); /* 0x1592B2 addi.l */
    wr16(m, a1 + 0x05AEu, (uint16_t)(rd16(m, a1 + 0x05AEu) + 1u)); /* 0x1592BA */
    wr16(m, a1 + 0x05A6u, (uint16_t)(rd16(m, a1 + 0x05A6u) + 1u)); /* 0x1592BE */
    wr16(m, a4 + 0x0070u, (uint16_t)(rd16(m, a4 + 0x0070u) - 0x20u)); /* 0x1592C2 */
    wr16(m, a4 + 0x0076u, (uint16_t)(rd16(m, a4 + 0x0076u) + 0x20u)); /* 0x1592C8 */

    r->a[7] += 4u;                                /* 0x1592CE rts */
    return 0;
}
