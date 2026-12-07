/* ROM 0x0291D6: dispatch sprite/graphic script entries from A6 list */
#include "gl_auto.h"

/* 0x028A78 (copied static helper from Gl_028A78) */
static uint32_t divs_w_28a78(int32_t dividend, int16_t divisor)
{
    int16_t quot = (int16_t)(dividend / divisor);
    int16_t rem = (int16_t)(dividend % divisor);
    return ((uint32_t)(uint16_t)rem << 16) | (uint16_t)quot;
}

static void emit_seg_28a78(const f3mem_t *m, f3regs_t *r, uint16_t code, uint16_t attr)
{
    uint16_t d2w = (uint16_t)(r->d[2] & 0x0FFFu);

    r->d[2] = set_word(r->d[2], d2w);
    r->a[0] -= 8u;
    wr16(m, r->a[0], (uint16_t)r->d[6]);
    r->a[0] -= 2u;
    wr16(m, r->a[0], d2w);
    r->a[0] -= 2u;
    wr16(m, r->a[0], (uint16_t)r->d[3]);
    r->a[0] -= 2u;
    wr16(m, r->a[0], code);
    r->a[0] -= 2u;
    wr16(m, r->a[0], attr);
}

/* ROM 0x028A78: update 24 laser/beam segments at A4 and emit sprite words below A0 */
static int sGl_028A78(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d7w;

    r->a[1] = rd32(m, r->a[5] + 0x6204u) + 0x50u;
    d7w = 0x17u;
    r->d[7] = d7w;

    do {
        uint16_t d5w;
        uint8_t flag2;
        uint16_t d1w;
        uint16_t d6w;

        d5w = rd16(m, r->a[4]);
        r->d[5] = set_word(r->d[5], d5w);
        if ((int16_t)d5w < 0) {
            goto next;
        }
        d5w = (uint16_t)(d5w - 1u);
        r->d[5] = set_word(r->d[5], d5w);
        wr16(m, r->a[4], d5w);
        if ((int16_t)d5w < 0) {
            goto next;
        }

        flag2 = rd8(m, r->a[4] + 2u);
        if (flag2 != 0u) {
            r->d[0] = rd32(m, r->a[5] - 0x2BBCu);
            wr32(m, r->a[4] + 8u, rd32(m, r->a[4] + 8u) + r->d[0]);
            if (d5w >= 0x4Eu) {
                goto next;
            }
        } else {
            if (d5w >= 0x4Eu) {
                goto next;
            }
            r->d[0] = rd32(m, r->a[5] - 0x2BBCu);
            wr32(m, r->a[4] + 8u, rd32(m, r->a[4] + 8u) + r->d[0]);
        }

        if (d5w <= 0x0Fu) {
            r->a[2] = 0x00028BD6u + (uint32_t)(int32_t)(int16_t)d5w * 4u;
            goto read_tbl;
        }
        d5w = (uint16_t)(d5w - 0x46u);
        r->d[5] = set_word(r->d[5], d5w);
        if ((int16_t)d5w >= 0) {
            r->a[2] = 0x00028BB6u + (uint32_t)(int32_t)(int16_t)d5w * 4u;
            goto read_tbl;
        }
        d5w &= 1u;
        r->d[5] = set_word(r->d[5], d5w);
        r->d[4] = 0u;
        r->d[5] = 0u;
        r->d[6] = (d5w != 0u) ? 4u : 0x10u;
        r->d[6] = (r->d[6] & 0xFFFFFF00u) | (uint8_t)(r->d[6] + rd8(m, r->a[4] + 3u));
        goto check_flag2;

    read_tbl:
        r->d[5] = rd8(m, r->a[2]);
        r->a[2] += 1u;
        r->d[4] = set_word(r->d[4], (uint16_t)(int16_t)(int8_t)rd8(m, r->a[2]));
        r->a[2] += 1u;
        r->d[6] = (uint8_t)(rd8(m, r->a[4] + 3u) + rd8(m, r->a[2]));
        r->a[2] += 1u;

    check_flag2:
        if (flag2 == 0u) {
            d6w = rd16(m, r->a[4]);
            if (d6w <= 0x0Fu) {
                d6w = rd16(m, 0x00028C16u + (uint32_t)d6w * 2u);
            } else {
                d6w = (uint16_t)(((d6w & 1u) * 2u) + 0x34u);
            }
            r->d[6] = set_word(r->d[6], d6w);
        }

        d1w = rd16(m, r->a[4] + 0x0Cu);
        r->d[1] = set_word(r->d[1], d1w);
        r->d[2] = divs_w_28a78((int32_t)(rd32(m, r->a[4] + 4u) - rd32(m, r->a[5] - 0x2968u)), (int16_t)d1w);
        r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - 0x11u));
        r->d[3] = divs_w_28a78((int32_t)rd32(m, r->a[4] + 8u), (int16_t)d1w);
        r->d[3] = set_word(r->d[3], (uint16_t)((r->d[3] + r->d[4] + rd16(m, r->a[4] + 0x0Eu)) & 0x0FFFu));

        if (r->a[0] <= r->a[1]) {
            goto next;
        }
        d1w = rd16(m, r->a[4] + 0x12u);
        r->d[1] = set_word(r->d[1], d1w);
        if (d1w != 0u) {
            emit_seg_28a78(m, r, (uint16_t)r->d[5], d1w);
        }
        d1w = rd16(m, r->a[4] + 0x14u);
        r->d[1] = set_word(r->d[1], d1w);
        if (d1w != 0u) {
            r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] + 6u));
            emit_seg_28a78(m, r, (uint16_t)r->d[5], d1w);
        }
        r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] + 6u));
        emit_seg_28a78(m, r, (uint16_t)r->d[5], rd16(m, r->a[4] + 0x16u));

        r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] + 6u));
        r->d[1] = flag2 ? 0x15u : 0x0Au;
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + rd16(m, 0x000C71CEu)));
        emit_seg_28a78(m, r, (uint16_t)r->d[5], (uint16_t)r->d[1]);

    next:
        r->a[4] += 0x18u;
        d7w = (uint16_t)(d7w - 1u);
        r->d[7] = set_word(r->d[7], d7w);
    } while (d7w != 0xFFFFu);

    r->a[7] += 4u;
    return 0;
}

