/* ROM 0x0AF212: apply all three timed pickup effects to the selected player and release the item. */
#include "bb_auto.h"

int Bb_0AF212(const f3mem_t *m, f3regs_t *r)
{
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 2u;   /* 0x0AF212 */
    uint16_t effect;
    do {
        push_long(m, r, 0x000AF21Au);         /* 0x0AF216 */
        if (Bb_0AE7D8(m, r) < 0)
            return -1;
        effect = (uint16_t)(r->d[3] - 1u);    /* 0x0AF21A dbra */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | effect;
    } while (effect != 0xFFFFu);

    wr32(m, r->a[4], 0u);                     /* 0x0AF21E */
    r->a[7] += 4u;                             /* 0x0AF220 rts */
    return 0;
}
