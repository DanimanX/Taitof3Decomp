/* ROM 0x096DEC: draw up to 28 background rotating rings from table 0x098768 via 0x096E32. */
#include "pb_auto.h"

/* ROM 0x0973AC: look up layout byte table pointer from 0x098768 indexed by A5+0x305C into A0. */
static int sub_0973AC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    int16_t idx;

    /* 0x0973AC movem.l d0, -(a7) */
    push_long(m, r, r->d[0]);

    /* 0x0973B0..0x0973BA */
    idx = (int16_t)rd16(m, a5 + 0x305Cu);
    r->a[0] = rd32(m, (uint32_t)(0x00098768 + (int32_t)idx * 4));

    /* 0x0973BE..0x0973C2 */
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] = sp + 4u;
    return 0;
}

/* ROM 0x09743E: decode cell index D0 into (X, Y) offsets in (D0.w, D1.w) from table 0x097450. */
static int sub_09743E(const f3mem_t *m, f3regs_t *r)
{
    int16_t idx = (int16_t)r->d[0];
    uint16_t x = rd16(m, (uint32_t)(0x00097450 + (int32_t)idx * 4));
    uint16_t y = rd16(m, (uint32_t)(0x00097452 + (int32_t)idx * 4));

    r->d[1] = set_word(r->d[1], y);
    r->d[0] = set_word(r->d[0], x);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x097A1A: clip and queue a rotated sprite descriptor via Pb_08A5E2. */
static int sub_097A1A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6;
    uint32_t a0;
    uint16_t d0, d1, d2, d3;

    push_long(m, r, r->a[6]);
    a6 = r->a[7];
    r->a[6] = a6;

    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[5]);
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    a0 = rd32(m, a6 + 8u);
    d0 = (uint16_t)(rd16(m, a6 + 12u) + 0x00A0u);
    d1 = (uint16_t)(0x0098u - rd16(m, a6 + 14u));

    d2 = (uint16_t)(((uint16_t)rd8(m, a0 + 1u) + 1u) << 3);
    d3 = (uint16_t)(((uint16_t)rd8(m, a0) + 1u) << 4);
    d0 = (uint16_t)(d0 - d2 - rd16(m, a5 + 0x3064u));
    d1 = (uint16_t)(d1 - d3 + rd16(m, a5 + 0x3068u));

    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);
    r->d[2] = d2;
    r->d[3] = d3;

    if ((int16_t)d0 <= 0x0140 && (int16_t)d1 <= 0x00E8) {
        d2 = (uint16_t)(0u - (uint16_t)(d2 << 1));
        d3 = (uint16_t)(0u - d3);
        r->d[2] = d2;
        r->d[3] = d3;
        if ((int16_t)d0 > (int16_t)d2 && (int16_t)d1 > (int16_t)d3) {
            d2 = (uint16_t)(0u - rd16(m, a6 + 0x16u));
            r->d[2] = set_word(r->d[2], d2);
            push_word(m, r, d2);
            push_word(m, r, rd16(m, a6 + 0x14u));
            push_word(m, r, rd16(m, a6 + 0x12u));
            push_word(m, r, rd16(m, a6 + 0x10u));
            push_word(m, r, d1);
            push_word(m, r, d0);
            push_long(m, r, a0);
            push_long(m, r, 0x00097A8Eu);
            Pb_08A5E2(m, r);
            r->a[7] += 16u;
        }
    }

    r->d[0] = rd32(m, a6 - 28u);
    r->d[1] = rd32(m, a6 - 24u);
    r->d[2] = rd32(m, a6 - 20u);
    r->d[3] = rd32(m, a6 - 16u);
    r->d[4] = rd32(m, a6 - 12u);
    r->d[5] = rd32(m, a6 - 8u);
    r->a[0] = rd32(m, a6 - 4u);
    r->a[6] = rd32(m, a6);
    r->a[7] = a6 + 8u;
    return 0;
}

/* ROM 0x096E32: draw an 8-element rotating sprite ring around (D0.w, D1.w). */
static int sub_096E32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t base_x = (uint16_t)r->d[0];
    uint16_t base_y = (uint16_t)r->d[1];
    uint16_t attr = (uint16_t)r->d[2];
    uint32_t a0 = r->a[0];
    uint16_t d6, d7;

    for (int i = 7; i >= 0; --i) {
        push_long(m, r, r->d[i]);
    }

    d6 = (uint16_t)((uint16_t)(0u - rd16(m, a5 - 0x0622u)) & 0x00FFu);
    d7 = 7u;
    r->d[6] = set_word(r->d[6], d6);
    r->d[7] = set_word(r->d[7], d7);

    for (;;) {
        uint16_t d5 = rd16(m, (uint32_t)(0x00096E8E + (int32_t)(int16_t)d6 * 4));
        uint16_t d4 = rd16(m, (uint32_t)(0x00096E8C + (int32_t)(int16_t)d6 * 4));
        uint32_t d3;

        d3 = ((uint32_t)d6 << 9);
        d3 = (d3 >> 16) | (d3 << 16);
        d3 ^= 1u;
        d4 = (uint16_t)(d4 + base_x);
        d5 = (uint16_t)(d5 + base_y);

        r->d[3] = d3;
        r->d[4] = set_word(r->d[4], d4);
        r->d[5] = set_word(r->d[5], d5);

        push_word(m, r, d5);
        push_word(m, r, attr);
        push_word(m, r, (uint16_t)d3);
        push_word(m, r, 0u);
        push_word(m, r, d5);
        push_word(m, r, d4);
        push_long(m, r, a0);
        push_long(m, r, 0x00096E7Au);
        sub_097A1A(m, r);
        r->a[7] += 16u;

        d6 = (d6 & 0xFF00u) | (uint8_t)(d6 + 0x20u);
        r->d[6] = set_word(r->d[6], d6);
        d7 = (uint16_t)(d7 - 1u);
        r->d[7] = set_word(r->d[7], d7);
        if (d7 == 0xFFFFu) {
            break;
        }
    }

    for (int i = 0; i < 8; ++i) {
        r->d[i] = rd32(m, r->a[7] + (uint32_t)(i * 4));
    }
    r->a[7] = sp + 4u;
    return 0;
}