/* ROM 0x03C9C8: update 48 player-shot/subweapon slots at A4, test player hit and emit sprites below A0 */
static int sGl_03C9C8(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d7w;

    /* 0x03C9C8 tst.w -$5ce4(a5) ; beq.b $3c9e2 */
    if (rd16(m, r->a[5] - 0x5CE4u) != 0u) {
        r->a[2] = r->a[5] + 0x6220u;
        r->d[0] = 0xFFFFFFFFu;
        d7w = 0x2Fu;
        r->d[7] = d7w;
        do {
            wr32(m, r->a[2], r->d[0]);
            r->a[2] += 0x24u;
            d7w = (uint16_t)(d7w - 1u);
            r->d[7] = set_word(r->d[7], d7w);
        } while (d7w != 0xFFFFu);
        r->a[7] += 4u;
        return 0;
    }

    /* 0x03C9E2..0x03C9EE */
    r->a[1] = rd32(m, r->a[5] + 0x6204u) + 0x30u;
    r->d[6] = rd32(m, r->a[5] - 0x2968u);
    d7w = 0x2Fu;
    r->d[7] = d7w;

    do {
        uint16_t d2w;
        uint16_t d0w;
        uint16_t d1w;
        uint8_t d2b;
        uint32_t d3;

        /* 0x03C9F0 tst.l (a4) ; bpl.b $3ca0e */
        if ((int32_t)rd32(m, r->a[4]) < 0) {
            goto next_slot;
        }

        /* 0x03CA0E..0x03CA22 */
        r->d[0] = rd32(m, r->a[4] + 0x0Cu) + rd32(m, r->a[4] + 0x14u);
        r->d[1] = rd32(m, r->a[4] + 0x10u) + rd32(m, r->a[4] + 0x18u);
        wr32(m, r->a[4] + 0x0Cu, r->d[0]);
        wr32(m, r->a[4] + 0x10u, r->d[1]);

        /* 0x03CA26 jsr $258d8.l */
        push_long(m, r, 0x0003CA2Cu);
        Gl_0258D8(m, r);

        /* 0x03CA2C..0x03CA48 */
        r->d[0] = (uint32_t)((int32_t)(r->d[0] - r->d[6]) >> 8);
        r->d[1] = (uint32_t)((int32_t)r->d[1] >> 8);
        d2w = (uint16_t)(r->d[0] + 0x78u);
        r->d[2] = set_word(r->d[2], d2w);
        if (d2w > 0x00F0u) {
            /* 0x03C9FE */
            wr32(m, r->a[4], 0xFFFFFFFFu);
            goto next_slot;
        }
        d2w = (uint16_t)(r->d[1] + 0xA8u);
        r->d[2] = set_word(r->d[2], d2w);
        if (d2w > 0x0150u) {
            wr32(m, r->a[4], 0xFFFFFFFFu);
            goto next_slot;
        }

        /* 0x03CA4A cmpa.l a1,a0 ; bls.w $3caf6 */
        if (r->a[0] <= r->a[1]) {
            goto next_slot;
        }

        /* 0x03CA50 move.w $6(a4),d2 ; bmi.b $3ca92 */
        d2w = rd16(m, r->a[4] + 6u);
        r->d[2] = set_word(r->d[2], d2w);
        if ((int16_t)d2w >= 0) {
            uint16_t d3w;
            uint32_t tbl;

            wr16(m, r->a[4] + 6u, (uint16_t)(d2w - 1u));
            r->a[0] -= 8u;
            wr16(m, r->a[0], 0x000Cu);
            r->a[2] = rd32(m, r->a[4] + 0x20u);
            d3 = (uint32_t)((int32_t)(rd32(m, r->a[2]) - r->d[6]) >> 8);
            r->a[2] += 4u;
            d3 = set_word(d3, (uint16_t)((d3 + rd16(m, r->a[4] + 0x1Cu)) & 0x0FFFu));
            r->a[0] -= 2u;
            wr16(m, r->a[0], (uint16_t)d3);
            d3 = (uint32_t)((int32_t)rd32(m, r->a[2]) >> 8);
            r->a[2] += 4u;
            d3 = set_word(d3, (uint16_t)((d3 + rd16(m, r->a[4] + 0x1Eu)) & 0x0FFFu));
            r->a[0] -= 2u;
            wr16(m, r->a[0], (uint16_t)d3);
            r->a[0] -= 2u;
            wr16(m, r->a[0], 0u);
            d3w = rd16(m, r->a[4] + 8u);
            r->d[3] = set_word(d3, d3w);
            tbl = rd32(m, 0x0003CB00u + (uint32_t)(int32_t)(int16_t)d3w * 4u);
            r->a[2] = tbl;
            r->a[0] -= 2u;
            wr16(m, r->a[0], rd16(m, rd32(m, tbl + (uint32_t)(int32_t)(int16_t)d2w * 4u)));
        }

        /* 0x03CA92..0x03CAF4 */
        r->a[2] = rd32(m, r->a[4]) + (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4] + 0x0Au);
        d2b = rd8(m, r->a[2]) & 0x60u;
        r->a[0] -= 8u;
        if (d2b == 0u) {
            wr16(m, r->a[0], 0x000Cu);
        } else if (d2b == 0x40u) {
            wr16(m, r->a[0], 0x020Cu);
        } else if (d2b == 0x20u) {
            wr16(m, r->a[0], 0x010Cu);
        } else {
            wr16(m, r->a[0], 0x030Cu);
        }

        d0w = (uint16_t)((r->d[0] - 8u) & 0x0FFFu);
        r->d[0] = set_word(r->d[0], d0w);
        r->a[0] -= 2u;
        wr16(m, r->a[0], d0w);

        d1w = (uint16_t)((r->d[1] - 8u) & 0x0FFFu);
        r->d[1] = set_word(r->d[1], d1w);
        r->a[0] -= 2u;
        wr16(m, r->a[0], d1w);

        d2w = (uint16_t)((rd8(m, r->a[2]) & 0x1Fu) + rd16(m, r->a[4] + 4u));
        r->a[2] += 1u;
        r->d[2] = set_word(r->d[2], d2w);
        r->a[0] -= 2u;
        wr16(m, r->a[0], 0u);
        if ((int8_t)rd8(m, r->a[2]) < 0) {
            wr16(m, r->a[4] + 0x0Au, 0u);
        } else {
            wr16(m, r->a[4] + 0x0Au, (uint16_t)(rd16(m, r->a[4] + 0x0Au) + 1u));
        }
        r->a[0] -= 2u;
        wr16(m, r->a[0], d2w);

    next_slot:
        r->a[4] += 0x24u;
        d7w = (uint16_t)(d7w - 1u);
        r->d[7] = set_word(r->d[7], d7w);
    } while (d7w != 0xFFFFu);

    r->a[7] += 4u;
    return 0;
}

