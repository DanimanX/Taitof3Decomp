/* ROM 0x064D86: scan D5+1 pointers from A0+ for active entries (+0x1D == 0) with +0x0C <= A4+0x4A, tracking minimum vertical distance in D1.w and +0x12 in D0.w. */
#include "pb_auto.h"

int Pb_064D86(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    uint32_t a1 = r->a[1];
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d2w = (uint16_t)r->d[2];
    uint16_t d3w = (uint16_t)r->d[3];
    uint16_t d5w = (uint16_t)r->d[5];
    int16_t ref_y = (int16_t)rd16(m, a4 + 0x4Au);

    d2w = (uint16_t)(d2w + d5w + 1u);               /* 0x064D86..0x064D88 add.w d5, d2 ; addq.w #$1, d2 */
    for (;;) {
        a1 = rd32(m, a0);                           /* 0x064D8A movea.l (a0)+, a1 */
        a0 += 4u;
        if (rd8(m, a1 + 0x1Du) == 0u) {             /* 0x064D8C..0x064D90 tst.b $1d(a1) ; bne.b $64da8 */
            int16_t diff;
            d3w = rd16(m, a1 + 0x0Cu);              /* 0x064D92 move.w $c(a1), d3 */
            d0w = rd16(m, a1 + 0x12u);              /* 0x064D96 move.w $12(a1), d0 */
            diff = (int16_t)((int16_t)d3w - ref_y); /* 0x064D9A sub.w $4a(a4), d3 */
            d3w = (uint16_t)diff;
            if (diff <= 0) {                        /* 0x064D9E bgt.b $64da8 */
                d3w = (uint16_t)(-diff);            /* 0x064DA0 neg.w d3 */
                if ((int16_t)d3w < (int16_t)d1w) {  /* 0x064DA2..0x064DA4 cmp.w d3, d1 ; ble.b $64da8 */
                    d1w = d3w;                      /* 0x064DA6 move.w d3, d1 */
                }
            }
        }
        if (d5w == 0u) {                            /* 0x064DA8 dbra d5, $64d8a */
            d5w = 0xFFFFu;
            break;
        }
        d5w--;
    }

    r->a[0] = a0;
    r->a[1] = a1;
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);
    r->d[5] = set_word(r->d[5], d5w);
    r->a[7] += 4u;                                  /* 0x064DAC rts */
    return 0;
}
