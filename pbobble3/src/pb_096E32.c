/* ROM 0x096E32: draw an 8-element rotating sprite ring around (D0.w, D1.w) using angle A5-0x622 via 0x097A1A. */
#include "pb_auto.h"

/* ROM 0x097A1A: clip and queue a rotated sprite descriptor via Pb_08A5E2. */
static int sub_097A1A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6;
    uint32_t a0;
    uint16_t d0, d1, d2, d3;

    /* 0x097A1A link.w a6, #$0 */
    push_long(m, r, r->a[6]);
    a6 = r->a[7];
    r->a[6] = a6;

    /* 0x097A1E movem.l d0-d5/a0, -(a7) */
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[5]);
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    /* 0x097A22..0x097A32 */
    a0 = rd32(m, a6 + 8u);
    d0 = (uint16_t)(rd16(m, a6 + 12u) + 0x00A0u);
    d1 = (uint16_t)(0x0098u - rd16(m, a6 + 14u));

    /* 0x097A36..0x097A50 */
    d2 = (uint16_t)(((uint16_t)rd8(m, a0 + 1u) + 1u) << 3);
    d3 = (uint16_t)(((uint16_t)rd8(m, a0) + 1u) << 4);
    d0 = (uint16_t)(d0 - d2 - rd16(m, a5 + 0x3064u));
    d1 = (uint16_t)(d1 - d3 + rd16(m, a5 + 0x3068u));

    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);
    r->d[2] = d2;
    r->d[3] = d3;

    /* 0x097A54..0x097A6C bounds check */
    if ((int16_t)d0 <= 0x0140 && (int16_t)d1 <= 0x00E8) {
        d2 = (uint16_t)(0u - (uint16_t)(d2 << 1));
        d3 = (uint16_t)(0u - d3);
        r->d[2] = d2;
        r->d[3] = d3;
        if ((int16_t)d0 > (int16_t)d2 && (int16_t)d1 > (int16_t)d3) {
            /* 0x097A6E..0x097A8E */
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

    /* 0x097A92..0x097A98 movem.l (a7)+, d0-d5/a0 ; unlk a6 ; rts */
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

int Pb_096E32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t base_x = (uint16_t)r->d[0];
    uint16_t base_y = (uint16_t)r->d[1];
    uint16_t attr = (uint16_t)r->d[2];
    uint32_t a0 = r->a[0];
    uint16_t d6, d7;

    /* 0x096E32 movem.l d0-d7, -(a7) */
    for (int i = 7; i >= 0; --i) {
        push_long(m, r, r->d[i]);
    }

    /* 0x096E36..0x096E40 */
    d6 = (uint16_t)((uint16_t)(0u - rd16(m, a5 - 0x0622u)) & 0x00FFu);
    d7 = 7u;
    r->d[6] = set_word(r->d[6], d6);
    r->d[7] = set_word(r->d[7], d7);

    for (;;) {
        uint16_t d5 = rd16(m, (uint32_t)(0x00096E8E + (int32_t)(int16_t)d6 * 4));
        uint16_t d4 = rd16(m, (uint32_t)(0x00096E8C + (int32_t)(int16_t)d6 * 4));
        uint32_t d3;

        /* 0x096E54..0x096E64 */
        d3 = ((uint32_t)d6 << 9);
        d3 = (d3 >> 16) | (d3 << 16);
        d3 ^= 1u;
        d4 = (uint16_t)(d4 + base_x);
        d5 = (uint16_t)(d5 + base_y);

        r->d[3] = d3;
        r->d[4] = set_word(r->d[4], d4);
        r->d[5] = set_word(r->d[5], d5);

        /* 0x096E66..0x096E7A */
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

        /* 0x096E7E..0x096E82 addi.b #$20, d6 ; dbra d7, $96e44 */
        d6 = (d6 & 0xFF00u) | (uint8_t)(d6 + 0x20u);
        r->d[6] = set_word(r->d[6], d6);
        d7 = (uint16_t)(d7 - 1u);
        r->d[7] = set_word(r->d[7], d7);
        if (d7 == 0xFFFFu) {
            break;
        }
    }

    /* 0x096E86..0x096E8A movem.l (a7)+, d0-d7 ; rts */
    for (int i = 0; i < 8; ++i) {
        r->d[i] = rd32(m, r->a[7] + (uint32_t)(i * 4));
    }
    r->a[7] = sp + 4u;
    return 0;
}
