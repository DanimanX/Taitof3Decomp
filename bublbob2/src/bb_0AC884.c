/* ROM 0x0AC884: select the item counter at A5+0x6A84. */
#include "bb_auto.h"

/* ROM 0x0B05E2: increment the counter in gameplay, saturating at 255. */
static void increment_item_counter(const f3mem_t *m, f3regs_t *r)
{
    uint32_t counter = r->a[0];

    if (rd8(m, r->a[5] - 0x326Bu) == 2u) {       /* 0x0B05E2-0x0B05E8 */
        uint8_t count = (uint8_t)(rd8(m, counter) + 1u);

        wr8(m, counter, count);                    /* 0x0B05EA */
        if (count == 0u)                           /* 0x0B05EC */
            wr8(m, counter, 0xFFu);                /* 0x0B05EE */
    }
    r->a[7] += 4u;                                /* 0x0B05F0 */
}

int Bb_0AC884(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = r->a[5] + 0x6A84u;                /* 0x0AC884 */
    push_long(m, r, 0x0AC88Eu);                   /* 0x0AC888 */
    increment_item_counter(m, r);
    r->a[7] += 4u;                                /* 0x0AC88E */
    return 0;
}
