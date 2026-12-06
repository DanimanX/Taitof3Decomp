/* ROM 0x0ED81E: count down the 8 timed callback slots at A5-0x795C (active
 * byte, countdown word +2); a slot whose countdown goes negative is freed
 * (see 0x0ED7EA for the slots that fire). */
/* Fixed: moveq #7,d7 sets all 32 bits; dbra leaves D7 = 0x0000FFFF (whole long). */
#include "bb_auto.h"

int Bb_0ED81E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[5] - 0x795Cu;
    int i;

    for (i = 0; i < 8; i++) {                  /* 0x0ED822 moveq #7,d7 ... dbra */
        if (rd8(m, a0) != 0u) {                /* 0x0ED824 */
            uint16_t t = (uint16_t)(rd16(m, a0 + 2u) - 1u);

            wr16(m, a0 + 2u, t);               /* 0x0ED828 subq.w #1 ; bpl */
            if (t & 0x8000u)
                wr8(m, a0, 0u);                /* 0x0ED82E */
        }
        a0 += 8u;                              /* 0x0ED830 */
    }
    r->d[7] = 0xFFFFu;                         /* 0x0ED822 moveq #7 extended; dbra -> 0xFFFF */
    r->a[0] = a0;
    r->a[7] += 4u;                             /* 0x0ED836 rts */
    return 0;
}
