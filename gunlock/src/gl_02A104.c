/* ROM 0x02A104: perspective-divide (D0, D1 - A5[-0x4500]) by A5[-0x44FC] and look up byte table at 0x02EE74 */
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

int Gl_02A104(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d2w = rd16(m, a5 - 0x44FCu);              /* 0x02A104 move.w -$44fc(a5), d2 */
    uint8_t b;

    r->d[2] = set_word(r->d[2], d2w);
    r->d[0] = divs_w(r->d[0], (int16_t)d2w);            /* 0x02A108 divs.w d2, d0 */
    r->d[1] -= rd32(m, a5 - 0x4500u);                   /* 0x02A10A sub.l -$4500(a5), d1 */
    r->d[1] = divs_w(r->d[1], (int16_t)d2w);            /* 0x02A10E divs.w d2, d1 */

    /* 0x02A110 move.b ($4d62,pc,d2.w), d4 (base = 0x02A112 + 0x4D62 = 0x02EE74) */
    b = rd8(m, 0x0002EE74u + (uint32_t)(int32_t)(int16_t)d2w);
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | b;

    r->a[7] += 4u;                                      /* 0x02A116 rts */
    return 0;
}
