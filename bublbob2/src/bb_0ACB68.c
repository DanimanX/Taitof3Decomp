/* ROM 0x0ACB68: settle the item on contact, otherwise fall or process a pickup. */
#include "bb_auto.h"

/* ROM 0x0B05E2: increment the pickup count during play, saturating at 255. */
static void count_pickup(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, r->a[5] - 0x326Bu) == 2u) {    /* 0x0B05E2-0x0B05E8 */
        uint8_t count = (uint8_t)(rd8(m, r->a[0]) + 1u); /* 0x0B05EA */
        wr8(m, r->a[0], count);
        if (count == 0u)                       /* 0x0B05EC */
            wr8(m, r->a[0], 0xFFu);            /* 0x0B05EE */
    }
    r->a[7] += 4u;                             /* 0x0B05F0 rts */
}

int Bb_0ACB68(const f3mem_t *m, f3regs_t *r)
{
    uint32_t item = r->a[4];
    uint8_t contact = rd8(m, item + 2u);
    wr8(m, item + 2u, contact & 0xFDu);       /* 0x0ACB68 */

    if (contact & 2u) {                       /* 0x0ACB6E */
        wr8(m, item + 2u, (contact & 0xFDu) | 0x40u); /* 0x0ACB70 */
        wr8(m, item + 0x24u, 5u);             /* 0x0ACB76 */
        r->a[7] += 4u;                        /* 0x0ACB7C rts */
        return 0;
    }

    uint8_t pickup = rd8(m, item + 0x25u);
    wr8(m, item + 0x25u, pickup & 0xFEu);     /* 0x0ACB86 */
    if ((pickup & 1u) == 0u) {                /* 0x0ACB8C */
        wr32(m, item + 0x0Au, rd32(m, item + 0x0Au) + 0x20000u); /* 0x0ACB90 */
        r->a[7] += 4u;                        /* 0x0ACB98 rts */
        return 0;
    }

    push_long(m, r, 0x000AC834u);             /* 0x0AC830 */
    if (Bb_0AE492(m, r) < 0)
        return -1;

    uint32_t index = (uint32_t)(int32_t)(int16_t)r->d[3] * 4u;
    uint32_t handler = rd32(m, 0x000AC892u + index); /* 0x0AC834 */
    uint32_t count_offset;
    switch (handler) {
    case 0x0AC83Cu:                            /* ROM 0x0AC83C: count category at A5+0x6A88. */
        count_offset = 0x6A88u;
        break;
    case 0x0AC860u:                            /* ROM 0x0AC860: count category at A5+0x6A86. */
        count_offset = 0x6A86u;
        break;
    case 0x0AC848u: count_offset = 0x6A8Bu; break; /* 0x0AC848 (no capture reaches it yet, not counted) */
    case 0x0AC854u: count_offset = 0x6A87u; break; /* 0x0AC854 (no capture reaches it yet, not counted) */
    case 0x0AC86Cu: count_offset = 0x6A85u; break; /* 0x0AC86C (no capture reaches it yet, not counted) */
    case 0x0AC878u: count_offset = 0x6A89u; break; /* 0x0AC878 (no capture reaches it yet, not counted) */
    case 0x0AC884u: count_offset = 0x6A84u; break; /* 0x0AC884 (no capture reaches it yet, not counted) */
    case 0x0AC876u:                            /* 0x0AC876 (no capture reaches it yet, not counted) */
    case 0x0AC890u:                            /* 0x0AC890 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;                         /* 0x0AC83A rts */
        return 0;
    default:
        return -1;
    }

    push_long(m, r, 0x000AC83Au);             /* 0x0AC834 jsr */
    r->a[0] = r->a[5] + count_offset;         /* Each handler starts with lea. */
    push_long(m, r, handler + 10u);           /* Each lea is followed by jsr 0x0B05E2. */
    count_pickup(m, r);
    r->a[7] += 4u;                             /* Handler rts at handler + 10. */
    r->a[7] += 4u;                             /* 0x0AC83A rts */
    return 0;
}
