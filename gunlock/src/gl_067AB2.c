/* ROM 0x067AB2: emit sprites for segmented enemy head (via 03247C) and up to 14 trailing body segments at A4+0xA0..0x17F below A0. */
#include "gl_auto.h"

static uint32_t divs_w_067ab2(uint32_t dividend, uint16_t divisor)
{
    int16_t q = (int16_t)((int32_t)dividend / (int16_t)divisor);
    int16_t rem = (int16_t)((int32_t)dividend % (int16_t)divisor);
    return ((uint32_t)(uint16_t)rem << 16) | (uint16_t)q;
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
        /* 0x032854..0x032876 */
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

/* ROM 0x03247C: project and dispatch sprite strip from descriptor at (A1, D6.w*4). */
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
    r->d[0] = set_word(d0, sel);
    /* 0x0324D4 jmp ([$32748,pc,d0.w]) */
    if (sel == 0u) {
        return sGl_032758(m, r);
    }
    return -1;
}

int Gl_067AB2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t a1;
    uint32_t a2;
    uint32_t a3;
    uint16_t d0w;
    uint16_t d1w;
    uint32_t d4, d5, d6;

    /* 0x067AB2 movea.l $6204(a5), a1 ; 0x067AB6 cmpa.l a1, a0 ; 0x067AB8 ble.w $67bca */
    a1 = rd32(m, a5 + 0x6204u);
    if ((int32_t)a0 <= (int32_t)a1) {
        r->a[1] = a1;
        r->a[7] += 4u;
        return 0;
    }

    /* 0x067ABC lea.l $90(a4), a3 ; 0x067AC0 adda.w #$10, a3 ; 0x067AC4 tst.w (a3) ; 0x067AC6 beq.b $67ac0 */
    a3 = a4 + 0x90u;
    do {
        a3 += 0x10u;
    } while (rd16(m, a3) == 0u);

    /* 0x067AC8 move.w $2(a3), $66(a4) */
    wr16(m, a4 + 0x66u, rd16(m, a3 + 2u));

    /* 0x067ACE tst.w $82(a4) ; 0x067AD2 beq.b $67ae6 */
    if (rd16(m, a4 + 0x82u) != 0u) {
        /* 0x067AD4 move.w #$0, $66(a4) ; 0x067ADA tst.l $94(a4) ; 0x067ADE bpl.b $67ae6 */
        wr16(m, a4 + 0x66u, 0u);
        if ((int32_t)rd32(m, a4 + 0x94u) < 0) {
            /* 0x067AE0 move.w #$8000, $66(a4) */
            wr16(m, a4 + 0x66u, 0x8000u);
        }
    }

    /* 0x067AE6 move.l a4, -(a7) */
    push_long(m, r, a4);
    /* 0x067AE8 lea.l $90(a4), a2 */
    a2 = a4 + 0x90u;
    /* 0x067AEC..0x067B00 */
    r->d[2] = (uint32_t)((int32_t)rd32(m, a4 + 0x70u) >> 8);
    r->d[3] = (uint32_t)((int32_t)rd32(m, a4 + 0x74u) >> 8);
    d4 = (uint32_t)((int32_t)rd32(m, a2 + 0xCu) >> 16);
    d4 = set_word(d4, (uint16_t)(d4 + 0x100u));
    /* 0x067B04 sub.l -$2968(a5), d2 ; 0x067B08 divs.w d4, d2 ; 0x067B0A divs.w d4, d3 */
    r->d[2] -= rd32(m, a5 - 0x2968u);
    r->d[2] = divs_w_067ab2(r->d[2], (uint16_t)d4);
    r->d[3] = divs_w_067ab2(r->d[3], (uint16_t)d4);
    /* 0x067B0C lea.l $2ee74.l, a3 ; 0x067B12 move.b (a3, d4.w), d4 */
    a3 = 0x0002EE74u;
    d4 = (d4 & 0xFFFFFF00u) | rd8(m, a3 + (uint32_t)(int32_t)(int16_t)d4);
    /* 0x067B16 move.w #$18, d5 ; 0x067B1A moveq #0, d6 ; 0x067B1C move.b $66(a4), d6 */
    d5 = set_word(r->d[5], 0x0018u);
    d6 = (uint8_t)((uint8_t)(rd8(m, a4 + 0x66u) + 8u) >> 4);
    /* 0x067B24 lea.l $c35ce.l, a1 ; 0x067B2A jsr $3247c.l */
    r->d[4] = d4;
    r->d[5] = d5;
    r->d[6] = d6;
    r->a[1] = 0x000C35CEu;
    r->a[2] = a2;
    r->a[3] = a3;
    push_long(m, r, 0x067B30u);
    if (sGl_03247C(m, r) < 0) return -1;

    /* 0x067B30 movea.l (a7)+, a4 */
    a4 = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[4] = a4;
    a0 = r->a[0];

    /* 0x067B32 movea.l $6204(a5), a1 ; 0x067B36 cmpa.l a1, a0 ; 0x067B38 ble.w $67bca */
    a1 = rd32(m, a5 + 0x6204u);
    if ((int32_t)a0 <= (int32_t)a1) {
        r->a[1] = a1;
        r->a[7] += 4u;
        return 0;
    }

    /* 0x067B3C lea.l $a0(a4), a3 ; 0x067B40 move.w #$d, d0 ; 0x067B44 move.w #$10, d1 */
    a3 = a4 + 0xA0u;
    d0w = 0x000Du;
    d1w = 0x0010u;

    do {
        /* 0x067B48 tst.w (a3) ; 0x067B4A beq.w $67bc4 */
        if (rd16(m, a3) != 0u) {
            uint8_t ang = rd8(m, a3 + 2u);
            uint16_t idx4, idx3;
            uint32_t d3;

            /* 0x067B4E subq.w #$8, a0 */
            a0 -= 8u;
            /* 0x067B50..0x067B62 */
            idx4 = (uint16_t)(((uint8_t)(ang + 4u) >> 2) & 0x3Eu);
            a2 = 0x00067BCCu;
            wr16(m, a0, rd16(m, a2 + idx4));

            /* 0x067B66..0x067B84 */
            d4 = (uint32_t)((int32_t)rd32(m, a3 + 4u) >> 8);
            d5 = (uint32_t)((int32_t)rd32(m, a3 + 8u) >> 8);
            d6 = (uint32_t)((int32_t)rd32(m, a3 + 0xCu) >> 16);
            d6 = set_word(d6, (uint16_t)(d6 + 0x100u));
            d4 -= rd32(m, a5 - 0x2968u);
            d4 = divs_w_067ab2(d4, (uint16_t)d6);
            d5 = divs_w_067ab2(d5, (uint16_t)d6);
            d6 = 0u;
            d4 -= 8u;
            d5 -= 8u;

            /* 0x067B86..0x067BA2 */
            idx3 = (uint16_t)(((uint8_t)(ang + 4u) >> 1) & 0x7Cu);
            d3 = (r->d[3] & 0xFFFF0000u) | idx3;
            a2 = 0x00067C4Cu;
            d4 = set_word(d4, (uint16_t)((d4 + rd16(m, a2 + idx3)) & 0x0FFFu));
            d5 = set_word(d5, (uint16_t)((d5 + rd16(m, a2 + idx3 + 2u)) & 0x0FFFu));

            /* 0x067BA6..0x067BAA */
            a0 -= 2u; wr16(m, a0, (uint16_t)d4);
            a0 -= 2u; wr16(m, a0, (uint16_t)d5);
            a0 -= 2u; wr16(m, a0, (uint16_t)d6);

            /* 0x067BAC..0x067BB8 */
            idx4 = (uint16_t)(((uint8_t)(ang + 4u) >> 1) & 0x3Cu);
            d4 = (d4 & 0xFFFF0000u) | idx4;
            a0 -= 2u;
            wr16(m, a0, rd16(m, rd32(m, 0x00067C0Cu + idx4) + 2u));

            r->d[3] = d3;
            r->d[4] = d4;
            r->d[5] = d5;
            r->d[6] = d6;

            /* 0x067BC0 cmpa.l a1, a0 ; 0x067BC2 ble.b $67bca */
            if ((int32_t)a0 <= (int32_t)a1) {
                break;
            }
        }
        /* 0x067BC4 adda.w d1, a3 ; 0x067BC6 dbra d0, $67b48 */
        a3 += d1w;
        d0w = (uint16_t)(d0w - 1u);
    } while (d0w != 0xFFFFu);

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = a3;
    /* 0x067BCA rts */
    r->a[7] += 4u;
    return 0;
}
