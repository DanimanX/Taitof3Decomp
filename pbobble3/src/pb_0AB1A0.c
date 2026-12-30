/* ROM 0x0AB1A0: Draw "ROUND" label and current round number (or " ALL" when maxed). */
#include "pb_auto.h"

/* ROM 0x0A9326: Map ASCII character D0.b and font bank D1.b to glyph sprite pointer A1. */
static int pb_0A9326(const f3mem_t *m, f3regs_t *r)
{
    uint8_t d0b = (uint8_t)(r->d[0] & 0xFFu);
    uint8_t d1b = (uint8_t)(r->d[1] & 0xFFu);

    if (d1b >= 5u) {                                /* 0x0A9326..0x0A932A (no capture reaches it yet, not counted) */
        r->a[1] = 0x00017E24u;
        r->a[7] += 4u;
        return 0;
    }

    int16_t d1w = (int16_t)(int8_t)d1b;             /* 0x0A932E ext.w d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)d1w);
    uint32_t a1 = rd32(m, 0x000A9414u + (uint32_t)((int32_t)d1w * 4)); /* 0x0A9330 */

    if (d1b == 3u) {                                /* 0x0A9338 (no capture reaches it yet, not counted) */
        if ((uint8_t)(d0b - 0x30u) >= 10u) {
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(d0b - 0x30u);
            r->a[1] = 0x00017E24u;
            r->a[7] += 4u;
            return 0;
        }
        d0b -= 0x30u;
    } else if (d0b >= 0x30u && d0b < 0x3Au) {       /* 0x0A9352..0x0A935C */
        d0b -= 0x30u;                               /* 0x0A935E */
    } else if (d0b >= 0x41u && d0b < 0x5Bu) {       /* 0x0A9366..0x0A9370 */
        d0b = (uint8_t)(d0b - 0x41u + 0x0Au);       /* 0x0A9372..0x0A9376 */
    } else {                                        /* 0x0A937E..0x0A940C (no capture reaches it yet, not counted) */
        r->a[1] = 0x00017E24u;
        r->a[7] += 4u;
        return 0;
    }

    int16_t d0w = (int16_t)(int8_t)d0b;             /* 0x0A9404 ext.w d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)d0w);
    r->a[1] = rd32(m, a1 + (uint32_t)((int32_t)d0w * 4)); /* 0x0A9406 */
    r->a[7] += 4u;                                  /* 0x0A9412 rts */
    return 0;
}

/* ROM 0x0A9BF8: Draw null-terminated string at A1 starting at (D1.w, D2.w) with prio 0x126. */
static int pb_0A9BF8(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] &= 0xFFFF0000u;                         /* 0x0A9BF8 clr.w d0 */
    for (;;) {
        push_long(m, r, r->a[1]);                   /* 0x0A9BFA movem.l a1, -(a7) */
        r->a[7] -= 12u;                             /* 0x0A9BFE movem.l d0-d2, -(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);
        wr32(m, r->a[7] + 8u, r->d[2]);

        uint8_t ch = rd8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu)); /* 0x0A9C02 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | ch;
        if (ch == 0u) {                             /* 0x0A9C06 beq.b $a9c5e */
            r->d[0] = rd32(m, r->a[7] + 0u);        /* 0x0A9C5E movem.l (a7)+, d0-d2 */
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;
            r->a[1] = rd32(m, r->a[7]);             /* 0x0A9C62 movem.l (a7)+, a1 */
            r->a[7] += 4u;
            r->a[7] += 4u;                          /* 0x0A9C66 rts */
            return 0;
        }
        if (ch == 0x20u) {                          /* 0x0A9C08 */
            r->d[0] = rd32(m, r->a[7] + 0u);        /* 0x0A9C0E movem.l (a7)+, d0-d2 */
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;
        } else {
            r->d[1] &= 0xFFFFFF00u;                 /* 0x0A9C14 move.b #$0, d1 */
            push_long(m, r, r->d[0]);               /* 0x0A9C18 movem.l d0, -(a7) */
            push_long(m, r, 0x000A9C20u);           /* 0x0A9C1C bsr.w $a9326 */
            if (pb_0A9326(m, r) < 0) return -1;
            r->d[0] = rd32(m, r->a[7]);             /* 0x0A9C20 movem.l (a7)+, d0 */
            r->a[7] += 4u;
            r->d[3] = (r->d[3] & 0xFFFFFF00u) | (r->d[0] & 0xFFu); /* 0x0A9C24 move.b d0, d3 */

            r->d[0] = rd32(m, r->a[7] + 0u);        /* 0x0A9C26 movem.l (a7)+, d0-d2 */
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;

            if ((r->d[3] & 0xFFu) == 0x29u) {       /* 0x0A9C2A (no capture reaches it yet, not counted) */
                r->d[1] = set_word(r->d[1], (uint16_t)((r->d[1] & 0xFFFFu) - 4u));
            }
            push_word(m, r, 0u);                    /* 0x0A9C34 */
            push_word(m, r, 0x0126u);               /* 0x0A9C38 */
            push_word(m, r, (uint16_t)(r->d[2] & 0xFFFFu)); /* 0x0A9C3C */
            push_word(m, r, (uint16_t)(r->d[1] & 0xFFFFu)); /* 0x0A9C3E */
            push_word(m, r, 0u);                    /* 0x0A9C40 */
            push_long(m, r, r->a[1]);               /* 0x0A9C44 */
            push_long(m, r, 0x000A9C4Cu);           /* 0x0A9C46 jsr $2a70.l */
            if (Pb_002A70(m, r) < 0) return -1;
            r->a[7] += 14u;                         /* 0x0A9C4C lea.l $e(a7), a7 */
        }
        r->d[1] = set_word(r->d[1], (uint16_t)((r->d[1] & 0xFFFFu) + 8u)); /* 0x0A9C50 */
        r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFFFu) + 1u)); /* 0x0A9C54 */
        r->a[1] = rd32(m, r->a[7]);                 /* 0x0A9C58 movem.l (a7)+, a1 */
        r->a[7] += 4u;
    }
}

