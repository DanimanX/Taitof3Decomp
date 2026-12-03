/* ROM 0x0D133C: select the animation update from the state at A0+0x6C. */
#include "bb_auto.h"

int Bb_0D133C(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd8(m, r->a[0] + 0x6Cu);         /* 0x0D133C-0x0D133E */
    uint32_t target = rd32(m, 0x0D134Cu + r->d[0] * 4u);

    push_long(m, r, 0x0D1348u);                /* 0x0D1342 */
    switch (target) {
    case 0x0D13B4u:                            /* ROM 0x0D13B4: clear bit 2 of (A6). */
        wr8(m, r->a[6], rd8(m, r->a[6]) & ~0x04u); /* 0x0D13B4 */
        r->a[7] += 4u;                         /* 0x0D13B8 rts */
        break;
    case 0x0D13BAu:
        if (Bb_0D13BA(m, r) < 0)
            return -1;
        break;
    case 0x0D13D8u:                            /* ROM 0x0D13D8: clear bit 2 of (A6). */
        wr8(m, r->a[6], rd8(m, r->a[6]) & ~0x04u); /* 0x0D13D8 */
        r->a[7] += 4u;                         /* 0x0D13DC rts */
        break;
    default:
        return -1;
    }
    r->a[7] += 4u;                             /* 0x0D1348 nop / 0x0D134A rts */
    return 0;
}
