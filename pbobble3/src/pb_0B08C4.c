/* ROM 0x0B08C4: count active slots (bit 7 of +0) in D1.w and non-special slots in D2.w across 16-byte array A4. */
#include "pb_auto.h"

int Pb_0B08C4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[4];                          /* 0x0B08C4 movea.l a4, a2 */
    uint16_t d0w = rd16(m, 0x0041F788u);            /* 0x0B08C6 move.w $41f788.l, d0 */
    uint16_t d1w = 0u;                              /* 0x0B08CC clr.w d1 */
    uint16_t d2w = 0u;                              /* 0x0B08CE clr.w d2 */

    for (;;) {
        if ((rd8(m, a2) & 0x80u) != 0u) {           /* 0x0B08D0..0x0B08D4 btst #$7, (a2) ; beq.b $b08fa */
            uint8_t t = rd8(m, a2 + 2u);
            d1w = (uint16_t)(d1w + 1u);             /* 0x0B08D6 addq.w #$1, d1 */
            if (t != 0x20u && t != 0x23u            /* 0x0B08D8..0x0B08E6 */
                && (t < 0x25u || t >= 0x30u)) {     /* 0x0B08E8..0x0B08F6 */
                d2w = (uint16_t)(d2w + 1u);         /* 0x0B08F8 addq.w #$1, d2 */
            }
        }
        a2 += 0x10u;                                /* 0x0B08FA adda.l #$10, a2 */
        if (d0w == 0u) {                            /* 0x0B0900 dbra d0, $b08d0 */
            d0w = 0xFFFFu;
            break;
        }
        d0w--;
    }

    r->a[2] = a2;
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->a[7] += 4u;                                  /* 0x0B0904 rts */
    return 0;
}
