/* ROM 0x0AB108: if A0 is above the limit at $6204(A5)+$20, push a 4-word record
 * (flags word from $15(A4), masked D0, masked D2, zero, table word) on the A0
 * stack and leave A0 pointing at it; otherwise just rts. */
#include "gl_auto.h"

int Gl_0AB108(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t a2 = r->a[2];
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0];
    uint32_t d2 = r->d[2];
    uint32_t d3 = r->d[3];
    uint32_t d1, idx;

    d1 = rd32(m, a5 + 0x6204u);                 /* 0x0AB108 move.l $6204(a5),d1 */
    d1 += 0x20u;                                /* 0x0AB10C addi.l #$20,d1 */

    if (a0 > d1) {                              /* 0x0AB112 cmpa.l d1,a0 */
        a0 -= 8u;                               /* 0x0AB116 subq.l #$8,a0 */

        d1 = rd8(m, a4 + 0x0015u);              /* 0x0AB118 move.b $15(a4),d1 */
        d1 = (d1 & 0x0006u) + 0x0098u;          /* 0x0AB11C andi.w #$6,d1 ; 0x0AB120 addi.w #$98,d1 */
        wr16(m, a0, d1);                        /* 0x0AB124 move.w d1,(a0) */

        d0 = (d0 & 0xFFFF0000u) | ((uint16_t)(d0 - 8u) & 0x0FFFu); /* 0x0AB126 subq.w #$8,d0 ; 0x0AB128 andi.w #$fff,d0 */
        wr16(m, a0 - 2u, d0);                   /* 0x0AB12C move.w d0,-(a0) */

        d2 = (d2 & 0xFFFF0000u) | ((uint16_t)(d2 - 8u) & 0x0FFFu); /* 0x0AB12E subq.w #$8,d2 ; 0x0AB130 andi.w #$fff,d2 */
        wr16(m, a0 - 4u, d2);                   /* 0x0AB134 move.w d2,-(a0) */

        wr16(m, a0 - 6u, 0u);                   /* 0x0AB136 clr.w -(a0) */

        d1 = rd8(m, a2 + (uint32_t)(int16_t)d3);            /* 0x0AB13A move.b (a2,d3.w),d1 */
        idx = (d1 & 0xFFu) >> 4;                            /* 0x0AB13E lsr.b #$4,d1 */
        d1 = rd16(m, 0x000AB150u + 2u * idx);               /* 0x0AB140 move.w $ab150(pc,d1.w),d1 */
        d1 = (uint16_t)(d1 + rd16(m, 0x000CA5E4u));         /* 0x0AB146 add.w $ca5e4.l,d1 */
        wr16(m, a0 - 8u, d1);                   /* 0x0AB14C move.w d1,-(a0) */
        a0 -= 8u;
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    r->a[7] = r->a[7] + 4u;                     /* 0x0AB14E rts */
    return 0;
}
