/* ROM 0x0AC19E: offset D0/D1 by object A0+0x0C/0x0E coordinates and board horizontal offset. */
#include "pb_auto.h"

int Pb_0AC19E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t d0 = (uint16_t)(r->d[0] + rd16(m, a0 + 0x0Cu)); /* 0x0AC19E add.w $c(a0),d0 */
    uint16_t d1 = (uint16_t)(r->d[1] + rd16(m, a0 + 0x0Eu)); /* 0x0AC1A2 add.w $e(a0),d1 */

    if ((rd8(m, 0x0041F838u) & 0x01u) == 0u) {          /* 0x0AC1A6..0x0AC1AE btst #0,$41f838 ; bne $ac1c8 */
        if ((rd8(m, 0x0041F838u) & 0x04u) != 0u) {      /* 0x0AC1B0..0x0AC1B8 btst #2,$41f838 ; beq $ac1c2 */
            d0 = (uint16_t)(d0 - rd16(m, 0x0041F7B4u)); /* 0x0AC1BA sub.w $41f7b4,d0 */
        } else {
            d0 = (uint16_t)(d0 + rd16(m, 0x0041F7B4u)); /* 0x0AC1C2 add.w $41f7b4,d0 */
        }
    }

    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);
    r->a[7] += 4u;                                      /* 0x0AC1C8 rts */
    return 0;
}
