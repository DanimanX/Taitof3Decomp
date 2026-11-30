/* ROM 0x0ED7EA: timed callbacks: each of the 8 slots at A5-0x795C (8 bytes:
 * active byte, countdown word +2, routine long +4) whose countdown reached 0
 * is freed and its routine called (d7/a0 saved around the call). */
#include "bb_auto.h"

int Bb_0ED7EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[5] - 0x795Cu;
    int i;

    for (i = 7; i >= 0; i--) {                 /* 0x0ED7EE moveq #7,d7 ... dbra */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)i;
        if (rd8(m, a0) != 0u && rd16(m, a0 + 2u) == 0u) { /* 0x0ED7F0-0x0ED7F4 */
            uint32_t d0 = rd32(m, a0 + 4u);

            wr8(m, a0, 0u);                    /* 0x0ED7FA */
            r->d[0] = d0;                      /* 0x0ED7FC */
            if (d0 != 0u) {
                return -1;                     /* 0x0ED802-0x0ED812 call: callback routines not translated yet */
            }
        }
        a0 += 8u;                              /* 0x0ED816 */
    }
    r->d[7] = (r->d[7] & 0xFFFF0000u) | 0xFFFFu;
    r->a[0] = a0;
    r->a[7] += 4u;                             /* 0x0ED81C rts */
    return 0;
}
