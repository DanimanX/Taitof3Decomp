/* ROM 0x0AE818: pickup type 2 branch of the dispatch at 0x0AE7D8: count the
 * pickup (0x0B05E2) and select the timer array A5+0x24A with a limit of 1. */
#include "bb_auto.h"

/* ROM 0x0B05E2: count this pickup in play, saturating at 255. */
static void count_pickup(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, r->a[5] - 0x326Bu) == 2u) {            /* 0x0B05E2–0x0B05E8 */
        uint8_t count = (uint8_t)(rd8(m, r->a[0]) + 1u);
        wr8(m, r->a[0], count);                       /* 0x0B05EA */
        if (count == 0u)                              /* 0x0B05EC */
            wr8(m, r->a[0], 0xFFu);                   /* 0x0B05EE */
    }
    r->a[7] += 4u;                                    /* 0x0B05F0 */
}

int Bb_0AE818(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = r->a[5] + 0x6A79u;                      /* 0x0AE818 lea 0x6a79(a5),a0 */
    push_long(m, r, 0x0AE822u);                       /* 0x0AE81C jsr 0x0B05E2 */
    count_pickup(m, r);
    r->a[3] = r->a[5] + 0x24Au;                       /* 0x0AE822 lea 0x24a(a5),a3 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | 1u;           /* 0x0AE826 move.w #$1,d5 */
    r->a[7] += 4u;                                    /* 0x0AE82A rts */
    return 0;
}
