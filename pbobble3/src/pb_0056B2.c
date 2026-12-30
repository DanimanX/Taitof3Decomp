/* ROM 0x0056B2: format 32-bit value arg1 as arg2 uppercase hex digits with attribute arg4 at dst arg3, returning end ptr in D0. */
#include "pb_auto.h"

int Pb_0056B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;                    /* 0x0056B2 link.w a6,#$0 */
    uint32_t d7, a0;
    uint16_t d1_w, d2_w, d3_w;

    wr32(m, a6_frame, r->a[6]);

    r->a[7] = a6_frame - 20u;                       /* 0x0056B6 movem.l d1-d3/d7/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->d[2]);
    wr32(m, r->a[7] + 8u, r->d[3]);
    wr32(m, r->a[7] + 12u, r->d[7]);
    wr32(m, r->a[7] + 16u, r->a[0]);

    d7 = rd32(m, a6_frame + 8u);                    /* 0x0056BA move.l $8(a6),d7 */
    d1_w = rd16(m, a6_frame + 12u);                 /* 0x0056BE move.w $c(a6),d1 */
    a0 = rd32(m, a6_frame + 14u);                   /* 0x0056C2 movea.l $e(a6),a0 */
    d3_w = rd16(m, a6_frame + 18u);                 /* 0x0056C6 move.w $12(a6),d3 */

    d3_w = (uint16_t)((d3_w + d3_w) & 0x003Eu);     /* 0x0056CA..0x0056CC add.w d3,d3 ; andi.w #$3e,d3 */
    d2_w = (uint16_t)(d1_w + d1_w);                 /* 0x0056D0..0x0056D2 move.w d1,d2 ; add.w d2,d2 */
    a0 += (uint32_t)(int32_t)(int16_t)d2_w;         /* 0x0056D4 adda.w d2,a0 */
    r->d[0] = a0;                                   /* 0x0056D6 move.l a0,d0 */

    while ((int16_t)d1_w > 0) {                     /* 0x0056D8..0x0056DA subq.w #$1,d1 ; blt.b $56fa */
        d1_w = (uint16_t)(d1_w - 1u);
        d2_w = (uint16_t)(d7 & 0x000Fu);            /* 0x0056DC..0x0056DE move.w d7,d2 ; andi.w #$f,d2 */
        if ((int16_t)d2_w < 0x0A) {                 /* 0x0056E2..0x0056E6 cmpi.w #$a,d2 ; bge.b $56ee */
            d2_w = (uint16_t)(d2_w + 0x30u);        /* 0x0056E8 addi.w #$30,d2 */
        } else {
            d2_w = (uint16_t)(d2_w + 0x37u);        /* 0x0056EE addi.w #$37,d2 */
        }
        a0 -= 1u;                                   /* 0x0056F2 move.b d2,-(a0) */
        wr8(m, a0, (uint8_t)d2_w);
        a0 -= 1u;                                   /* 0x0056F4 move.b d3,-(a0) */
        wr8(m, a0, (uint8_t)d3_w);
        d7 >>= 4;                                   /* 0x0056F6 lsr.l #$4,d7 */
    }

    r->d[1] = rd32(m, r->a[7] + 0u);                /* 0x0056FA movem.l (a7)+,d1-d3/d7/a0 */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->d[3] = rd32(m, r->a[7] + 8u);
    r->d[7] = rd32(m, r->a[7] + 12u);
    r->a[0] = rd32(m, r->a[7] + 16u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x0056FE unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x005700 rts */
    return 0;
}