static int sGl_032758(const f3mem_t *m, f3regs_t *r)
{
    uint8_t d6b;
    uint16_t d0w;
    uint16_t d5w;
    uint16_t d6w;
    uint16_t d7w;

    /* 0x032758 move.b (a4)+,d6 */
    d6b = rd8(m, r->a[4]++);
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | d6b;

    if ((int8_t)d6b < 0) {
        /* 0x032854..032876 */
        uint32_t d0 = rd8(m, r->a[4]);
        d0w = (uint16_t)(-(int16_t)(d0 << 3) + (int16_t)r->a[0] - (int16_t)rd16(m, r->a[5] + 0x6206u));
        r->d[0] = set_word(d0, d0w);
        if ((int16_t)d0w < 0) {
            r->a[7] += 4u;
            return 0;
        }
        r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] & 0xFFu));
        d6w = (uint16_t)(r->d[6] & 0x7Fu);
        r->d[6] = set_word(r->d[6], d6w);
        if (d6w == 0u) {
            /* 0x0328E2..0x0328EE */
            r->a[0] -= 8u;
            wr16(m, r->a[0], (uint16_t)r->d[5]);
            r->a[0] -= 4u;
            wr32(m, r->a[0], r->d[1]);
            r->a[0] -= 2u;
            wr16(m, r->a[0], (uint16_t)r->d[4]);
            r->a[0] -= 2u;
            wr16(m, r->a[0], rd16(m, r->a[4] + 1u));
            r->a[7] += 4u;
            return 0;
        }
        r->d[7] = rd8(m, r->a[4]++);
        r->a[4] += (uint32_t)(int32_t)(int16_t)r->d[7];
        /* 0x032876 jmp ([$3287e,pc,d6.w*4]) */
        if (d6w == 6u) {
            /* 0x0330CA..0x0330F6 */
            r->a[0] -= 8u;
            wr16(m, r->a[0], 0x7400u);
            r->a[0] -= 8u;
            r->a[4] -= 2u;
            wr16(m, r->a[0], rd16(m, r->a[4]));
            r->a[0] -= 8u;
            wr16(m, r->a[0], 0xCC00u);
            r->a[0] -= 8u;
            r->a[4] -= 2u;
            wr16(m, r->a[0], rd16(m, r->a[4]));
            r->a[0] -= 8u;
            wr16(m, r->a[0], 0x7C00u);
            r->a[0] -= 8u;
            r->a[4] -= 2u;
            wr16(m, r->a[0], rd16(m, r->a[4]));
            r->a[0] -= 8u;
            d5w = (uint16_t)(r->d[5] | 0x0800u);
            r->d[5] = set_word(r->d[5], d5w);
            wr16(m, r->a[0], d5w);
            r->a[0] -= 4u;
            wr32(m, r->a[0], r->d[1]);
            r->a[0] -= 2u;
            wr16(m, r->a[0], (uint16_t)r->d[4]);
            r->a[0] -= 2u;
            r->a[4] -= 2u;
            wr16(m, r->a[0], rd16(m, r->a[4]));
            r->a[7] += 4u;
            return 0;
        }
        return -1;
    }

    if (d6b == 0u) {
        /* 0x03280C..0x032852 */
        int16_t off;
        uint8_t d7b = rd8(m, r->a[4]++);
        r->d[7] = (r->d[7] & 0xFFFFFF00u) | d7b;
        d0w = (uint16_t)(-(int16_t)(rd16(m, r->a[4]) << 3) + (int16_t)r->a[0] - (int16_t)rd16(m, r->a[5] + 0x6206u));
        r->d[0] = set_word(r->d[0], d0w);
        if ((int16_t)d0w < 0) {
            r->a[7] += 4u;
            return 0;
        }
        off = (int16_t)rd16(m, r->a[4]);
        r->a[4] += 2u;
        r->a[4] += (uint32_t)(int32_t)off;
        d5w = (uint16_t)(r->d[5] & 0xFFu);
        r->d[5] = set_word(r->d[5], d5w);
        r->a[0] -= 8u;
        wr16(m, r->a[0], 0x7400u);
        r->a[0] -= 8u;
        r->a[4] -= 2u;
        wr16(m, r->a[0], rd16(m, r->a[4]));
        d7w = (uint16_t)(d7b - 2u);
        r->d[7] = set_word(r->d[7], d7w);
        if ((int16_t)d7w >= 0) {
            do {
                r->a[0] -= 8u;
                wr16(m, r->a[0], 0x7C00u);
                r->a[0] -= 8u;
                r->a[4] -= 2u;
                wr16(m, r->a[0], rd16(m, r->a[4]));
                d7w = (uint16_t)(d7w - 1u);
                r->d[7] = set_word(r->d[7], d7w);
            } while (d7w != 0xFFFFu);
        }
        r->a[0] -= 8u;
        d5w |= 0x0800u;
        r->d[5] = set_word(r->d[5], d5w);
        wr16(m, r->a[0], d5w);
        r->a[0] -= 4u;
        wr32(m, r->a[0], r->d[1]);
        r->a[0] -= 2u;
        wr16(m, r->a[0], (uint16_t)r->d[4]);
        r->a[4] -= 2u;
        r->a[0] -= 2u;
        wr16(m, r->a[0], rd16(m, r->a[4]));
        r->a[7] += 4u;
        return 0;
    }

    /* 0x032762 move.b (a4)+,d7 ; beq.b $327c6 */
    {
        uint8_t d7b = rd8(m, r->a[4]++);
        int16_t off;

        r->d[7] = (r->d[7] & 0xFFFFFF00u) | d7b;
        d0w = (uint16_t)(-(int16_t)(rd16(m, r->a[4]) << 3) + (int16_t)r->a[0] - (int16_t)rd16(m, r->a[5] + 0x6206u));
        r->d[0] = set_word(r->d[0], d0w);
        if ((int16_t)d0w < 0) {
            r->a[7] += 4u;
            return 0;
        }
        off = (int16_t)rd16(m, r->a[4]);
        r->a[4] += 2u;
        r->a[4] += (uint32_t)(int32_t)off;
        d5w = (uint16_t)(r->d[5] & 0xFFu);
        r->d[5] = set_word(r->d[5], d5w);

        if (d7b == 0u) {
            /* 0x0327DC..0x03280A */
            r->a[0] -= 8u;
            wr16(m, r->a[0], 0xC400u);
            r->a[0] -= 8u;
            r->a[4] -= 2u;
            wr16(m, r->a[0], rd16(m, r->a[4]));
            d6w = (uint16_t)(d6b - 2u);
            r->d[6] = set_word(r->d[6], d6w);
            if ((int16_t)d6w >= 0) {
                do {
                    r->a[0] -= 8u;
                    wr16(m, r->a[0], 0xCC00u);
                    r->a[0] -= 8u;
                    r->a[4] -= 2u;
                    wr16(m, r->a[0], rd16(m, r->a[4]));
                    d6w = (uint16_t)(d6w - 1u);
                    r->d[6] = set_word(r->d[6], d6w);
                } while (d6w != 0xFFFFu);
            }
        } else {
            /* 0x03277C..0x0327B4 */
            r->a[0] -= 8u;
            wr16(m, r->a[0], 0x7400u);
            r->a[0] -= 8u;
            r->a[4] -= 2u;
            wr16(m, r->a[0], rd16(m, r->a[4]));
            d6w = d6b;
            r->d[6] = set_word(r->d[6], d6w);
            d7w = (uint16_t)(d7b - 1u);
            r->d[7] = set_word(r->d[7], d7w);
            d0w = (uint16_t)(d7w - 1u);
            r->d[0] = set_word(r->d[0], d0w);
            if ((int16_t)d0w < 0) {
                goto outer_796;
            }
            for (;;) {
                do {
                    r->a[0] -= 8u;
                    wr16(m, r->a[0], 0x7C00u);
                    r->a[0] -= 8u;
                    r->a[4] -= 2u;
                    wr16(m, r->a[0], rd16(m, r->a[4]));
                    d0w = (uint16_t)(d0w - 1u);
                    r->d[0] = set_word(r->d[0], d0w);
                } while (d0w != 0xFFFFu);
                d6w = (uint16_t)(d6w - 1u);
                r->d[6] = set_word(r->d[6], d6w);
                if (d6w == 0xFFFFu) {
                    break;
                }
                d0w = d7w;
                r->d[0] = set_word(r->d[0], d0w);
                r->a[0] -= 8u;
                wr16(m, r->a[0], 0xCC00u);
                r->a[0] -= 8u;
                r->a[4] -= 2u;
                wr16(m, r->a[0], rd16(m, r->a[4]));
                continue;
            outer_796:
                d6w = (uint16_t)(d6w - 1u);
                r->d[6] = set_word(r->d[6], d6w);
                d0w = d7w;
                r->d[0] = set_word(r->d[0], d0w);
                r->a[0] -= 8u;
                wr16(m, r->a[0], 0xCC00u);
                r->a[0] -= 8u;
                r->a[4] -= 2u;
                wr16(m, r->a[0], rd16(m, r->a[4]));
            }
        }
        r->a[0] -= 8u;
        d5w |= 0x0800u;
        r->d[5] = set_word(r->d[5], d5w);
        wr16(m, r->a[0], d5w);
        r->a[0] -= 4u;
        wr32(m, r->a[0], r->d[1]);
        r->a[0] -= 2u;
        wr16(m, r->a[0], (uint16_t)r->d[4]);
        r->a[4] -= 2u;
        r->a[0] -= 2u;
        wr16(m, r->a[0], rd16(m, r->a[4]));
        r->a[7] += 4u;
        return 0;
    }
}