/* Indirect anim frame selectors in table 0x0972B8 (0x09728C..0x0972B6). */
static int anim_select_mod(const f3mem_t *m, f3regs_t *r, uint32_t target)
{
    uint32_t d0 = r->d[0];
    uint16_t idx;

    switch (target) {
    case 0x0009728Cu: /* 0x09728C: andi.w #$1, d0 ; move.l (a0, d0.w * 4), d0 ; rts */
        idx = (uint16_t)(d0 & 1u);
        break;
    case 0x00097296u: /* 0x097296: andi.w #$3, d0 ; move.l (a0, d0.w * 4), d0 ; rts */
        idx = (uint16_t)(d0 & 3u);
        break;
    case 0x000972A0u: /* 0x0972A0: divu.w #$5, d0 ; swap d0 ; move.l (a0, d0.w * 4), d0 ; rts */
        idx = (uint16_t)(d0 % 5u);
        break;
    case 0x000972ACu: /* 0x0972AC: divu.w #$7, d0 ; swap d0 ; move.l (a0, d0.w * 4), d0 ; rts */
        idx = (uint16_t)(d0 % 7u);
        break;
    default:
        return -1;
    }

    r->d[0] = rd32(m, (uint32_t)(r->a[0] + (int32_t)(int16_t)idx * 4));
    r->a[7] += 4u;
    return 0;
}

int Pb_096DEC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = 0x00097308u;
    uint32_t a2 = 0x000972B8u;
    uint32_t a3 = 0x000972E0u;
    uint32_t a4;
    uint32_t d6 = 0u;
    uint32_t d7 = 0u;

    /* 0x096DEC..0x096DF4 */
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = a3;

    /* 0x096DF8..0x096E00 bsr.w $973ac ; movea.l a0, a4 ; moveq #0, d6 ; moveq #0, d7 */
    push_long(m, r, 0x00096DFCu);
    sub_0973AC(m, r);
    a4 = r->a[0];
    r->a[4] = a4;
    r->d[6] = d6;
    r->d[7] = d7;

    for (;;) {
        /* 0x096E02..0x096E04 move.b (a4)+, d6 ; bmi.w $96e28 */
        uint8_t b = rd8(m, a4);
        a4 += 1u;
        r->a[4] = a4;
        d6 = (d6 & 0xFFFFFF00u) | b;
        r->d[6] = d6;

        if ((int8_t)b >= 0) {
            uint32_t d0;
            uint32_t target;

            /* 0x096E08 movea.l (a3, d6.w * 4), a0 */
            r->a[0] = rd32(m, (uint32_t)(a3 + (int32_t)(int16_t)d6 * 4));

            /* 0x096E0C..0x096E12 moveq #0, d0 ; move.w -$622(a5), d0 ; lsr.w #2, d0 */
            d0 = (uint32_t)(rd16(m, a5 - 0x0622u) >> 2);
            r->d[0] = d0;

            /* 0x096E14 jsr ([a2, d6.w * 4]) */
            target = rd32(m, (uint32_t)(a2 + (int32_t)(int16_t)d6 * 4));
            push_long(m, r, 0x00096E18u);
            if (anim_select_mod(m, r, target) < 0) {
                return -1;
            }

            /* 0x096E18..0x096E1C movea.l d0, a0 ; move.w d7, d0 ; bsr.w $9743e */
            r->a[0] = r->d[0];
            r->d[0] = set_word(r->d[0], (uint16_t)d7);
            push_long(m, r, 0x00096E20u);
            sub_09743E(m, r);

            /* 0x096E20..0x096E24 move.w (a1, d6.w * 2), d2 ; bsr.w $96e32 */
            r->d[2] = set_word(r->d[2], rd16(m, (uint32_t)(a1 + (int32_t)(int16_t)d6 * 2)));
            push_long(m, r, 0x00096E28u);
            sub_096E32(m, r);
        }

        /* 0x096E28..0x096E2E addq.w #$1, d7 ; cmpi.w #$1b, d7 ; ble.b $96e02 */
        d7 = set_word(d7, (uint16_t)(d7 + 1u));
        r->d[7] = d7;
        if ((int16_t)(uint16_t)d7 > 0x001B) {
            break;
        }
    }

    /* 0x096E30 rts */
    r->a[7] += 4u;
    return 0;
}
