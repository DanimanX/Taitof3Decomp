/* ROM 0x029B76: perspective-divide (D0,D1) by D2, lookup scale byte in 0x02EE74, queue 0x3247C entry */
#include "gl_auto.h"

static uint32_t divs_w(uint32_t dividend, int16_t divisor)
{
    int32_t num = (int32_t)dividend;
    int32_t q, rem;

    if (divisor == 0 || (num == (-0x7FFFFFFF - 1) && divisor == -1)) {
        return dividend;
    }
    q = num / (int32_t)divisor;
    if (q < -32768 || q > 32767) {
        return dividend;
    }
    rem = num % (int32_t)divisor;
    return ((uint32_t)(uint16_t)(int16_t)rem << 16) | (uint16_t)(int16_t)q;
}

int Gl_029B76(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d6w = rd16(m, a5 - 0x291Au);              /* 0x029B76 move.w -$291a(a5), d6 */
    uint16_t d2w;
    uint32_t a1;
    uint8_t d4b;

    r->d[6] = set_word(r->d[6], d6w);
    /* 0x029B7A cmpi.w #$7f, d6 ; bge.w $29bca */
    if ((int16_t)d6w >= 0x7F) {
        goto fail;
    }

    r->d[2] = (uint32_t)((int32_t)r->d[2] >> 8);        /* 0x029B82 asr.l #$8, d2 */
    d2w = (uint16_t)((uint16_t)r->d[2] + 0x0100u);      /* 0x029B84 addi.w #$100, d2 */
    r->d[2] = set_word(r->d[2], d2w);
    /* 0x029B88 bmi.b $29bca ; 0x029B8A beq.b $29bca */
    if ((int16_t)d2w <= 0) {
        goto fail;
    }

    r->d[0] -= rd32(m, a5 - 0x2968u);                   /* 0x029B8C sub.l -$2968(a5), d0 */
    r->d[0] = divs_w(r->d[0], (int16_t)d2w);            /* 0x029B90 divs.w d2, d0 */
    r->d[1] = divs_w(r->d[1], (int16_t)d2w);            /* 0x029B92 divs.w d2, d1 */

    d6w = (uint16_t)(d6w + 1u);                         /* 0x029B94 addq.w #$1, d6 */
    r->d[6] = set_word(r->d[6], d6w);
    wr16(m, a5 - 0x291Au, d6w);                         /* 0x029B96 move.w d6, -$291a(a5) */

    a1 = rd32(m, a5 - 0x2918u);                         /* 0x029B9A movea.l -$2918(a5), a1 */
    wr16(m, a1, d6w);                                   /* 0x029B9E move.w d6, (a1)+ */
    a1 += 2u;
    wr16(m, a1, d2w);                                   /* 0x029BA0 move.w d2, (a1)+ */
    a1 += 2u;
    wr32(m, a5 - 0x2918u, a1);                          /* 0x029BA2 move.l a1, -$2918(a5) */

    a1 = rd32(m, a5 - 0x2914u);                         /* 0x029BA6 movea.l -$2914(a5), a1 */
    wr16(m, a1, 0u);                                    /* 0x029BAA clr.w (a1)+ */
    a1 += 2u;
    /* 0x029BAC move.b $52c6(pc, d2.w), d4 (base 0x02EE74) */
    d4b = rd8(m, 0x02EE74u + (uint32_t)(int32_t)(int16_t)d2w);
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4b;
    wr16(m, a1, (uint16_t)r->d[4]);                     /* 0x029BB2 move.w d4, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[3]);                     /* 0x029BB4 move.w d3, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]);                     /* 0x029BB6 move.w d0, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[1]);                     /* 0x029BB8 move.w d1, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);                     /* 0x029BBA move.w d5, (a1)+ */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                               /* 0x029BBC move.l a0, (a1)+ */
    a1 += 4u;
    wr32(m, a1, 0x0003247Cu);                           /* 0x029BBE move.l #$3247c, (a1)+ */
    a1 += 4u;
    r->a[1] = a1;
    wr32(m, a5 - 0x2914u, a1);                          /* 0x029BC4 move.l a1, -$2914(a5) */
    r->a[7] += 4u;                                      /* 0x029BC8 rts */
    return 0;

fail:
    r->d[0] = set_word(r->d[0], 0x07FFu);               /* 0x029BCA move.w #$7ff, d0 */
    r->d[1] = set_word(r->d[1], 0x07FFu);               /* 0x029BCE move.w #$7ff, d1 */
    r->d[2] = set_word(r->d[2], 0xFFFFu);               /* 0x029BD2 move.w #$ffff, d2 */
    r->a[7] += 4u;                                      /* 0x029BD6 rts */
    return 0;
}
