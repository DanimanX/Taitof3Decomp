/* ROM 0x02E52E: project 3D world coords (D0,D1,D2) via camera matrix with near-Z clip (< 0x400) */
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

int Gl_02E52E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w, d1w, d2w, d3w;
    uint32_t d0, d2, d3, d6, d7;

    d0w = (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 - 0x2968u)); /* 0x02E52E sub.w -$2968(a5), d0 */
    d1w = (uint16_t)((uint16_t)r->d[1] - rd16(m, a5 - 0x2964u)); /* 0x02E532 sub.w -$2964(a5), d1 */
    d2w = (uint16_t)((uint16_t)r->d[2] - rd16(m, a5 - 0x2960u)); /* 0x02E536 sub.w -$2960(a5), d2 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);

    d7 = (uint32_t)((int32_t)(int16_t)d0w * (int32_t)(int16_t)rd16(m, a5 - 0x291Eu)); /* 0x02E53A..0x02E53C */
    d6 = (uint32_t)((int32_t)(int16_t)d1w * (int32_t)(int16_t)rd16(m, a5 - 0x291Cu)); /* 0x02E540..0x02E542 */
    d7 = (d7 - d6) << 1;                                /* 0x02E546..0x02E548 sub.l d6,d7 ; add.l d7,d7 */
    d7 = (d7 >> 16) | (d7 << 16);                       /* 0x02E54A swap d7 */

    d3 = (uint32_t)((int32_t)(int16_t)d2w * (int32_t)(int16_t)rd16(m, a5 - 0x2920u)); /* 0x02E54C..0x02E54E */
    d6 = (uint32_t)((int32_t)(int16_t)(uint16_t)d7 * (int32_t)(int16_t)rd16(m, a5 - 0x2922u)); /* 0x02E552..0x02E554 */
    d3 = (d3 + d6) << 1;                                /* 0x02E558..0x02E55A add.l d6,d3 ; add.l d3,d3 */
    d3 = (d3 >> 16) | (d3 << 16);                       /* 0x02E55C swap d3 */

    d3w = (uint16_t)((uint16_t)d3 + 0x0100u);           /* 0x02E55E addi.w #$100, d3 */
    d3 = set_word(d3, d3w);
    if (d3w == 0u) {                                    /* 0x02E562 (no capture reaches it yet, not counted) */
        r->d[3] = 0xFFFFFFFFu;
        r->d[6] = d6;
        r->d[7] = d7;
        r->a[7] += 4u;
        return 0;
    }
    if (d3w >= 0x0400u) {                               /* 0x02E564..0x02E568 cmpi.w #$400, d3 ; bcc.b $2e598 */
        r->d[3] = 0xFFFFFFFFu;                          /* 0x02E598 moveq #$ff, d3 */
        r->d[6] = d6;
        r->d[7] = d7;
        r->a[7] += 4u;                                  /* 0x02E59A rts */
        return 0;
    }

    d0 = (uint32_t)((int32_t)(int16_t)d0w * (int32_t)(int16_t)rd16(m, a5 - 0x291Cu)); /* 0x02E56A muls.w -$291c(a5), d0 */
    d6 = (uint32_t)((int32_t)(int16_t)d1w * (int32_t)(int16_t)rd16(m, a5 - 0x291Eu)); /* 0x02E56E..0x02E570 */
    d0 = (uint32_t)(-(int32_t)((d0 + d6) << 1));        /* 0x02E574..0x02E578 add.l d6,d0 ; add.l d0,d0 ; neg.l d0 */
    d0 = (d0 >> 16) | (d0 << 16);                       /* 0x02E57A swap d0 */

    d2 = (uint32_t)((int32_t)(int16_t)d2w * (int32_t)(int16_t)rd16(m, a5 - 0x2922u)); /* 0x02E57C muls.w -$2922(a5), d2 */
    d7 = (uint32_t)((int32_t)(int16_t)(uint16_t)d7 * (int32_t)(int16_t)rd16(m, a5 - 0x2920u)); /* 0x02E580 muls.w -$2920(a5), d7 */
    d2 = (d2 - d7) << 1;                                /* 0x02E584..0x02E586 sub.l d7,d2 ; add.l d2,d2 */
    d2 = (d2 >> 16) | (d2 << 16);                       /* 0x02E588 swap d2 */

    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)d0 << 8; /* 0x02E58A..0x02E58C ext.l d0 ; asl.l #8, d0 */
    d0 = divs_w(d0, (int16_t)d3w);                      /* 0x02E58E divs.w d3, d0 */
    d2 = (uint32_t)(int32_t)(int16_t)(uint16_t)d2 << 8; /* 0x02E590..0x02E592 ext.l d2 ; asl.l #8, d2 */
    d2 = divs_w(d2, (int16_t)d3w);                      /* 0x02E594 divs.w d3, d2 */

    r->d[0] = d0;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[6] = d6;
    r->d[7] = d7;
    r->a[7] += 4u;                                      /* 0x02E596 rts */
    return 0;
}
