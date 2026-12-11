/* ROM 0x09E9F0: perspective scale calculation: D4.w = 0x100 - (((D0.w + 0x100) << 8) / (D1.w + 0x100)). */
#include "gl_auto.h"

int Gl_09E9F0(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;
    uint16_t d1w;
    int32_t num;
    int16_t den;
    uint32_t d0;

    (void)m;
    r->d[2] = set_word(r->d[2], 0x0100u);           /* 0x09E9F0 move.w #$100,d2 */
    d0w = (uint16_t)((uint16_t)r->d[0] + 0x0100u);  /* 0x09E9F4 add.w d2,d0 */
    d0 = (uint32_t)(int32_t)(int16_t)d0w;           /* 0x09E9F6 ext.l d0 */
    num = (int32_t)d0 << 8;                         /* 0x09E9F8 asl.l #$8,d0 */
    d0 = (uint32_t)num;

    d1w = (uint16_t)((uint16_t)r->d[1] + 0x0100u);  /* 0x09E9FA add.w d2,d1 */
    r->d[1] = set_word(r->d[1], d1w);
    den = (int16_t)d1w;

    if (den != 0) {                                 /* 0x09E9FC divs.w d1,d0 */
        int32_t q = num / den;
        int32_t rem = num % den;
        if (q >= -32768 && q <= 32767) {
            d0 = ((uint32_t)(uint16_t)(int16_t)rem << 16) | (uint16_t)(int16_t)q;
        }
    }

    d0w = (uint16_t)(0u - (uint16_t)d0);            /* 0x09E9FE neg.w d0 */
    d0w = (uint16_t)(d0w + 0x0100u);                /* 0x09EA00 add.w d2,d0 */
    d0 = set_word(d0, d0w);
    r->d[0] = d0;
    r->d[4] = set_word(r->d[4], d0w);               /* 0x09EA02 move.w d0,d4 */
    r->a[7] += 4u;                                  /* 0x09EA04 rts */
    return 0;
}