/* ROM 0x0B562A: queue sound effect ID (word at SP+4) into sound DPRAM */
static int sGl_0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;
    uint16_t d1w;
    uint16_t d2w;
    uint32_t target;

    if ((rd8(m, r->a[5] - 0x5D1Cu) & 0x80u) == 0u) {
        if (rd8(m, r->a[5] - 0x5D50u) == 0u || rd8(m, r->a[5] - 0x5CF7u) == 0u) {
            r->a[7] += 4u;
            return 0;
        }
    }
    if ((rd8(m, r->a[5] - 0x7F5Cu) & 0x80u) != 0u) {
        r->a[7] += 4u;
        return 0;
    }

    /* 0x0B5644 movem.l d0-d2/a0-a2,-(a7) */
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    if (rd8(m, r->a[5] + 0x70A0u) != 0u) {
        goto done;
    }
    d0w = rd16(m, r->a[7] + 0x1Cu);
    r->d[0] = set_word(r->d[0], d0w);
    if ((int16_t)d0w < 0) {
        goto done;
    }
    d2w = rd16(m, 0x000B5EB4u);
    r->d[2] = set_word(r->d[2], d2w);
    if ((int16_t)d0w > (int16_t)d2w) {
        goto done;
    }

    r->a[1] = 0x00C00000u;
    d1w = (uint16_t)(rd16(m, r->a[1] + 0x480u) >> 1);
    r->d[1] = set_word(r->d[1], d1w);
    r->a[0] = rd32(m, r->a[5] + 0x709Cu);
    r->a[0] = rd32(m, r->a[0] + (uint32_t)(int32_t)(int16_t)d0w * 4u);
    r->d[0] = rd8(m, r->a[0]++);
    d0w = rd16(m, 0x000B568Eu + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u);
    r->d[0] = set_word(r->d[0], d0w);
    target = 0x000B568Eu + (uint32_t)(int32_t)(int16_t)d0w;
    push_long(m, r, 0x000B5682u);
    /* 0x0B567E jsr $b568e(pc,d0.w) */
    (void)target;
    return -1;

    wr16(m, r->a[1] + 0x480u, (uint16_t)(r->d[1] * 2u));
done:
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[7] += 28u;
    return 0;
}

/* ROM 0x027AF0: spawn option laser sprite entry and play sound effect */
static int sGl_027AF0(const f3mem_t *m, f3regs_t *r)
{
    uint8_t tog;
    uint32_t a1;
    uint16_t d7w;
    uint16_t d2w;

    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[7]);

    tog = (uint8_t)(~rd8(m, r->a[5] - 0x30C2u));
    wr8(m, r->a[5] - 0x30C2u, tog);
    if (tog == 0u) {
        a1 = r->a[5] - 0x30BCu;
        d7w = 0x0Fu;
        while ((int16_t)rd16(m, a1) >= 0) {
            a1 += 0x10u;
            d7w = (uint16_t)(d7w - 1u);
            if (d7w == 0xFFFFu) {
                r->a[1] = a1;
                r->d[7] = set_word(r->d[7], d7w);
                r->d[7] = rd32(m, r->a[7]);
                r->a[1] = rd32(m, r->a[7] + 4u);
                r->a[7] += 12u;
                return 0;
            }
        }
    } else {
        a1 = r->a[5] - 0x2FBCu;
        d7w = 0x0Fu;
        for (;;) {
            a1 -= 0x10u;
            if ((int16_t)rd16(m, a1) < 0) {
                break;
            }
            d7w = (uint16_t)(d7w - 1u);
            if (d7w == 0xFFFFu) {
                r->a[1] = a1;
                r->d[7] = set_word(r->d[7], d7w);
                r->d[7] = rd32(m, r->a[7]);
                r->a[1] = rd32(m, r->a[7] + 4u);
                r->a[7] += 12u;
                return 0;
            }
        }
    }

    wr16(m, a1, 0x000Au);
    a1 += 2u;
    if (r->d[2] & 0x4000u) {
        wr16(m, a1, 5u);
    } else {
        wr16(m, a1, 0u);
    }
    a1 += 2u;
    wr32(m, a1, r->d[0]);
    a1 += 4u;
    wr32(m, a1, r->d[1]);
    a1 += 4u;
    r->a[1] = a1;

    d2w = (uint16_t)r->d[2];
    d7w = (uint16_t)(d2w & 7u);
    r->d[7] = set_word(r->d[7], d7w);
    if ((int16_t)d2w >= 0) {
        wr32(m, a1, rd32(m, 0x00027B84u + (uint32_t)d7w * 4u));
        push_word(m, r, 0x002Fu);
        push_long(m, r, 0x00027B5Eu);
        if (sGl_0B562A(m, r) < 0) {
            return -1;
        }
        r->a[7] += 2u;
    } else {
        wr32(m, a1, rd32(m, 0x00027BA4u + (uint32_t)d7w * 4u));
        push_word(m, r, 0x0018u);
        push_long(m, r, 0x00027B7Cu);
        if (sGl_0B562A(m, r) < 0) {
            return -1;
        }
        r->a[7] += 2u;
    }

    r->d[7] = rd32(m, r->a[7]);
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 12u;
    return 0;
}

