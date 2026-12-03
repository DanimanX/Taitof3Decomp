/* ROM 0x0AE7D8: record a pickup of the selected type and extend its timer. */
#include "bb_auto.h"

/* ROM 0x0B05E2: increment the pickup count during play, saturating at 255. */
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

int Bb_0AE7D8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t handler = rd32(m, 0x0AE82Cu + (int32_t)(int16_t)r->d[3] * 4);
    uint32_t count, timer, ret;
    uint16_t limit;
    switch (handler) {
    case 0x0AE7F0u:                                   /* ROM 0x0AE7F0: type 0 or 3 */
        count = a5 + 0x6A7Au;                         /* 0x0AE7F0 */
        timer = a5 + 0x25Au;                          /* 0x0AE7FA */
        ret = 0x0AE7FAu;                              /* 0x0AE7F4 */
        limit = 3u;                                   /* 0x0AE7FE */
        break;
    case 0x0AE804u:                                   /* ROM 0x0AE804: type 1 */
        count = a5 + 0x6A78u;                         /* 0x0AE804 */
        timer = a5 + 0x252u;                          /* 0x0AE80E */
        ret = 0x0AE80Eu;                              /* 0x0AE808 */
        limit = 3u;                                   /* 0x0AE812 */
        break;
    case 0x0AE818u:                                   /* ROM 0x0AE818: type 2 */
        count = a5 + 0x6A79u;                         /* 0x0AE818 */
        timer = a5 + 0x24Au;                          /* 0x0AE822 */
        ret = 0x0AE822u;                              /* 0x0AE81C */
        limit = 1u;                                   /* 0x0AE826 */
        break;
    default:
        return -1;
    }

    push_long(m, r, 0x0AE7DEu);                        /* 0x0AE7D8 */
    r->a[0] = count;
    push_long(m, r, ret);
    count_pickup(m, r);
    r->a[3] = timer;
    r->d[5] = (r->d[5] & 0xFFFF0000u) | limit;
    r->a[7] += 4u;                                    /* 0x0AE802 / 0x0AE816 / 0x0AE82A */
    uint32_t dest = timer + (int32_t)(int16_t)r->d[1];
    uint8_t duration = (uint8_t)(rd8(m, dest) + 7u);   /* 0x0AE7DE–0x0AE7E2 */
    if ((int8_t)limit < (int8_t)duration)               /* 0x0AE7E4–0x0AE7E6 */
        duration = (uint8_t)limit;                    /* 0x0AE7E8 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | duration;
    wr8(m, dest, duration);                           /* 0x0AE7EA */
    r->a[7] += 4u;                                    /* 0x0AE7EE */
    return 0;
}
