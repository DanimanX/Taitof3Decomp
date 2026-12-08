/* ROM 0x02DD84: append one 20-byte entry to the A5+0x982 ring buffer (d0/d1 scaled
 * down by 16, d3, d5, a0 and a magic tag), or clamp d0/d1/d2 to the "full" values
 * when the buffer pointer has reached 0x408E88. */
#include "gl_auto.h"

int Gl_02DD84(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a1 = r->a[1];
    int32_t  d0 = (int32_t)r->d[0];
    int32_t  d1 = (int32_t)r->d[1];

    /* 0x02DD84  movea.l $982(a5),a1 */
    a1 = rd32(m, a5 + 0x0982u);
    r->a[1] = a1;

    /* 0x02DD88  cmpa.l #$408e88,a1 ; 0x02DD8E bcc.b $2ddb6 (unsigned >=) */
    if (a1 >= 0x00408E88u) {
        /* 0x02DDB6  move.w #$7ff,d0 ; move.w #$7ff,d1 ; move.w #$ffff,d2 */
        r->d[0] = 0x000007FFu;
        r->d[1] = 0x000007FFu;
        r->d[2] = 0x0000FFFFu;
        r->a[7] = sp + 4u;                          /* 0x02DDC2 rts */
        return 0;
    }

    /* 0x02DD90  addq.w #1,$986(a5) */
    wr16(m, a5 + 0x0986u, (uint16_t)(rd16(m, a5 + 0x0986u) + 1u));

    /* 0x02DD94  sub.l -$2968(a5),d0 */
    d0 = d0 - (int32_t)rd32(m, a5 - 0x2968u);
    /* 0x02DD98  asr.l #8,d0 */
    d0 >>= 8;
    /* 0x02DD9A  asr.l #8,d1 */
    d1 >>= 8;

    /* 0x02DD9C  clr.w (a1)+ */
    wr16(m, a1 + 0u, 0u);
    /* 0x02DD9E  clr.w (a1)+ */
    wr16(m, a1 + 2u, 0u);
    /* 0x02DDA0  move.w d3,(a1)+ */
    wr16(m, a1 + 4u, (uint16_t)r->d[3]);
    /* 0x02DDA2  move.w d0,(a1)+ */
    wr16(m, a1 + 6u, (uint16_t)d0);
    /* 0x02DDA4  move.w d1,(a1)+ */
    wr16(m, a1 + 8u, (uint16_t)d1);
    /* 0x02DDA6  move.w d5,(a1)+ */
    wr16(m, a1 + 10u, (uint16_t)r->d[5]);
    /* 0x02DDA8  move.l a0,(a1)+ */
    wr32(m, a1 + 12u, r->a[0]);
    /* 0x02DAAA  move.l #$32446,(a1)+ */
    wr32(m, a1 + 16u, 0x00032446u);

    /* 0x02DDB0  move.l a1,$982(a5) */
    wr32(m, a5 + 0x0982u, a1 + 20u);

    r->a[1] = a1 + 20u;
    r->d[0] = (uint32_t)d0;
    r->d[1] = (uint32_t)d1;
    r->a[7] = sp + 4u;                              /* 0x02DDB4 rts */
    return 0;
}