/* ROM 0x0275A0: update 8 player-option/shield slots at A4+0x10, emit hitboxes and sprites */
static int sGl_0275A0(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d7w;

    r->a[3] = rd32(m, r->a[5] - 0x3CF4u);
    r->a[2] = r->a[5] - 0x34F0u;
    r->a[1] = rd32(m, r->a[5] + 0x6204u) + 0x80u;
    r->a[4] += 0x10u;
    d7w = 7u;
    r->d[7] = d7w;

    do {
        uint16_t d5w;
        uint16_t d4w;
        uint16_t d0w;
        uint8_t d0b;

        d5w = rd16(m, r->a[4]);
        r->d[5] = set_word(r->d[5], d5w);
        if ((int16_t)d5w < 0) {
            goto next_opt;
        }

        r->d[3] = rd32(m, r->a[4] + 0x0Cu);
        d0w = rd16(m, r->a[4] + 4u);
        r->d[0] = set_word(r->d[0], d0w);
        r->d[3] += rd32(m, 0x00027588u + (uint32_t)(int32_t)(int16_t)d0w * 4u);
        wr32(m, r->a[4] + 0x0Cu, r->d[3]);
        r->d[2] = rd32(m, r->a[4] + 8u);
        if ((int32_t)r->d[3] >= 0xB000) {
            wr16(m, r->a[4], 0xFFFFu);
            goto next_opt;
        }

        d5w = (uint16_t)(rd16(m, r->a[4] + 0x1Cu) + rd16(m, 0x000C779Cu));
        r->d[5] = set_word(r->d[5], d5w);
        d4w = (uint16_t)((rd16(m, r->a[4]) + 1u) & 0x0Fu);
        wr16(m, r->a[4], d4w);
        d4w = rd16(m, 0x00027548u + (uint32_t)d4w * 2u);
        r->d[4] = set_word(r->d[4], d4w);

        d0b = rd8(m, r->a[4] + 2u) & 3u;
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;

        if (d0b == 0u) {
            /* 0x027A4E */
            if (!(rd8(m, r->a[4] + 3u) & 1u)) {
                wr8(m, r->a[4] + 3u, rd8(m, r->a[4] + 3u) | 1u);
                push_long(m, r, r->d[2]);
                r->d[0] = rd32(m, r->a[4] + 8u) - 0x800u;
                r->d[1] = rd32(m, r->a[4] + 0x0Cu) - 0xA00u;
                r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 4u));
                if (!(rd8(m, r->a[4] + 2u) & 4u)) {
                    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] | 0x8000u));
                }
                push_long(m, r, 0x00027A86u);
                if (sGl_027AF0(m, r) < 0) {
                    return -1;
                }
                r->d[2] = rd32(m, r->a[7]);
                r->a[7] += 4u;
            }
            if (!(rd8(m, r->a[4] + 3u) & 2u)) {
                wr8(m, r->a[4] + 3u, rd8(m, r->a[4] + 3u) | 2u);
                push_long(m, r, r->d[2]);
                r->d[0] = rd32(m, r->a[4] + 8u) + 0x800u;
                r->d[1] = rd32(m, r->a[4] + 0x0Cu) - 0xA00u;
                r->d[2] = set_word(r->d[2], (uint16_t)(rd16(m, r->a[4] + 4u) + 0x4000u));
                if (!(rd8(m, r->a[4] + 2u) & 8u)) {
                    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] | 0x8000u));
                }
                push_long(m, r, 0x00027AC4u);
                if (sGl_027AF0(m, r) < 0) {
                    return -1;
                }
                r->d[2] = rd32(m, r->a[7]);
                r->a[7] += 4u;
            }
            wr16(m, r->a[4], 0xFFFFu);
            goto next_opt;
        } else if (d0b == 1u) {
            /* 0x0277A2 */
            if (!(rd8(m, r->a[4] + 3u) & 2u)) {
                wr8(m, r->a[4] + 3u, rd8(m, r->a[4] + 3u) | 2u);
                push_long(m, r, r->d[2]);
                r->d[0] = rd32(m, r->a[4] + 8u) + 0x800u;
                r->d[1] = rd32(m, r->a[4] + 0x0Cu) - 0xA00u;
                r->d[2] = set_word(r->d[2], (uint16_t)(rd16(m, r->a[4] + 4u) + 0x4000u));
                if (!(rd8(m, r->a[4] + 2u) & 8u)) {
                    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] | 0x8000u));
                }
                push_long(m, r, 0x000277DEu);
                if (sGl_027AF0(m, r) < 0) {
                    return -1;
                }
                r->d[2] = rd32(m, r->a[7]);
                r->a[7] += 4u;
            }
            if (r->a[3] < r->a[2]) {
                uint32_t d1 = rd32(m, r->a[4] + 0x18u);
                uint32_t d0 = r->d[3] - d1;
                wr32(m, r->a[3], d0);
                r->a[3] += 4u;
                d0 += d1 + d1;
                wr32(m, r->a[3], d0);
                r->a[3] += 4u;
                d1 = rd32(m, r->a[4] + 0x10u);
                d0 = r->d[2] - d1;
                wr32(m, r->a[3], d0);
                r->a[3] += 4u;
                d0 = r->d[2] - rd32(m, r->a[4] + 0x14u);
                wr32(m, r->a[3], d0);
                r->a[3] += 4u;
                wr16(m, r->a[3], 0u);
                r->a[3] += 2u;
                wr16(m, r->a[3], rd16(m, r->a[4] + 6u));
                r->a[3] += 2u;
                r->a[3] += 8u;
                wr32(m, r->a[3], r->a[4] + 2u);
                r->a[3] += 4u;
                r->d[1] = d1;
                r->d[0] = d0;
            }
            if (r->a[0] <= r->a[1]) {
                goto next_opt;
            }
            d0w = rd16(m, r->a[4] + 0x1Eu);
            r->d[0] = set_word(r->d[0], d0w);
            if (d0w == 0u) {
                d5w = (uint16_t)(d5w + d4w);
                r->a[0] -= 8u;
                wr16(m, r->a[0], 0x0010u);
                r->d[2] = (uint32_t)((int32_t)(r->d[2] - rd32(m, r->a[5] - 0x2968u)) >> 8);
                r->d[2] = set_word(r->d[2], (uint16_t)((r->d[2] + 0xFFF0u) & 0x0FFFu));
                r->a[0] -= 2u;
                wr16(m, r->a[0], (uint16_t)r->d[2]);
                r->d[3] = (uint32_t)((int32_t)r->d[3] >> 8);
                r->d[3] = set_word(r->d[3], (uint16_t)((r->d[3] - 8u) & 0x0FFFu));
                r->a[0] -= 2u;
                wr16(m, r->a[0], (uint16_t)r->d[3]);
                r->a[0] -= 2u;
                wr16(m, r->a[0], 0u);
                r->a[0] -= 2u;
                wr16(m, r->a[0], d5w);
                r->d[5] = set_word(r->d[5], d5w);
            } else if (d0w == 2u) {
                d4w = (uint16_t)(d4w * 4u);
                r->d[4] = set_word(r->d[4], d4w);
                d5w = (uint16_t)(d5w + d4w);
                r->a[0] -= 8u;
                wr16(m, r->a[0], 0x7410u);
                r->a[0] -= 8u;
                d5w = (uint16_t)(d5w + 3u);
                wr16(m, r->a[0], d5w);
                r->a[0] -= 8u;
                wr16(m, r->a[0], 0xCC10u);
                r->a[0] -= 8u;
                d5w = (uint16_t)(d5w - 1u);
                wr16(m, r->a[0], d5w);
                r->a[0] -= 8u;
                wr16(m, r->a[0], 0x7C10u);
                r->a[0] -= 8u;
                d5w = (uint16_t)(d5w - 1u);
                wr16(m, r->a[0], d5w);
                r->a[0] -= 8u;
                wr16(m, r->a[0], 0x0810u);
                r->d[2] = (uint32_t)((int32_t)(r->d[2] - rd32(m, r->a[5] - 0x2968u)) >> 8);
                r->d[2] = set_word(r->d[2], (uint16_t)((r->d[2] - 0x20u) & 0x0FFFu));
                r->a[0] -= 2u;
                wr16(m, r->a[0], (uint16_t)r->d[2]);
                r->d[3] = (uint32_t)((int32_t)r->d[3] >> 8);
                r->d[3] = set_word(r->d[3], (uint16_t)((r->d[3] - 0x10u) & 0x0FFFu));
                r->a[0] -= 2u;
                wr16(m, r->a[0], (uint16_t)r->d[3]);
                r->a[0] -= 2u;
                wr16(m, r->a[0], 0u);
                d5w = (uint16_t)(d5w - 1u);
                r->d[5] = set_word(r->d[5], d5w);
                r->a[0] -= 2u;
                wr16(m, r->a[0], d5w);
            } else {
                d4w = (uint16_t)(d4w * 2u);
                r->d[4] = set_word(r->d[4], d4w);
                d5w = (uint16_t)(d5w + d4w);
                r->a[0] -= 8u;
                wr16(m, r->a[0], 0xC410u);
                r->a[0] -= 8u;
                d5w = (uint16_t)(d5w + 1u);
                wr16(m, r->a[0], d5w);
                r->a[0] -= 8u;
                wr16(m, r->a[0], 0x0810u);
                r->d[2] = (uint32_t)((int32_t)(r->d[2] - rd32(m, r->a[5] - 0x2968u)) >> 8);
                r->d[2] = set_word(r->d[2], (uint16_t)((r->d[2] - 0x10u) & 0x0FFFu));
                r->a[0] -= 2u;
                wr16(m, r->a[0], (uint16_t)r->d[2]);
                r->d[3] = (uint32_t)((int32_t)r->d[3] >> 8);
                r->d[3] = set_word(r->d[3], (uint16_t)((r->d[3] - 0x10u) & 0x0FFFu));
                r->a[0] -= 2u;
                wr16(m, r->a[0], (uint16_t)r->d[3]);
                r->a[0] -= 2u;
                wr16(m, r->a[0], 0u);
                d5w = (uint16_t)(d5w - 1u);
                r->d[5] = set_word(r->d[5], d5w);
                r->a[0] -= 2u;
                wr16(m, r->a[0], d5w);
            }
        } else if (d0b == 2u) {
            /* 0x027900 */
            if (!(rd8(m, r->a[4] + 3u) & 1u)) {
                wr8(m, r->a[4] + 3u, rd8(m, r->a[4] + 3u) | 1u);
                push_long(m, r, r->d[2]);
                r->d[0] = rd32(m, r->a[4] + 8u) - 0x800u;
                r->d[1] = rd32(m, r->a[4] + 0x0Cu) - 0xA00u;
                r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 4u));
                if (!(rd8(m, r->a[4] + 2u) & 4u)) {
                    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] | 0x8000u));
                }
                push_long(m, r, 0x00027938u);
                if (sGl_027AF0(m, r) < 0) {
                    return -1;
                }
                r->d[2] = rd32(m, r->a[7]);
                r->a[7] += 4u;
            }
            if (r->a[3] < r->a[2]) {
                uint32_t d1 = rd32(m, r->a[4] + 0x18u);
                uint32_t d0 = r->d[3] - d1;
                wr32(m, r->a[3], d0);
                r->a[3] += 4u;
                d0 += d1 + d1;
                wr32(m, r->a[3], d0);
                r->a[3] += 4u;
                d1 = rd32(m, r->a[4] + 0x10u);
                d0 = r->d[2] + rd32(m, r->a[4] + 0x14u);
                wr32(m, r->a[3], d0);
                r->a[3] += 4u;
                d0 = r->d[2] + d1;
                wr32(m, r->a[3], d0);
                r->a[3] += 4u;
                wr16(m, r->a[3], 0u);
                r->a[3] += 2u;
                wr16(m, r->a[3], rd16(m, r->a[4] + 6u));
                r->a[3] += 2u;
                r->a[3] += 8u;
                wr32(m, r->a[3], r->a[4] + 2u);
                r->a[3] += 4u;
                r->d[1] = d1;
                r->d[0] = d0;
            }
            if (r->a[0] <= r->a[1]) {
                goto next_opt;
            }
            d0w = rd16(m, r->a[4] + 0x1Eu);
            r->d[0] = set_word(r->d[0], d0w);
            if (d0w == 0u) {
                d5w = (uint16_t)(d5w + d4w);
                r->a[0] -= 8u;
                wr16(m, r->a[0], 0x0210u);
                r->d[2] = (uint32_t)((int32_t)(r->d[2] - rd32(m, r->a[5] - 0x2968u)) >> 8);
                r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] & 0x0FFFu));
                r->a[0] -= 2u;
                wr16(m, r->a[0], (uint16_t)r->d[2]);
                r->d[3] = (uint32_t)((int32_t)r->d[3] >> 8);
                r->d[3] = set_word(r->d[3], (uint16_t)((r->d[3] - 8u) & 0x0FFFu));
                r->a[0] -= 2u;
                wr16(m, r->a[0], (uint16_t)r->d[3]);
                r->a[0] -= 2u;
                wr16(m, r->a[0], 0u);
                r->a[0] -= 2u;
                wr16(m, r->a[0], d5w);
                r->d[5] = set_word(r->d[5], d5w);
            } else if (d0w == 2u) {
                d4w = (uint16_t)(d4w * 4u);
                r->d[4] = set_word(r->d[4], d4w);
                d5w = (uint16_t)(d5w + d4w);
                r->a[0] -= 8u;
                wr16(m, r->a[0], 0x7610u);
                r->a[0] -= 8u;
                d5w = (uint16_t)(d5w + 2u);
                wr16(m, r->a[0], d5w);
                r->a[0] -= 8u;
                wr16(m, r->a[0], 0xCE10u);
                r->a[0] -= 8u;
                d5w = (uint16_t)(d5w + 1u);
                wr16(m, r->a[0], d5w);
                r->a[0] -= 8u;
                wr16(m, r->a[0], 0x7E10u);
                r->a[0] -= 8u;
                d5w = (uint16_t)(d5w - 3u);
                wr16(m, r->a[0], d5w);
                r->a[0] -= 8u;
                wr16(m, r->a[0], 0x0A10u);
                r->d[2] = (uint32_t)((int32_t)(r->d[2] - rd32(m, r->a[5] - 0x2968u)) >> 8);
                r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] & 0x0FFFu));
                r->a[0] -= 2u;
                wr16(m, r->a[0], (uint16_t)r->d[2]);
                r->d[3] = (uint32_t)((int32_t)r->d[3] >> 8);
                r->d[3] = set_word(r->d[3], (uint16_t)((r->d[3] - 0x10u) & 0x0FFFu));
                r->a[0] -= 2u;
                wr16(m, r->a[0], (uint16_t)r->d[3]);
                r->a[0] -= 2u;
                wr16(m, r->a[0], 0u);
                d5w = (uint16_t)(d5w + 1u);
                r->d[5] = set_word(r->d[5], d5w);
                r->a[0] -= 2u;
                wr16(m, r->a[0], d5w);
            } else {
                d4w = (uint16_t)(d4w * 2u);
                r->d[4] = set_word(r->d[4], d4w);
                d5w = (uint16_t)(d5w + d4w);
                r->a[0] -= 8u;
                wr16(m, r->a[0], 0xC610u);
                r->a[0] -= 8u;
                d5w = (uint16_t)(d5w + 1u);
                wr16(m, r->a[0], d5w);
                r->a[0] -= 8u;
                wr16(m, r->a[0], 0x0A10u);
                r->d[2] = (uint32_t)((int32_t)(r->d[2] - rd32(m, r->a[5] - 0x2968u)) >> 8);
                r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] & 0x0FFFu));
                r->a[0] -= 2u;
                wr16(m, r->a[0], (uint16_t)r->d[2]);
                r->d[3] = (uint32_t)((int32_t)r->d[3] >> 8);
                r->d[3] = set_word(r->d[3], (uint16_t)((r->d[3] - 0x10u) & 0x0FFFu));
                r->a[0] -= 2u;
                wr16(m, r->a[0], (uint16_t)r->d[3]);
                r->a[0] -= 2u;
                wr16(m, r->a[0], 0u);
                d5w = (uint16_t)(d5w - 1u);
                r->d[5] = set_word(r->d[5], d5w);
                r->a[0] -= 2u;
                wr16(m, r->a[0], d5w);
            }
        } else {
            /* d0b == 3u: 0x02762C */
            if (r->a[3] < r->a[2]) {
                uint32_t d1 = rd32(m, r->a[4] + 0x18u);
                uint32_t d0 = r->d[3] - d1;
                wr32(m, r->a[3], d0);
                r->a[3] += 4u;
                d0 += d1 + d1;
                wr32(m, r->a[3], d0);
                r->a[3] += 4u;
                d1 = rd32(m, r->a[4] + 0x10u);
                d0 = r->d[2] - d1;
                wr32(m, r->a[3], d0);
                r->a[3] += 4u;
                d0 += d1 + d1;
                wr32(m, r->a[3], d0);
                r->a[3] += 4u;
                wr16(m, r->a[3], 1u);
                r->a[3] += 2u;
                wr16(m, r->a[3], rd16(m, r->a[4] + 6u));
                r->a[3] += 2u;
                d1 = rd32(m, r->a[4] + 0x14u);
                d0 = r->d[2] - d1;
                wr32(m, r->a[3], d0);
                r->a[3] += 4u;
                d0 += d1 + d1;
                wr32(m, r->a[3], d0);
                r->a[3] += 4u;
                wr32(m, r->a[3], r->a[4] + 2u);
                r->a[3] += 4u;
                r->d[1] = d1;
                r->d[0] = d0;
            }
            if (r->a[0] <= r->a[1]) {
                goto next_opt;
            }
            d0w = rd16(m, r->a[4] + 0x1Eu);
            r->d[0] = set_word(r->d[0], d0w);
            if (d0w == 0u) {
                d5w = (uint16_t)(d5w + d4w);
                r->a[0] -= 8u;
                wr16(m, r->a[0], 0x7610u);
                r->a[0] -= 8u;
                wr16(m, r->a[0], d5w);
                r->a[0] -= 8u;
                wr16(m, r->a[0], 0x0810u);
                r->d[2] = (uint32_t)((int32_t)(r->d[2] - rd32(m, r->a[5] - 0x2968u)) >> 8);
                r->d[2] = set_word(r->d[2], (uint16_t)((r->d[2] + 0xFFF0u) & 0x0FFFu));
                r->a[0] -= 2u;
                wr16(m, r->a[0], (uint16_t)r->d[2]);
                r->d[3] = (uint32_t)((int32_t)r->d[3] >> 8);
                r->d[3] = set_word(r->d[3], (uint16_t)((r->d[3] - 8u) & 0x0FFFu));
                r->a[0] -= 2u;
                wr16(m, r->a[0], (uint16_t)r->d[3]);
                r->a[0] -= 2u;
                wr16(m, r->a[0], 0u);
                r->a[0] -= 2u;
                wr16(m, r->a[0], d5w);
                r->d[5] = set_word(r->d[5], d5w);
            } else if (d0w == 2u) {
                d4w = (uint16_t)(d4w * 4u);
                r->d[4] = set_word(r->d[4], d4w);
                d5w = (uint16_t)(d5w + d4w);
                r->a[0] -= 8u;
                wr16(m, r->a[0], 0x7610u);
                r->a[0] -= 8u;
                d5w = (uint16_t)(d5w + 2u);
                wr16(m, r->a[0], d5w);
                r->a[0] -= 8u;
                wr16(m, r->a[0], 0x7E10u);
                r->a[0] -= 8u;
                d5w = (uint16_t)(d5w + 1u);
                wr16(m, r->a[0], d5w);
                r->a[0] -= 8u;
                wr16(m, r->a[0], 0x7C10u);
                r->a[0] -= 8u;
                wr16(m, r->a[0], d5w);
                r->a[0] -= 8u;
                wr16(m, r->a[0], 0xCC10u);
                r->a[0] -= 8u;
                d5w = (uint16_t)(d5w - 1u);
                wr16(m, r->a[0], d5w);
                r->a[0] -= 8u;
                wr16(m, r->a[0], 0x7E10u);
                r->a[0] -= 8u;
                d5w = (uint16_t)(d5w - 2u);
                wr16(m, r->a[0], d5w);
                r->a[0] -= 8u;
                wr16(m, r->a[0], 0x7E10u);
                r->a[0] -= 8u;
                d5w = (uint16_t)(d5w + 1u);
                wr16(m, r->a[0], d5w);
                r->a[0] -= 8u;
                wr16(m, r->a[0], 0x7C10u);
                r->a[0] -= 8u;
                wr16(m, r->a[0], d5w);
                r->a[0] -= 8u;
                wr16(m, r->a[0], 0x0810u);
                r->d[2] = (uint32_t)((int32_t)(r->d[2] - rd32(m, r->a[5] - 0x2968u)) >> 8);
                r->d[2] = set_word(r->d[2], (uint16_t)((r->d[2] - 0x20u) & 0x0FFFu));
                r->a[0] -= 2u;
                wr16(m, r->a[0], (uint16_t)r->d[2]);
                r->d[3] = (uint32_t)((int32_t)r->d[3] >> 8);
                r->d[3] = set_word(r->d[3], (uint16_t)((r->d[3] - 0x10u) & 0x0FFFu));
                r->a[0] -= 2u;
                wr16(m, r->a[0], (uint16_t)r->d[3]);
                r->a[0] -= 2u;
                wr16(m, r->a[0], 0u);
                d5w = (uint16_t)(d5w - 1u);
                r->d[5] = set_word(r->d[5], d5w);
                r->a[0] -= 2u;
                wr16(m, r->a[0], d5w);
            } else {
                d4w = (uint16_t)(d4w * 2u);
                r->d[4] = set_word(r->d[4], d4w);
                d5w = (uint16_t)(d5w + d4w);
                r->a[0] -= 8u;
                wr16(m, r->a[0], 0x7610u);
                r->a[0] -= 8u;
                d5w = (uint16_t)(d5w + 1u);
                wr16(m, r->a[0], d5w);
                r->a[0] -= 8u;
                wr16(m, r->a[0], 0xCC10u);
                r->a[0] -= 8u;
                wr16(m, r->a[0], d5w);
                r->a[0] -= 8u;
                wr16(m, r->a[0], 0x7E10u);
                r->a[0] -= 8u;
                d5w = (uint16_t)(d5w - 1u);
                wr16(m, r->a[0], d5w);
                r->a[0] -= 8u;
                wr16(m, r->a[0], 0x0810u);
                r->d[2] = (uint32_t)((int32_t)(r->d[2] - rd32(m, r->a[5] - 0x2968u)) >> 8);
                r->d[2] = set_word(r->d[2], (uint16_t)((r->d[2] - 0x10u) & 0x0FFFu));
                r->a[0] -= 2u;
                wr16(m, r->a[0], (uint16_t)r->d[2]);
                r->d[3] = (uint32_t)((int32_t)r->d[3] >> 8);
                r->d[3] = set_word(r->d[3], (uint16_t)((r->d[3] - 0x10u) & 0x0FFFu));
                r->a[0] -= 2u;
                wr16(m, r->a[0], (uint16_t)r->d[3]);
                r->a[0] -= 2u;
                wr16(m, r->a[0], 0u);
                r->a[0] -= 2u;
                wr16(m, r->a[0], d5w);
                r->d[5] = set_word(r->d[5], d5w);
            }
        }

    next_opt:
        r->a[4] += 0x20u;
        d7w = (uint16_t)(d7w - 1u);
        r->d[7] = set_word(r->d[7], d7w);
    } while (d7w != 0xFFFFu);

    wr32(m, r->a[5] - 0x3CF4u, r->a[3]);
    r->a[7] += 4u;
    return 0;
}

