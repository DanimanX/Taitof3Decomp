/* ROM 0x03D114: case 0 of 0x03D080's jump table; emit one sprite entry at A0
 * using table offset 0x02(A6,D3.b<<6), advance the slot coordinates at A4,
 * and continue the 0x03D0A0 loop before popping A6 and returning. */
#include "gl_auto.h"

static uint32_t divs_w(uint32_t dividend, uint16_t divisor)
{
    int32_t num = (int32_t)dividend;
    int32_t den = (int32_t)(int16_t)divisor;
    int32_t q, rem;

    if (den == 0)
        return dividend;
    q = num / den;
    rem = num % den;
    if (q < -32768 || q > 32767)
        return dividend;
    return ((uint32_t)(uint16_t)rem << 16) | (uint16_t)q;
}

int Gl_03D114(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    uint32_t a6 = r->a[6];
    uint32_t d0 = r->d[0], d1, d2 = r->d[2];
    uint32_t d3 = r->d[3], d4 = r->d[4], d5 = r->d[5];
    uint32_t d6 = r->d[6], d7 = r->d[7];

    a0 -= 8u;                                          /* 0x03D114 subq.l #8, a0 */
    wr16(m, a0, (uint16_t)d5);                         /* 0x03D116 move.w d5, (a0) */

    d1 = (uint32_t)(d3 & 0xFFu) << 6;                  /* 0x03D118..0x03D11C */
    d1 = rd16(m, a6 + 2u + (uint32_t)(int32_t)(int16_t)d1); /* 0x03D11E move.w $2(a6,d1.w), d1 */

    d0 = rd32(m, a4);                                  /* 0x03D122 move.l (a4)+, d0 */
    a4 += 4u;
    d0 += rd32(m, a4);                                 /* 0x03D124 add.l (a4), d0 */
    wr32(m, a4, d0);                                   /* 0x03D126 move.l d0, (a4)+ */
    a4 += 4u;
    d0 -= d6;                                          /* 0x03D128 sub.l d6, d0 */
    d0 = divs_w(d0, (uint16_t)d2);                     /* 0x03D12A divs.w d2, d0 */
    d0 = set_word(d0, (uint16_t)d0 - (uint16_t)d1);    /* 0x03D12C sub.w d1, d0 */
    d0 = set_word(d0, (uint16_t)d0 & 0x0FFFu);         /* 0x03D12E andi.w #$fff, d0 */
    a0 -= 2u;                                          /* 0x03D132 move.w d0, -(a0) */
    wr16(m, a0, (uint16_t)d0);

    d0 = rd32(m, a4);                                  /* 0x03D134 move.l (a4)+, d0 */
    a4 += 4u;
    d0 += rd32(m, a4);                                 /* 0x03D136 add.l (a4), d0 */
    wr32(m, a4, d0);                                   /* 0x03D138 move.l d0, (a4)+ */
    a4 += 4u;
    d0 = divs_w(d0, (uint16_t)d2);                     /* 0x03D13A divs.w d2, d0 */
    d0 = set_word(d0, (uint16_t)d0 - (uint16_t)d1);    /* 0x03D13C sub.w d1, d0 */
    d0 = set_word(d0, (uint16_t)d0 & 0x0FFFu);         /* 0x03D13E andi.w #$fff, d0 */
    a0 -= 2u;                                          /* 0x03D142 move.w d0, -(a0) */
    wr16(m, a0, (uint16_t)d0);

    d0 = (d0 & 0xFFFFFF00u) | (d3 & 0xFFu);            /* 0x03D144 move.b d3, d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 << 8));  /* 0x03D146 lsl.w #8, d0 */
    d0 = (d0 & 0xFFFFFF00u) | (d3 & 0xFFu);            /* 0x03D148 move.b d3, d0 */
    a0 -= 2u;                                          /* 0x03D14A move.w d0, -(a0) */
    wr16(m, a0, (uint16_t)d0);
    a0 -= 2u;                                          /* 0x03D14C move.w d4, -(a0) */
    wr16(m, a0, (uint16_t)d4);

    /* 0x03D14E dbra d7, $3d0a0 */
    for (;;) {
        d7 = set_word(d7, (uint16_t)d7 - 1u);
        if ((uint16_t)d7 == 0xFFFFu)
            break;
        if (rd32(m, a4) != 0u) {                       /* 0x03D0A0 tst.l (a4) ; bne */
            /* 0x03D0B0 (no capture reaches a second active slot yet, not counted) */
            r->a[0] = a0; r->a[4] = a4;
            r->d[0] = d0; r->d[1] = d1; r->d[7] = d7;
            return -1;
        }
        a4 += 0x20u;                                   /* 0x03D0A4 lea.l $20(a4), a4 */
    }

    r->a[0] = a0;
    r->a[4] = a4;
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[7] = d7;
    r->a[6] = rd32(m, r->a[7]);                        /* 0x03D152 / 0x03D0AC movea.l (a7)+, a6 */
    r->a[7] += 8u;                                     /* +4 for A6 pop, +4 for rts */
    return 0;
}
