/* ROM 0x00E86C: continue countdown start: a player not in the game (state
 * byte A5-0x3280+p == 0) while credits are shown (A5-0x7DDE) gets the timer
 * A5+0x184+2p = 0x200 if it is not already running. */
#include "bb_auto.h"

int Bb_00E86C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t p;

    r->a[0] = a5 - 0x791Cu;                    /* 0x00E870 */
    for (p = 0; p < 2u; p++) {                 /* 0x00E86C moveq #0,d0 ; moveq #1,d1 ... dbra */
        if (rd8(m, a5 - 0x3280u + p) == 0u && rd16(m, a5 - 0x7DDEu) != 0u && rd8(m, a5 + 0x184u + p * 2u) == 0u) /* 0x00E874-0x00E882 */
            wr16(m, a5 + 0x184u + p * 2u, 0x0200u); /* 0x00E88A */
        r->a[0] += 0x14u;                      /* 0x00E894 */
    }
    r->d[0] = 2u;
    r->d[1] = 0x0000FFFFu;
    r->a[7] += 4u;                             /* 0x00E89C rts */
    return 0;
}