static int sGl_032542(const f3mem_t *m, f3regs_t *r)
{
    int16_t off;
    uint32_t d1;
    uint32_t d6;
    uint32_t d0;
    uint16_t sel;

    /* 0x032542 adda.w $2a0c(pc,d6.w*2),a1 -> 0x034F50 + d6.w*2 */
    off = (int16_t)rd16(m, 0x00034F50u + (uint32_t)(int32_t)(int16_t)r->d[6] * 2u);
    r->a[1] += (uint32_t)(int32_t)off;

    /* 0x03254A..0x032576 */
    d1 = (uint32_t)(int16_t)((int16_t)(int8_t)rd8(m, r->a[1]++) << 3);
    d1 = set_word(d1, (uint16_t)(d1 + r->d[3]));
    d1 = (d1 >> 16) | (d1 << 16);
    d1 = set_word(d1, (uint16_t)((int16_t)(int8_t)rd8(m, r->a[1]++) << 3));
    d1 = set_word(d1, (uint16_t)(d1 + r->d[2]));
    r->d[1] = d1 & 0x0FFF0FFFu;

    d6 = rd32(m, r->a[1]);
    d0 = d6;
    r->d[6] = d6 & 0x00FFFFFFu;
    r->a[4] = r->d[6];
    d0 = (d0 << 4) | (d0 >> 28);
    sel = (uint16_t)(d0 & 0x0Cu);
    r->d[0] = set_word(r->d[0], sel);
    r->d[4] = 0u;
    if (sel == 0u) {
        return sGl_032758(m, r);
    }
    return -1;
}

