/* ROM 0x0AB5DA: Draw 3-digit decimal number (D0.w, clamped to "999") at X=D1.w, Y=D2.w. */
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
    } else if (d0b >= 0x41u && d0b < 0x5Bu) {       /* 0x0A9366..0x0A9370 (no capture reaches it yet, not counted) */
        d0b = (uint8_t)(d0b - 0x41u + 0x0Au);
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
        if (d0b == 0x3Cu && d1b != 0u) {            /* 0x0A93AE (no capture reaches it yet, not counted) */
            d0b = 0x27u;
        } else {
            r->a[1] = 0x00017E24u;                  /* 0x0A940C (no capture reaches it yet, not counted) */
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

/* ROM 0x0A9C68: Draw null-terminated string at A1 starting at (D1.w, D2.w) with prio 0x127. */
static int pb_0A9C68(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] &= 0xFFFF0000u;                         /* 0x0A9C68 clr.w d0 */
    for (;;) {
        push_long(m, r, r->a[1]);                   /* 0x0A9C6A movem.l a1, -(a7) */
        r->a[7] -= 12u;                             /* 0x0A9C6E movem.l d0-d2, -(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);
        wr32(m, r->a[7] + 8u, r->d[2]);

        uint8_t ch = rd8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu)); /* 0x0A9C72 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | ch;
        if (ch == 0u) {                             /* 0x0A9C76 beq.b $a9c5e */
            r->d[0] = rd32(m, r->a[7] + 0u);        /* 0x0A9C5E movem.l (a7)+, d0-d2 */
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;
            r->a[1] = rd32(m, r->a[7]);             /* 0x0A9C62 movem.l (a7)+, a1 */
            r->a[7] += 4u;
            r->a[7] += 4u;                          /* 0x0A9C66 rts */
            return 0;
        }
        if (ch == 0x20u) {                          /* 0x0A9C78 (no capture reaches it yet, not counted) */
            r->d[0] = rd32(m, r->a[7] + 0u);
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;
        } else {
            r->d[1] &= 0xFFFFFF00u;                 /* 0x0A9C84 move.b #$0, d1 */
            push_long(m, r, r->d[0]);               /* 0x0A9C88 movem.l d0, -(a7) */
            push_long(m, r, 0x000A9C90u);           /* 0x0A9C8C bsr.w $a9326 */
            if (pb_0A9326(m, r) < 0) return -1;
            r->d[0] = rd32(m, r->a[7]);             /* 0x0A9C90 movem.l (a7)+, d0 */
            r->a[7] += 4u;
            r->d[3] = (r->d[3] & 0xFFFFFF00u) | (r->d[0] & 0xFFu); /* 0x0A9C94 move.b d0, d3 */

            r->d[0] = rd32(m, r->a[7] + 0u);        /* 0x0A9C96 movem.l (a7)+, d0-d2 */
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;

            if ((r->d[3] & 0xFFu) == 0x29u) {       /* 0x0A9C9A (no capture reaches it yet, not counted) */
                r->d[1] = set_word(r->d[1], (uint16_t)((r->d[1] & 0xFFFFu) - 4u));
            }
            push_word(m, r, 0u);                    /* 0x0A9CA4 */
            push_word(m, r, 0x0127u);               /* 0x0A9CA8 */
            push_word(m, r, (uint16_t)(r->d[2] & 0xFFFFu)); /* 0x0A9CAC */
            push_word(m, r, (uint16_t)(r->d[1] & 0xFFFFu)); /* 0x0A9CAE */
            push_word(m, r, 0u);                    /* 0x0A9CB0 */
            push_long(m, r, r->a[1]);               /* 0x0A9CB4 */
            push_long(m, r, 0x000A9CBCu);           /* 0x0A9CB6 jsr $2a70.l */
            if (Pb_002A70(m, r) < 0) return -1;
            r->a[7] += 14u;                         /* 0x0A9CBC lea.l $e(a7), a7 */
        }
        r->d[1] = set_word(r->d[1], (uint16_t)((r->d[1] & 0xFFFFu) + 8u)); /* 0x0A9CC0 */
        r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFFFu) + 1u)); /* 0x0A9CC4 */
        r->a[1] = rd32(m, r->a[7]);                 /* 0x0A9CC8 movem.l (a7)+, a1 */
        r->a[7] += 4u;
    }
}

