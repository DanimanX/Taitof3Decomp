/* ROM 0x0B6034: clear the current letter byte A5+0x6DCC+slot for active
 * name-entry player D7 (when A5+0x6DC8+D7 != 0). */
#include "bb_auto.h"

int Bb_0B6034(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int32_t d7 = (int16_t)r->d[7];
    uint16_t d5 = rd8(m, a5 + 0x6DC8u + (uint32_t)d7); /* 0x0B6034-0x0B6036 */

    if (d5 != 0u) {                            /* 0x0B603C beq.b 0x0B604E */
        uint8_t low;

        d5 = (uint16_t)((d5 - 1u) << 3);       /* 0x0B603E-0x0B6040 */
        low = (uint8_t)((uint8_t)d5 + rd8(m, a5 + 0x6DCAu + (uint32_t)d7)); /* 0x0B6042 add.b */
        d5 = (d5 & 0xFF00u) | low;
        wr8(m, a5 + 0x6DCCu + (uint32_t)(int16_t)d5, 0u); /* 0x0B6048 clr.b */
    }
    r->d[5] = set_word(r->d[5], d5);
    r->a[7] += 4u;                             /* 0x0B604E rts */
    return 0;
}