/* ROM 0x027BE8: update 16 explosion/effect slots at A4 and emit sprites via 0x032542 */
static int sGl_027BE8(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d6w;
    uint16_t cnt;

    /* 0x027BE8 lea.l (a4),a3 ; move.w #$10,d5 ; move.w #$f,-(a7) */
    r->a[3] = r->a[4];
    r->d[5] = set_word(r->d[5], 0x0010u);
    push_word(m, r, 0x000Fu);

    for (;;) {
        d6w = rd16(m, r->a[3]);
        r->d[6] = set_word(r->d[6], d6w);
        if ((int16_t)d6w >= 0) {
            d6w = (uint16_t)(d6w - 1u);
            r->d[6] = set_word(r->d[6], d6w);
            wr16(m, r->a[3], d6w);
            if ((int16_t)d6w >= 0) {
                uint32_t d3;
                uint32_t d2;

                if (rd32(m, r->a[3] + 0x0Cu) >= 0x000C0440u) {
                    d3 = rd32(m, r->a[3] + 8u) + 0x200u;
                } else {
                    d3 = rd32(m, r->a[3] + 8u) + rd32(m, r->a[5] - 0x30C0u);
                }
                wr32(m, r->a[3] + 8u, d3);
                r->d[3] = (uint32_t)((int32_t)d3 >> 8);

                d2 = rd32(m, r->a[3] + 4u) - rd32(m, r->a[5] - 0x2968u);
                r->d[2] = (uint32_t)((int32_t)d2 >> 8);
                r->a[1] = rd32(m, r->a[3] + 0x0Cu);
                d6w = rd16(m, 0x00027C68u + (uint32_t)(int32_t)(int16_t)d6w * 2u);
                d6w = (uint16_t)(d6w + rd16(m, r->a[3] + 2u));
                r->d[6] = set_word(r->d[6], d6w);

                push_long(m, r, 0x00027C5Cu);
                if (sGl_032542(m, r) < 0) {
                    return -1;
                }
            }
        }
        r->a[3] += 0x10u;
        cnt = (uint16_t)(rd16(m, r->a[7]) - 1u);
        wr16(m, r->a[7], cnt);
        if ((int16_t)cnt < 0) {
            break;
        }
    }

    r->a[7] += 2u;
    r->a[7] += 4u;
    return 0;
}