static int pb_0A9C68(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0A9C68 (no capture reaches it yet, not counted) */
    r->d[0] &= 0xFFFF0000u;
    for (;;) {
        push_long(m, r, r->a[1]);
        r->a[7] -= 12u;
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);
        wr32(m, r->a[7] + 8u, r->d[2]);

        uint8_t ch = rd8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu));
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | ch;
        if (ch == 0u) {
            r->d[0] = rd32(m, r->a[7] + 0u);
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;
            r->a[1] = rd32(m, r->a[7]);
            r->a[7] += 4u;
            r->a[7] += 4u;
            return 0;
        }
        if (ch == 0x20u) {
            r->d[0] = rd32(m, r->a[7] + 0u);
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;
        } else {
            r->d[1] &= 0xFFFFFF00u;
            push_long(m, r, r->d[0]);
            push_long(m, r, 0x000A9C90u);
            if (pb_0A9326(m, r) < 0) return -1;
            r->d[0] = rd32(m, r->a[7]);
            r->a[7] += 4u;
            r->d[3] = (r->d[3] & 0xFFFFFF00u) | (r->d[0] & 0xFFu);

            r->d[0] = rd32(m, r->a[7] + 0u);
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;

            if ((r->d[3] & 0xFFu) == 0x29u) {
                r->d[1] = set_word(r->d[1], (uint16_t)((r->d[1] & 0xFFFFu) - 4u));
            }
            push_word(m, r, 0u);
            push_word(m, r, 0x0127u);
            push_word(m, r, (uint16_t)(r->d[2] & 0xFFFFu));
            push_word(m, r, (uint16_t)(r->d[1] & 0xFFFFu));
            push_word(m, r, 0u);
            push_long(m, r, r->a[1]);
            push_long(m, r, 0x000A9CBCu);
            if (Pb_002A70(m, r) < 0) return -1;
            r->a[7] += 14u;
        }
        r->d[1] = set_word(r->d[1], (uint16_t)((r->d[1] & 0xFFFFu) + 8u));
        r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFFFu) + 1u));
        r->a[1] = rd32(m, r->a[7]);
        r->a[7] += 4u;
    }
}

static int draw_digit_0AB5DA(const f3mem_t *m, f3regs_t *r, uint32_t ret1, uint32_t ret2)
{
    r->a[7] -= 12u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);

    int16_t d3w = (int16_t)(r->d[3] & 0xFFFFu);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, 0x000AA634u + (uint32_t)(int32_t)d3w);
    r->d[1] &= 0xFFFFFF00u;
    push_long(m, r, ret1);
    if (pb_0A9326(m, r) < 0) return -1;

    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;

    push_word(m, r, 0u);
    push_word(m, r, 0x0126u);
    push_word(m, r, (uint16_t)(r->d[2] & 0xFFFFu));
    push_word(m, r, (uint16_t)(r->d[1] & 0xFFFFu));
    push_word(m, r, 0u);
    push_long(m, r, r->a[1]);
    push_long(m, r, ret2);
    if (Pb_002A70(m, r) < 0) return -1;
    r->a[7] += 14u;
    return 0;
}

