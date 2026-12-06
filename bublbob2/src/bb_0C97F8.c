/* ROM 0x0C97F8: when A5+0x6EC1 != 0, test slot 0 at A5-0x43B8 (missing A0 advance in ROM loop of $0003.w+1); set A5+0x6EC0 if none active.
 * Stack: the entry movem.l d0-d3/a0-a1,-(a7) save is written too. */
#include "bb_auto.h"

int Bb_0C97F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];

    push_movem(m, r, 0x030Fu);                 /* 0x0C97F8 movem.l d0-d3/a0-a1,-(a7) */
    if (rd8(m, a5 + 0x6EC1u) != 0u) {          /* 0x0C97FC-0x0C9800 */
        uint8_t d0 = 0u;                       /* 0x0C9802 */
        uint32_t a0 = a5 - 0x43B8u;            /* 0x0C9804 */
        uint16_t d1 = rd16(m, 3u);             /* 0x0C9808 move.w $3.w, d1 */

        do {
            if (rd8(m, a0) & 0x80u) {          /* 0x0C980C-0x0C9810 */
                d0 = (uint8_t)(d0 + 1u);       /* 0x0C9812 */
                wr8(m, a0 + 0x31u, 1u);        /* 0x0C9814 */
                wr8(m, a0 + 0x36u, 0u);        /* 0x0C981A */
            }
            d1 = (uint16_t)(d1 - 1u);          /* 0x0C981E dbra */
        } while (d1 != 0xFFFFu);
        if (d0 == 0u) {                        /* 0x0C9822-0x0C9824 */
            wr8(m, a5 + 0x6EC0u, 1u);          /* 0x0C9826 */
        }
    }

    r->a[7] = sp + 4u;                         /* 0x0C982C-0x0C9830 movem.l (a7)+ ; rts */
    return 0;
}
