/* ROM 0x0AE804: pickup type 1 branch of the dispatch at 0x0AE7D8: count the
 * pickup (0x0B05E2) and select the timer array A5+0x252 with a limit of 3. */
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

int Bb_0AE804(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = r->a[5] + 0x6A78u;                      /* 0x0AE804 lea 0x6a78(a5),a0 */
    push_long(m, r, 0x0AE80Eu);                       /* 0x0AE808 jsr 0x0B05E2 */
    count_pickup(m, r);
    r->a[3] = r->a[5] + 0x252u;                       /* 0x0AE80E lea 0x252(a5),a3 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | 3u;           /* 0x0AE812 move.w #$3,d5 */
    r->a[7] += 4u;                                    /* 0x0AE816 rts */
    return 0;
}
