/* ROM 0x0C9832: set A5+0x6EAB and A5+0x6EC2 to 1, count active slots at 0x403C48,
 * and if <4 find an eligible state-2 player to spawn via 0x0C98EC.
 * Stack: the entry movem.l d0-d5/a0-a4,-(a7) save is written too. */
#include "bb_auto.h"

int Bb_0C9832(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0 = 0x00403C48u;                 /* 0x0C9842 */
    uint16_t d0, d1 = 0u, d2 = 0u, d3 = 0u;

    push_movem(m, r, 0x1F3Fu);                 /* 0x0C9832 movem.l d0-d5/a0-a4,-(a7) */
    wr8(m, a5 + 0x6EABu, 1u);                  /* 0x0C9836 */
    wr8(m, a5 + 0x6EC2u, 1u);                  /* 0x0C983C */

    for (d0 = 3u; d0 != 0xFFFFu; d0--) {       /* 0x0C984E-0x0C986A */
        if (rd8(m, a0) & 0x80u) {              /* 0x0C9852-0x0C9856 */
            d1 = (d1 & 0xFF00u) | rd8(m, a0 + 0x36u); /* 0x0C9858 */
            d2 = (uint16_t)(d2 + rd16(m, 0x000C98E4u + (uint32_t)((int32_t)(int16_t)d1 * 2))); /* 0x0C985C */
            d3 = (uint16_t)(d3 + 1u);          /* 0x0C9864 */
        }
        a0 += 0x40u;                           /* 0x0C9866 */
    }

    if (d3 != 4u) {                            /* 0x0C986E-0x0C9872 */
        a0 = a5 - 0x3280u;                     /* 0x0C9874 */
        d1 = 0u;                               /* 0x0C9878 */
        for (d0 = 3u; d0 != 0xFFFFu; d0--) {   /* 0x0C987A-0x0C9892 */
            if (rd8(m, a0) == 2u && (d2 & 1u) == 0u) { /* 0x0C987E-0x0C9888 */
                /* 0x0C9898 (no capture reaches it yet, not counted): 0x0C98EC -> 0x0BF870 uses Line-A $A01F */
                return -1;
            }
            d2 >>= 1;                          /* 0x0C988A */
            d1 = (uint16_t)(d1 + 1u);          /* 0x0C988C */
            a0 += 1u;                          /* 0x0C988E */
        }
    }

    r->a[7] = sp + 4u;                         /* 0x0C98DE-0x0C98E2 movem.l (a7)+ ; rts */
    return 0;
}