static int sGl_032446(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d1;
    uint32_t d6;
    uint32_t d0;
    uint16_t sel;

    /* 0x032446..0x032474 */
    d1 = (uint32_t)(int16_t)((int16_t)(int8_t)rd8(m, r->a[1]++) << 3);
    d1 = set_word(d1, (uint16_t)(d1 + r->d[3]));
    d1 = (d1 >> 16) | (d1 << 16);
    d1 = set_word(d1, (uint16_t)((int16_t)(int8_t)rd8(m, r->a[1]++) << 3));
    d1 = set_word(d1, (uint16_t)(d1 + r->d[2]));
    r->d[1] = d1 & 0x0FFF0FFFu;

    d6 = rd32(m, r->a[1] + (uint32_t)(int32_t)(int16_t)r->d[6] * 4u);
    d0 = d6;
    r->d[6] = d6 & 0x00FFFFFFu;
    r->a[4] = r->d[6];
    d0 = (d0 << 4) | (d0 >> 28);
    sel = (uint16_t)(d0 & 0x0Cu);
    r->d[0] = set_word(r->d[0], sel);
    r->d[4] = 0u;
    /* 0x032474 jmp ([$32748,pc,d0.w]) */
    if (sel == 0u) {
        return sGl_032758(m, r);
    }
    return -1;
}

static int sGl_03247C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0;
    uint32_t d1;
    uint32_t d6;
    uint16_t sel;
    int16_t idx;

    /* 0x03247C..0x0324D4 */
    d0 = (uint8_t)r->d[4];
    r->d[4] = set_word(r->d[4], (uint16_t)((r->d[4] << 8) | d0));
    d0 = set_word(d0, (uint16_t)(d0 << 6));
    r->a[2] = 0x00035050u + (uint32_t)(int32_t)(int16_t)d0;

    idx = (int16_t)(int8_t)rd8(m, r->a[1]++);
    if (idx >= 0) {
        d1 = set_word(r->d[1], rd16(m, r->a[2] + (uint32_t)idx * 2u));
    } else {
        idx = (int16_t)(-idx);
        d1 = set_word(r->d[1], (uint16_t)(-rd16(m, r->a[2] + (uint32_t)idx * 2u)));
    }
    d1 = set_word(d1, (uint16_t)(d1 + r->d[3]));
    d1 = (d1 >> 16) | (d1 << 16);

    idx = (int16_t)(int8_t)rd8(m, r->a[1]++);
    if (idx >= 0) {
        d1 = set_word(d1, rd16(m, r->a[2] + (uint32_t)idx * 2u));
    } else {
        idx = (int16_t)(-idx);
        d1 = set_word(d1, (uint16_t)(-rd16(m, r->a[2] + (uint32_t)idx * 2u)));
    }
    d1 = set_word(d1, (uint16_t)(d1 + r->d[2]));
    r->d[1] = d1 & 0x0FFF0FFFu;

    d6 = rd32(m, r->a[1] + (uint32_t)(int32_t)(int16_t)r->d[6] * 4u);
    d0 = d6;
    r->d[6] = d6 & 0x00FFFFFFu;
    r->a[4] = r->d[6];
    d0 = (d0 << 4) | (d0 >> 28);
    sel = (uint16_t)(d0 & 0x0Cu);
    r->d[0] = set_word(r->d[0], sel);
    /* 0x0324D4 jmp ([$32748,pc,d0.w]) */
    if (sel == 0u) {
        return sGl_032758(m, r);
    }
    return -1;
}

int Gl_0291D6(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;

    /* 0x0291D6 move.w (a6)+,d0 ; bmi.b $2920a */
    d0w = rd16(m, r->a[6]);
    r->a[6] += 2u;
    r->d[0] = set_word(r->d[0], d0w);
    if ((int16_t)d0w < 0) {
        r->a[7] += 4u;
        return 0;
    }

    push_word(m, r, d0w);

    for (;;) {
        uint16_t tag;
        uint16_t cnt;

        tag = rd16(m, r->a[6]);
        r->a[6] += 2u;
        if ((int16_t)tag < 0) {
            uint32_t target;

            r->a[4] = rd32(m, r->a[6] + 4u);
            r->a[6] += 0x12u;
            push_long(m, r, 0x00029204u);
            target = rd32(m, r->a[6] - 8u);
            if (target == 0x00028A78u) {
                if (sGl_028A78(m, r) < 0) {
                    return -1;
                }
            } else if (target == 0x0003C9C8u) {
                if (sGl_03C9C8(m, r) < 0) {
                    return -1;
                }
            } else if (target == 0x000275A0u) {
                if (sGl_0275A0(m, r) < 0) {
                    return -1;
                }
            } else if (target == 0x00027BE8u) {
                if (sGl_027BE8(m, r) < 0) {
                    return -1;
                }
            } else {
                /* 0x0291EE indirect target (no capture reaches it yet, not counted) */
                return -1;
            }
        } else {
            r->d[4] = set_word(r->d[4], rd16(m, r->a[6]));
            r->a[6] += 2u;
            r->d[5] = set_word(r->d[5], rd16(m, r->a[6]));
            r->a[6] += 2u;
            r->d[2] = set_word(r->d[2], rd16(m, r->a[6]));
            r->a[6] += 2u;
            r->d[3] = set_word(r->d[3], rd16(m, r->a[6]));
            r->a[6] += 2u;
            r->d[6] = set_word(r->d[6], rd16(m, r->a[6]));
            r->a[6] += 2u;
            r->a[1] = rd32(m, r->a[6]);
            r->a[6] += 4u;
            r->a[2] = rd32(m, r->a[6]);
            r->a[6] += 4u;
            push_long(m, r, 0x00029204u);
            if (r->a[2] == 0x00032446u) {
                if (sGl_032446(m, r) < 0) {
                    return -1;
                }
            } else if (r->a[2] == 0x0003247Cu) {
                if (sGl_03247C(m, r) < 0) {
                    return -1;
                }
            } else {
                /* 0x029202 indirect target (no capture reaches it yet, not counted) */
                return -1;
            }
        }

        cnt = (uint16_t)(rd16(m, r->a[7]) - 1u);
        wr16(m, r->a[7], cnt);
        if ((int16_t)cnt < 0) {
            break;
        }
    }

    r->a[7] += 2u;
    r->a[7] += 4u;
    return 0;
}
