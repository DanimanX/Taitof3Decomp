/* ROM 0x06F262: store (D6.w < 4 ? D6.w & 3 : 0) into byte A0+4, clearing D0.b otherwise. */
#include "kk_auto.h"

int Kk_06F262(const f3mem_t *m, f3regs_t *r)
{
    uint8_t d0b = 0u;                                              /* 0x06F262 move.b #$0,d0 */
    int16_t d6w = (int16_t)(r->d[6] & 0xFFFFu);                    /* 0x06F266 cmpi.w #$4,d6 */

    if (d6w < 4) {                                                 /* 0x06F26A bge.b $6f272 */
        uint16_t masked = (uint16_t)(r->d[6] & 0x0003u);           /* 0x06F26C andi.w #$3,d6 */
        r->d[6] = set_word(r->d[6], masked);
        d0b = (uint8_t)masked;                                     /* 0x06F270 move.b d6,d0 */
    }

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint32_t)d0b;
    wr8(m, r->a[0] + 4u, d0b);                                     /* 0x06F272 move.b d0,$4(a0) */
    r->a[7] += 4u;                                                 /* 0x06F276 rts */
    return 0;
}
