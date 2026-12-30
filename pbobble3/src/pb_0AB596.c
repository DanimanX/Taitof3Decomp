/* ROM 0x0AB596: Draw trailing '0' digit sprite for score display and advance X by 8. */
#include "pb_auto.h"

/* ROM 0x0A9326: Map ASCII character D0.b and font bank D1.b to glyph sprite pointer A1. */
static int pb_0A9326(const f3mem_t *m, f3regs_t *r)
{
    uint8_t d0b = (uint8_t)(r->d[0] & 0xFFu);
    uint8_t d1b = (uint8_t)(r->d[1] & 0xFFu);

    if (d1b >= 5u) {                                /* 0x0A9326..0x0A932A */
        r->a[1] = 0x00017E24u;                      /* 0x0A940C (no capture reaches it yet, not counted) */
        r->a[7] += 4u;                              /* 0x0A9412 rts */
        return 0;
    }

    int16_t d1w = (int16_t)(int8_t)d1b;             /* 0x0A932E ext.w d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)d1w);
    uint32_t a1 = rd32(m, 0x000A9414u + (uint32_t)((int32_t)d1w * 4)); /* 0x0A9330 */

    if (d1b == 3u) {                                /* 0x0A9338 (no capture reaches it yet, not counted) */
        if ((uint8_t)(d0b - 0x30u) >= 10u) {        /* 0x0A933E..0x0A934A (no capture reaches it yet, not counted) */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(d0b - 0x30u);
            r->a[1] = 0x00017E24u;
            r->a[7] += 4u;
            return 0;
        }
        d0b -= 0x30u;
    } else if (d0b >= 0x30u && d0b < 0x3Au) {       /* 0x0A9352..0x0A935C */
        d0b -= 0x30u;                               /* 0x0A935E */
    } else if (d0b >= 0x41u && d0b < 0x5Bu) {       /* 0x0A9366..0x0A9370 (no capture reaches it yet, not counted) */
        d0b = (uint8_t)(d0b - 0x41u + 0x0Au);       /* 0x0A9372..0x0A9376 */
    } else if (d0b == 0x2Eu) {                      /* 0x0A937E (no capture reaches it yet, not counted) */
        d0b = 0x25u;
    } else if (d0b == 0x2Cu) {                      /* 0x0A938A (no capture reaches it yet, not counted) */
        d0b = 0x24u;
    } else if (d0b == 0x26u) {                      /* 0x0A9396 (no capture reaches it yet, not counted) */
        d0b = 0x26u;
    } else if (d0b == 0x3Cu && d1b == 0u) {         /* 0x0A93A8..0x0A93B0 (no capture reaches it yet, not counted) */
        /* d0b stays 0x3C */
    } else if (d0b == 0x27u && d1b == 0u) {         /* 0x0A93B4..0x0A93BC (no capture reaches it yet, not counted) */
        d0b = 0x27u;
    } else if (d0b == 0x22u) {                      /* 0x0A93C4 (no capture reaches it yet, not counted) */
        d0b = 0x27u;
    } else if (d0b == 0x2Du) {                      /* 0x0A93D0 (no capture reaches it yet, not counted) */
        d0b = 0x2Au;
    } else if (d0b == 0x28u) {                      /* 0x0A93DC (no capture reaches it yet, not counted) */
        d0b = 0x28u;
    } else if (d0b == 0x29u) {                      /* 0x0A93E8 (no capture reaches it yet, not counted) */
        d0b = 0x29u;
    } else if (d0b == 0x3Cu && d1b == 2u) {         /* 0x0A93F4..0x0A93FE (no capture reaches it yet, not counted) */
        d0b = 0x27u;
    } else {
        if (d0b == 0x3Cu && d1b != 0u) {            /* 0x0A93AE */
            d0b = 0x27u;                            /* 0x0A93A2 */
        } else {
            r->a[1] = 0x00017E24u;                  /* 0x0A940C */
            r->a[7] += 4u;
            return 0;
        }
    }

    int16_t d0w = (int16_t)(int8_t)d0b;             /* 0x0A9404 ext.w d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)d0w);
    r->a[1] = rd32(m, a1 + (uint32_t)((int32_t)d0w * 4)); /* 0x0A9406 */
    r->a[7] += 4u;                                  /* 0x0A9412 rts */
    return 0;
}

int Pb_0AB596(const f3mem_t *m, f3regs_t *r)
{
    r->d[3] &= 0xFFFF0000u;                         /* 0x0AB596 clr.w d3 */
    r->a[7] -= 8u;                                  /* 0x0AB598 movem.l d0-d1, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);

    int16_t d3w = (int16_t)(int8_t)(r->d[3] & 0xFFu); /* 0x0AB59C ext.w d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)d3w);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, 0x000AA634u + (uint32_t)(int32_t)d3w); /* 0x0AB59E */
    r->d[1] &= 0xFFFFFF00u;                         /* 0x0AB5A4 move.b #$0, d1 */
    push_long(m, r, 0x000AB5ACu);                   /* 0x0AB5A8 bsr.w $a9326 */
    if (pb_0A9326(m, r) < 0) return -1;

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0AB5AC movem.l (a7)+, d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    r->a[7] -= 16u;                                 /* 0x0AB5B0 movem.l d0-d2/a0, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);

    push_word(m, r, 0u);                            /* 0x0AB5B4 */
    push_word(m, r, 0x0126u);                       /* 0x0AB5B8 */
    push_word(m, r, (uint16_t)(r->d[1] & 0xFFFFu)); /* 0x0AB5BC */
    push_word(m, r, (uint16_t)(r->d[0] & 0xFFFFu)); /* 0x0AB5BE */
    push_word(m, r, 0u);                            /* 0x0AB5C0 */
    push_long(m, r, r->a[1]);                       /* 0x0AB5C4 */
    push_long(m, r, 0x000AB5CCu);                   /* 0x0AB5C6 jsr $2a70.l */
    if (Pb_002A70(m, r) < 0) return -1;
    r->a[7] += 14u;                                 /* 0x0AB5CC lea.l $e(a7), a7 */

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0AB5D0 movem.l (a7)+, d0-d2/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;

    r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFFFu) + 8u)); /* 0x0AB5D4 addi.w #$8, d0 */
    r->a[7] += 4u;                                  /* 0x0AB5D8 rts */
    return 0;
}