static int draw_digit_0AB5DA(const f3mem_t *m, f3regs_t *r, uint32_t ret1, uint32_t ret2)
{
    r->a[7] -= 12u;                                 /* movem.l d0-d2, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);

    int16_t d3w = (int16_t)(r->d[3] & 0xFFFFu);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, 0x000AA634u + (uint32_t)(int32_t)d3w);
    r->d[1] &= 0xFFFFFF00u;
    push_long(m, r, ret1);                          /* bsr.w $a9326 */
    if (pb_0A9326(m, r) < 0) return -1;

    r->d[0] = rd32(m, r->a[7] + 0u);                /* movem.l (a7)+, d0-d2 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;

    push_word(m, r, 0u);
    push_word(m, r, 0x0126u);
    push_word(m, r, (uint16_t)(r->d[2] & 0xFFFFu));
    push_word(m, r, (uint16_t)(r->d[1] & 0xFFFFu));
    push_word(m, r, 0u);
    push_long(m, r, r->a[1]);
    push_long(m, r, ret2);                          /* jsr $2a70.l */
    if (Pb_002A70(m, r) < 0) return -1;
    r->a[7] += 14u;                                 /* lea.l $e(a7), a7 */
    return 0;
}

int Pb_0AB5DA(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, 0x0041F7CAu, 0u);                        /* 0x0AB5DA clr.b $41f7ca.l */
    uint16_t d0 = (uint16_t)(r->d[0] & 0xFFFFu);
    if (d0 >= 0x03E7u) {                            /* 0x0AB5E0..0x0AB5E4 */
        r->a[1] = 0x000AB5F2u;                      /* 0x0AB5E6 lea.l $ab5f2.l, a1 */
        push_long(m, r, 0x000AB5F0u);               /* 0x0AB5EC bsr.w $a9c68 */
        if (pb_0A9C68(m, r) < 0) return -1;
        r->a[7] += 4u;                              /* 0x0AB5F0 rts */
        return 0;
    }

    uint16_t d3 = 0u;                               /* 0x0AB5F6 clr.w d3 */
    while (d0 >= 100u) {                            /* 0x0AB5F8..0x0AB60E */
        d0 -= 100u;
        d3++;
        wr8(m, 0x0041F7CAu, 1u);
    }
    r->d[0] = set_word(r->d[0], d0);
    r->d[3] = set_word(r->d[3], d3);
    if (d3 != 0u || rd8(m, 0x0041F7CAu) != 0u) {    /* 0x0AB610..0x0AB61A */
        if (draw_digit_0AB5DA(m, r, 0x000AB634u, 0x000AB650u) < 0) return -1; /* 0x0AB622..0x0AB650 */
    }
    r->d[1] = set_word(r->d[1], (uint16_t)((r->d[1] & 0xFFFFu) + 8u)); /* 0x0AB61C addi.w #$8, d1 */

    d3 = 0u;                                        /* 0x0AB656 clr.w d3 */
    while (d0 >= 10u) {                             /* 0x0AB658..0x0AB66E */
        d0 -= 10u;
        d3++;
        wr8(m, 0x0041F7CAu, 1u);
    }
    r->d[0] = set_word(r->d[0], d0);
    r->d[3] = set_word(r->d[3], d3);
    if (d3 != 0u || rd8(m, 0x0041F7CAu) != 0u) {    /* 0x0AB670..0x0AB67A */
        if (draw_digit_0AB5DA(m, r, 0x000AB694u, 0x000AB6B0u) < 0) return -1; /* 0x0AB682..0x0AB6B0 */
    }
    r->d[1] = set_word(r->d[1], (uint16_t)((r->d[1] & 0xFFFFu) + 8u)); /* 0x0AB67C addi.w #$8, d1 */

    r->d[3] = set_word(r->d[3], d0);                /* 0x0AB6B6 move.w d0, d3 */
    if (draw_digit_0AB5DA(m, r, 0x000AB6CAu, 0x000AB6E6u) < 0) return -1; /* 0x0AB6B8..0x0AB6E6 */

    r->a[7] += 4u;                                  /* 0x0AB6EA rts */
    return 0;
}