/* ROM 0x0AB5DA: Draw 3-digit decimal number D0.w at (D1.w, D2.w). */
static int pb_0AB5DA(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, 0x0041F7CAu, 0u);                        /* 0x0AB5DA clr.b $41f7ca.l */
    uint16_t d0 = (uint16_t)(r->d[0] & 0xFFFFu);
    if (d0 >= 0x03E7u) {                            /* 0x0AB5E0..0x0AB5E4 (no capture reaches it yet, not counted) */
        r->a[1] = 0x000AB5F2u;
        push_long(m, r, 0x000AB5F0u);
        if (pb_0A9C68(m, r) < 0) return -1;
        r->a[7] += 4u;
        return 0;
    }

    uint16_t d3 = 0u;
    while (d0 >= 100u) {
        d0 -= 100u;
        d3++;
        wr8(m, 0x0041F7CAu, 1u);
    }
    r->d[0] = set_word(r->d[0], d0);
    r->d[3] = set_word(r->d[3], d3);
    if (d3 != 0u || rd8(m, 0x0041F7CAu) != 0u) {
        if (draw_digit_0AB5DA(m, r, 0x000AB634u, 0x000AB650u) < 0) return -1;
    }
    r->d[1] = set_word(r->d[1], (uint16_t)((r->d[1] & 0xFFFFu) + 8u));

    d3 = 0u;
    while (d0 >= 10u) {
        d0 -= 10u;
        d3++;
        wr8(m, 0x0041F7CAu, 1u);
    }
    r->d[0] = set_word(r->d[0], d0);
    r->d[3] = set_word(r->d[3], d3);
    if (d3 != 0u || rd8(m, 0x0041F7CAu) != 0u) {
        if (draw_digit_0AB5DA(m, r, 0x000AB694u, 0x000AB6B0u) < 0) return -1;
    }
    r->d[1] = set_word(r->d[1], (uint16_t)((r->d[1] & 0xFFFFu) + 8u));

    r->d[3] = set_word(r->d[3], d0);
    if (draw_digit_0AB5DA(m, r, 0x000AB6CAu, 0x000AB6E6u) < 0) return -1;

    r->a[7] += 4u;
    return 0;
}

int Pb_0AB1A0(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = set_word(r->d[1], 0x0080u);           /* 0x0AB1A0 move.w #$80, d1 */
    r->d[2] = set_word(r->d[2], 0x0000u);           /* 0x0AB1A4 move.w #$0, d2 */
    r->a[1] = 0x000AB1FAu;                          /* 0x0AB1A8 lea.l $ab1fa.l, a1 ("ROUND") */
    push_long(m, r, 0x000AB1B2u);                   /* 0x0AB1AE bsr.w $a9bf8 */
    if (pb_0A9BF8(m, r) < 0) return -1;

    r->d[1] = set_word(r->d[1], 0x00A8u);           /* 0x0AB1B2 move.w #$a8, d1 */
    r->d[2] = set_word(r->d[2], 0x0000u);           /* 0x0AB1B6 move.w #$0, d2 */
    uint16_t d0 = (uint16_t)(rd16(m, 0x0041F776u) + 1u); /* 0x0AB1BA..0x0AB1C0 */
    r->d[0] = set_word(r->d[0], d0);

    uint16_t mode = rd16(m, 0x0041F76Cu);
    int show_all = 0;
    if (mode == 1u) {                               /* 0x0AB1C4..0x0AB1CC */
        if (d0 >= 0x1Fu) show_all = 1;              /* 0x0AB1DA..0x0AB1DE */
    } else if (mode == 3u) {                        /* 0x0AB1CE..0x0AB1D6 */
        if (d0 >= 0x0Bu) show_all = 1;              /* 0x0AB1E2..0x0AB1E6 */
    }

    if (show_all) {
        r->a[1] = 0x000AB200u;                      /* 0x0AB1EE lea.l $ab200.l, a1 (" ALL") */
        push_long(m, r, 0x000AB1F8u);               /* 0x0AB1F4 bsr.w $a9bf8 */
        if (pb_0A9BF8(m, r) < 0) return -1;
    } else {
        push_long(m, r, 0x000AB1ECu);               /* 0x0AB1E8 bsr.w $ab5da */
        if (pb_0AB5DA(m, r) < 0) return -1;
    }

    r->a[7] += 4u;                                  /* 0x0AB1F8 rts */
    return 0;
}
