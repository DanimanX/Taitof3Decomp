/* ROM 0x0ECBE4: sum the sixteen configuration words, including the checksum. */
#include "bb_auto.h"

int Bb_0ECBE4(const f3mem_t *m, f3regs_t *r)
{
    uint16_t sum = 0u;                               /* 0x0ECBE4 moveq #0,d6 */
    uint16_t previous, word;
    uint32_t result;
    uint32_t address = r->a[5] - 0x7E60u;            /* 0x0ECBE8 lea */

    for (int remaining = 15; remaining >= 0; --remaining) { /* 0x0ECBE6, 0x0ECBEE */
        previous = sum;
        word = rd16(m, address);                     /* 0x0ECBEC add.w (a0)+,d6 */
        result = (uint32_t)previous + word;
        sum = (uint16_t)result;
        address += 2u;
    }
    r->d[6] = sum;
    r->d[7] = 0xFFFFu;
    r->a[0] = address;
    r->sr = (uint16_t)((r->sr & ~0x1Fu) |
                      (result > 0xFFFFu ? 0x11u : 0u) |
                      (sum & 0x8000u ? 0x08u : 0u) |
                      (sum == 0u ? 0x04u : 0u) |
                      ((~(previous ^ word) & (previous ^ sum) & 0x8000u) ? 0x02u : 0u));
    r->a[7] += 4u;                                  /* 0x0ECBF2 rts */
    return 0;
}
