/* ROM 0x029E20: compute scaled screen-space scroll/offset deltas (D0, D1) and half-zoom bias (D3), flipping when A5-0x7EFA is set. */
#include "kk_auto.h"

int Kk_029E20(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t flip = rd8(m, a5 - 0x7EFAu);                  /* 0x029E20 tst.b -$7efa(a5) */
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];
    uint32_t d2 = r->d[2];
    uint16_t d2_hi, d2_lo, d3w, tbl_val;
    int32_t d0l, d1l;

    if (flip != 0u) {                                     /* 0x029E24 beq.b $29e32 */
        d0w = (uint16_t)(0x0140u - d0w);                  /* 0x029E26..0x029E28 neg.w d0 ; addi.w #$140,d0 */
        d1w = (uint16_t)(0x00E0u - d1w);                  /* 0x029E2C..0x029E2E neg.w d1 ; addi.w #$e0,d1 */
    }

    d2_hi = (uint16_t)((d2 >> 16) & 0x0003u);             /* 0x029E32..0x029E34 swap d2 ; andi.w #$3,d2 */
    d2_lo = (uint16_t)d2;                                 /* 0x029E40 swap d2 */
    r->d[2] = ((uint32_t)d2_hi << 16) | d2_lo;

    tbl_val = rd16(m, 0x00029E66u + (uint32_t)d2_hi * 2u);/* 0x029E38 add.w $29e66(pc,d2.w*2),d0 ; 0x029E3C nop ; 0x029E3E nop */
    d0w = (uint16_t)(d0w + tbl_val);
    d1w = (uint16_t)(d1w + 1u);                           /* 0x029E42 addq.w #1,d1 */

    d0l = (int32_t)(int16_t)d2_lo * (int32_t)(int16_t)d0w;/* 0x029E44 muls.w d2,d0 */
    d0l = (int32_t)((uint32_t)d0l << 8);                  /* 0x029E46 asl.l #8,d0 */

    d3w = (uint16_t)(d2_lo & 0x00FEu);                    /* 0x029E48..0x029E4A move.w d2,d3 ; andi.w #$fe,d3 */
    d1l = (int32_t)(int16_t)d3w * (int32_t)(int16_t)d1w;  /* 0x029E4E muls.w d3,d1 */
    d1l = (int32_t)((uint32_t)d1l << 8);                  /* 0x029E50 asl.l #8,d1 */

    if (rd8(m, a5 - 0x7EFAu) != 0u) {                     /* 0x029E52..0x029E56 tst.b -$7efa(a5) ; beq.b $29e5c */
        d0l = -d0l;                                       /* 0x029E58 neg.l d0 */
        d1l = -d1l;                                       /* 0x029E5A neg.l d1 */
    }

    d3w = (uint16_t)(0x0080u - (uint16_t)(d3w >> 1));     /* 0x029E5C..0x029E60 lsr.w #1,d3 ; neg.w d3 ; addi.w #$80,d3 */

    r->d[0] = (uint32_t)d0l;
    r->d[1] = (uint32_t)d1l;
    r->d[3] = set_word(r->d[3], d3w);
    r->a[7] += 4u;                                        /* 0x029E64 rts */
    return 0;
}
