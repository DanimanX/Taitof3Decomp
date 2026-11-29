/* ROM 0x007774: two-argument (D0.w, D1.w) octant/angle lookup — make both
 * operands positive while recording their signs in D2 (bit 1 = D0, bit 2 =
 * D1), compare magnitudes, right-shift both by the amount the larger one is
 * short of 16 significant bits, index the byte table at ROM 0x1F972 with the
 * larger value as the row (<<6) and the other as the column, swap when the
 * quadrant is not 0 or 6, and add the +0/-90/-180/+90 fixup word from the
 * quadrant table at 0x77E4. Returns the angle in D0.b (0..0xFF).
 *
 *   007774  movem.l d1-d3/a0,-(SP)
 *   007778  lea.l 0x1F972,A0 ; clr.w D2
 *   007780  tst.w D0 ; bpl ; bset.b #1,D2 ; neg.w D0
 *   00778C  tst.w D1 ; bpl ; bset.b #2,D2 ; neg.w D1
 *   007798  cmp.w D0,D1 ; bgt -> bfffo D1 else bfffo D0 -> D3
 *   0077AA  subi.w #0x1A,D3 ; bpl ; neg.w D3 ; lsr.w D3,D0 ; lsr.w D3,D1
 *   0077B8  tst.w D2 ; beq ; cmpi.w #6,D2 ; beq ; exg D0,D1
 *   0077C8  lsl.w #6,D1 ; adda.w D1,A0 ; move.b (A0,D0.w),D0
 *   0077D0  lea 0x77E4(pc),A0 ; add.w (A0,D2.w),D0 ; andi.w #0xFF,D0
 *   0077DE  movem.l (SP)+,d1-d3/a0 ; rts
 *
 * All registers but D0 are restored; only D0 changes. */
#include "ea_auto.h"

int Ea_007774(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t a0 = r->a[0];
    uint32_t n, sh;
    uint16_t w;

    r->a[7] = sp - 16u;                            /* 0x007774 movem.l d1-d3/a0,-(SP) */
    wr32(m, r->a[7] + 0u, d1);
    wr32(m, r->a[7] + 4u, d2);
    wr32(m, r->a[7] + 8u, d3);
    wr32(m, r->a[7] + 12u, a0);

    a0 = 0x0001F972u;                              /* 0x007778 lea.l 0x1F972,A0 */
    d2 = d2 & 0xFFFF0000u;                         /* 0x00777E clr.w D2 */

    if ((int16_t)(uint16_t)d0 < 0) {               /* 0x007780 tst.w D0 ; bpl 0x778C */
        d2 |= 0x00000002u;                         /* 0x007786 bset.b #1,D2 */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)(0u - (uint16_t)d0);  /* 0x00778A neg.w D0 */
    }

    if ((int16_t)(uint16_t)d1 < 0) {               /* 0x00778C tst.w D1 ; bpl 0x7798 */
        d2 |= 0x00000004u;                         /* 0x007792 bset.b #2,D2 */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)(0u - (uint16_t)d1);  /* 0x007796 neg.w D1 */
    }

    /* 0x007798 cmp.w D0,D1 ; 0x00779A bgt 0x77A6 ; 0x00779E/0x0077A6
     * bfffo {16:16} of the larger magnitude, result = 16 + leading zeros. */
    w = ((int16_t)(uint16_t)d1 > (int16_t)(uint16_t)d0) ? (uint16_t)d1
                                                       : (uint16_t)d0;
    n = 0u;
    while (n < 16u && (w & (0x8000u >> n)) == 0u)
        n++;
    d3 = 16u + n;

    d3 = (uint16_t)(d3 - 0x1Au);                   /* 0x0077AA subi.w #0x1A,D3 */
    if ((int16_t)d3 < 0) {                         /* 0x0077AE bpl 0x77B8 */
        d3 = (uint16_t)(0u - d3);                  /* 0x0077B2 neg.w D3 */
        sh = d3 & 63u;
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint32_t)(uint16_t)d0 >> sh);  /* 0x0077B4 */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint32_t)(uint16_t)d1 >> sh);  /* 0x0077B6 */
    }

    if ((uint16_t)d2 != 0u && (uint16_t)d2 != 6u) { /* 0x0077B8 tst.w ; 0x0077BE cmpi.w #6 */
        uint32_t t = d0;                           /* 0x0077C6 exg.l D1,D0 */
        d0 = d1;
        d1 = t;
    }

    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 << 6);   /* 0x0077C8 lsl.w #6,D1 */
    a0 += (uint32_t)(int32_t)(int16_t)(uint16_t)d1;            /* 0x0077CA adda.w D1,A0 */
    w = rd8(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d0); /* 0x0077CC move.b (A0,D0.w),D0 */
    d0 = (d0 & 0xFFFFFF00u) | (uint32_t)w;

    a0 = 0x000077E4u;                              /* 0x0077D0 lea 0x12(pc),A0 */
    w = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d2);  /* 0x0077D6 add.w (A0,D2.w),D0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + w);
    d0 = (d0 & 0xFFFFFF00u) | (d0 & 0x000000FFu);  /* 0x0077DA andi.w #0xFF,D0 */

    r->d[1] = rd32(m, r->a[7] + 0u);               /* 0x0077DE movem.l (SP)+ */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->d[3] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->d[0] = d0;
    r->a[7] = sp + 4u;                             /* the rts pops the caller's PC */
    return 0;
}
