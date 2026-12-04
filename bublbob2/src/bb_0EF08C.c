/* ROM 0x0EF08C: clear the object arrays whose enable bit (0-3, high to low) is
 * set in the byte at A6+0x0D: for D0 = 3..0 test bit D0 and, when set, zero
 * (count*stride)/4 longs from 0x0EF0D0[D0] with the size factors in 0x0EF0C0 /
 * 0x0EF0C8. D0 ends as 0xFFFF and D1 is restored. */
#include "bb_auto.h"

int Bb_0EF08C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a6 = r->a[6], d0, d1;
    uint16_t idx;
    uint8_t flags;

    r->a[7] -= 4u;                                     /* 0x0EF08C move.l d1,-(a7) */
    wr32(m, r->a[7], r->d[1]);

    d0 = 3u;                                           /* 0x0EF08E moveq #3,d0 */
    flags = rd8(m, a6 + 0x0Du);
    for (;;) {
        uint8_t bit = (uint8_t)((flags >> ((uint16_t)d0 & 7u)) & 1u);

        if (bit != 0u) {                               /* 0x0EF090 btst.l / 0x0EF094 beq */
            idx = (uint16_t)d0;
            a0 = rd32(m, 0x000EF0D0u + (uint32_t)idx * 4u);   /* 0x0EF096 */
            d1 = (r->d[1] & 0xFFFF0000u) |
                 rd16(m, 0x000EF0C8u + (uint32_t)idx * 2u);   /* 0x0EF09E */
            d1 = (uint16_t)d1 * (uint32_t)rd16(m, 0x000EF0C0u + (uint32_t)idx * 2u); /* 0x0EF0A6 mulu.w */
            d1 = (d1 & 0xFFFF0000u) | (((uint16_t)d1) >> 2); /* 0x0EF0AE lsr.w #2 */
            d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 1u)); /* 0x0EF0B0 subq.w #1 */
            for (;;) {
                wr32(m, a0, 0u);                       /* 0x0EF0B2 clr.l (a0)+ */
                a0 += 4u;
                d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 1u));
                if ((uint16_t)d1 == 0xFFFFu)           /* 0x0EF0B4 dbra d1 */
                    break;
            }
        }
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 1u)); /* 0x0EF0B8 dbra d0 */
        if ((uint16_t)d0 == 0xFFFFu)
            break;
    }

    r->d[0] = d0;
    r->d[1] = rd32(m, r->a[7]);                        /* 0x0EF0BC move.l (a7)+,d1 */
    r->a[0] = a0;
    r->a[7] += 8u;                                     /* 0x0EF0BE rts */
    return 0;
}
