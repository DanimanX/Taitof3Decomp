/* ROM 0x0ACB5A: update a falling item, switching state at floor contact or
 * processing a pickup when the collection flag is set. */
#include "bb_auto.h"

/* ROM 0x0B05E2: increment the selected item counter in gameplay, up to 255. */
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

/* 0x0AC830: process the pickup and dispatch its category counter. */
static int collect_item(const f3mem_t *m, f3regs_t *r)
{
    uint32_t target, offset;

    push_long(m, r, 0x0AC834u);                    /* 0x0AC830 */
    if (Bb_0AE492(m, r) < 0)
        return -1;
    target = rd32(m, 0x0AC892u + (int32_t)(int16_t)r->d[3] * 4); /* 0x0AC834 */
    push_long(m, r, 0x0AC83Au);
    switch (target) {
    case 0x0AC83Cu: offset = 0x6A88u; break;        /* 0x0AC83C */
    case 0x0AC848u: offset = 0x6A8Bu; break;        /* 0x0AC848 (no capture reaches it yet, not counted) */
    case 0x0AC854u: offset = 0x6A87u; break;        /* 0x0AC854 (no capture reaches it yet, not counted) */
    case 0x0AC860u: offset = 0x6A86u; break;        /* 0x0AC860 (no capture reaches it yet, not counted) */
    case 0x0AC86Cu: offset = 0x6A85u; break;        /* 0x0AC86C */
    case 0x0AC878u: offset = 0x6A89u; break;        /* 0x0AC878 (no capture reaches it yet, not counted) */
    case 0x0AC884u: offset = 0x6A84u; break;        /* 0x0AC884 (no capture reaches it yet, not counted) */
    case 0x0AC876u:                               /* 0x0AC876 (no capture reaches it yet, not counted) */
    case 0x0AC890u:                               /* 0x0AC890 (no capture reaches it yet, not counted) */
        r->a[7] += 8u;                            /* target RTS and 0x0AC83A */
        return 0;
    default:
        return -1;
    }
    r->a[0] = r->a[5] + offset;
    push_long(m, r, target + 10u);                 /* JSR at target + 4 */
    increment_item_counter(m, r);
    r->a[7] += 8u;                                /* target RTS and 0x0AC83A */
    return 0;
}

int Bb_0ACB5A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t item = r->a[4];
    uint8_t flags;

    if ((int16_t)rd16(m, item + 0x0Au) > 0x20) {   /* 0x0ACB5A-0x0ACB60 */
        flags = (uint8_t)(rd8(m, item + 2u) & ~0x40u);
        wr8(m, item + 2u, flags);                  /* 0x0ACB62 */
        wr8(m, item + 2u, flags & ~2u);            /* 0x0ACB68 */
        if (flags & 2u) {                          /* 0x0ACB6E */
            wr8(m, item + 2u, (flags & ~2u) | 0x40u); /* 0x0ACB70 */
            wr8(m, item + 0x24u, 5u);              /* 0x0ACB76 */
            r->a[7] += 4u;                        /* 0x0ACB7C */
            return 0;
        }
    }

    flags = rd8(m, item + 0x25u);
    wr8(m, item + 0x25u, flags & ~1u);             /* 0x0ACB86 */
    if (flags & 1u)                               /* 0x0ACB8C */
        return collect_item(m, r);

    wr32(m, item + 0x0Au, rd32(m, item + 0x0Au) + 0x20000u); /* 0x0ACB90 */
    r->a[7] += 4u;                                /* 0x0ACB98 */
    return 0;
}
