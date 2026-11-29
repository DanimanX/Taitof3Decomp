/* ROM 0x006A1E: write a hex-style digit string BACKWARDS into a caller buffer:
 * for count (arg2 word) iterations it stores, at descending addresses from
 * arg3 + arg2*2, the low nibble of arg1(low 4 bits, ASCII 0-9/A-F) followed by
 * the byte (arg4*2)&0x3E, shifting arg1 right by 4 each time; returns the
 * start pointer (a0 before the loop) in D0.
 *
 *   006A1E  link.w A6,#0 ; movem.l {D1-D3 D7 A0},-(SP)
 *   006A26  D7 = long arg1 (A6+8) ; D1.w = word arg2 (A6+0xC)
 *   006A2E  A0 = long arg3 (A6+0xE) ; D3.w = word arg4 (A6+0x12)
 *   006A36  D3.w = (D3.w*2) & 0x3E
 *   006A3C  A0 += (word)(arg2*2) [adda.w, sign-extended] ; D0 = A0
 *   006A44  D1.w-- ; if (D1.w < 0) done
 *   006A48  loop: D2.w = D7.w & 0xF ; D2.w += (D2.w < 0xA) ? 0x30 : 0x37
 *   006A5E  (--A0) = D2.b ; (--A0) = D3.b ; D7 >>= 4 ; bra 006A44
 *   006A66  movem.l (SP)+,{D1-D3 D7 A0} ; unlk A6 ; rts
 *
 * Every saved register is restored; only D0 and the caller's buffer change. */
#include "ea_auto.h"

int Ea_006A1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];                         /* entry SP: return address */
    uint32_t a6 = r->a[6];
    uint32_t d0, d1, d2, d3, d7, a0;
    uint16_t w;

    /* 0x006A1E link.w A6,#0 */
    r->a[7] = sp - 4u;
    wr32(m, r->a[7], a6);
    a6 = r->a[7];

    /* 0x006A22 movem.l {D1 D2 D3 D7 A0},-(SP)  (predecrement: A0 first) */
    r->a[7] = a6 - 20u;
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->d[2]);
    wr32(m, r->a[7] + 8u, r->d[3]);
    wr32(m, r->a[7] + 12u, r->d[7]);
    wr32(m, r->a[7] + 16u, r->a[0]);

    d7 = rd32(m, a6 + 8u);                         /* 0x006A26 move.l 8(A6),D7 */
    d1 = (r->d[1] & 0xFFFF0000u) | rd16(m, a6 + 0x0Cu);   /* 0x006A2A */
    a0 = rd32(m, a6 + 0x0Eu);                      /* 0x006A2E movea.l 0xE(A6),A0 */
    d3 = (r->d[3] & 0xFFFF0000u) | rd16(m, a6 + 0x12u);   /* 0x006A32 */

    w = (uint16_t)d3;                              /* 0x006A36 add.w D3,D3 */
    w = (uint16_t)(w << 1);
    w = (uint16_t)(w & 0x3Eu);                     /* 0x006A38 andi.w #$3E */
    d3 = (d3 & 0xFFFF0000u) | w;

    d2 = (r->d[2] & 0xFFFF0000u) | (uint16_t)d1;   /* 0x006A3C move.w D1,D2 */
    w = (uint16_t)d2;                              /* 0x006A3E add.w D2,D2 */
    w = (uint16_t)(w << 1);
    d2 = (d2 & 0xFFFF0000u) | w;
    a0 += (uint32_t)(int32_t)(int16_t)w;           /* 0x006A40 adda.w D2,A0 */
    d0 = a0;                                       /* 0x006A42 move.l A0,D0 */

    for (;;) {
        /* 0x006A44 subq.w #1,D1 ; blt.s 006A66 */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 - 1u);
        if ((int16_t)(uint16_t)d1 < 0)
            break;

        w = (uint16_t)((uint16_t)d7 & 0x000Fu);    /* 0x006A48/0x006A4A */
        if ((int16_t)w >= 0x0A)                    /* 0x006A4E cmpi.w #$A,D2 */
            w = (uint16_t)(w + 0x37u);             /* 0x006A5A */
        else
            w = (uint16_t)(w + 0x30u);             /* 0x006A54 */

        a0 -= 1u;                                  /* 0x006A5E move.b D2,-(A0) */
        wr8(m, a0, (uint8_t)w);
        a0 -= 1u;                                  /* 0x006A60 move.b D3,-(A0) */
        wr8(m, a0, (uint8_t)d3);
        d7 >>= 4;                                  /* 0x006A62 lsr.l #4,D7 */
        /* falls through to 0x006A44 */
    }

    /* 0x006A66 movem.l (SP)+,{D1 D2 D3 D7 A0} */
    d1 = rd32(m, r->a[7] + 0u);
    d2 = rd32(m, r->a[7] + 4u);
    d3 = rd32(m, r->a[7] + 8u);
    d7 = rd32(m, r->a[7] + 12u);
    a0 = rd32(m, r->a[7] + 16u);
    r->a[7] = r->a[7] + 20u;

    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[7] = d7;
    r->a[0] = a0;
    r->d[0] = d0;

    /* 0x006A6A unlk A6 ; 0x006A6C rts */
    a6 = rd32(m, r->a[7]);
    r->a[6] = a6;
    r->a[7] = r->a[7] + 4u;
    r->a[7] = r->a[7] + 4u;                        /* the rts pops the caller's PC */
    return 0;
}
