/* ROM 0x002CAE: increment a 16-bit counter at A5-0x16C, clamp to 1 if it wraps to zero,
 * and store the result to (A0+4). */
#include "kk_auto.h"

int Kk_002CAE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a5 = r->a[5];
    uint32_t d1;

    /* 0x002CAE  addq.l #$4, a0 */
    a0 += 4;

    /* 0x002CB0  move.w -$16c(a5), d1 */
    d1 = set_word(r->d[1], rd16(m, a5 + (int16_t)0xFE94));

    /* 0x002CB4  addq.w #$1, d1 */
    d1 = set_word(d1, (uint16_t)(d1 + 1u));

    /* 0x002CB6  bne.b $2CBA */
    if ((uint16_t)d1 != 0) {
        /* 0x002CBA  move.w d1, -$16c(a5) */
        wr16(m, a5 + (int16_t)0xFE94, (uint16_t)d1);
    } else {
        /* 0x002CB8  moveq #$1, d1 */
        d1 = 1;
        /* 0x002CBA  move.w d1, -$16c(a5) */
        wr16(m, a5 + (int16_t)0xFE94, 1);
    }

    /* 0x002CBE  move.w d1, (a0) */
    wr16(m, a0, (uint16_t)d1);

    /* 0x002CC0  rts */
    r->a[0] = a0;
    r->d[1] = d1;
    r->a[7] += 4;
    return 0;
}
