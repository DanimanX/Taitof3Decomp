/* ROM 0x09B722: compute perspective fade/scale factor in D4 from signed fixed-point depth D0. */
#include "gl_auto.h"

int Gl_09B722(const f3mem_t *m, f3regs_t *r)
{
    int32_t num = 0x00018000;
    uint32_t d4 = 0x00018000u;                                          /* 0x09B722 move.l #$18000, d4 */
    uint32_t d0 = (uint32_t)((int32_t)r->d[0] >> 8);                    /* 0x09B728 asr.l #$8, d0 */
    int16_t div = (int16_t)((uint16_t)d0 + 0x0100u);                    /* 0x09B72A addi.w #$100, d0 */
    uint16_t w;

    (void)m;
    r->d[0] = set_word(d0, (uint16_t)div);
    if (div != 0) {                                                     /* 0x09B72E divs.w d0, d4 */
        int32_t q = num / (int32_t)div;
        if (q >= -32768 && q <= 32767) {
            int32_t rem = num % (int32_t)div;
            d4 = ((uint32_t)(uint16_t)(int16_t)rem << 16) | (uint16_t)(int16_t)q;
        }
    }
    w = (uint16_t)(0u - (uint16_t)d4);                                  /* 0x09B730 neg.w d4 */
    w = (uint16_t)(w + 0x0100u);                                        /* 0x09B732 addi.w #$100, d4 */
    d4 = set_word(d4, w);
    if ((int16_t)w < 0) {                                               /* 0x09B736 bpl.b $9b73a */
        d4 = 0u;                                                        /* 0x09B738 moveq #$0, d4 */
    }
    r->d[4] = d4;
    r->a[7] += 4u;                                                      /* 0x09B73A rts */
    return 0;
}
