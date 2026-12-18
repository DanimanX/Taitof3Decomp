/* ROM 0x003F5A: compute sprite anchor position with scaling/flipping, then emit sprite block via 0x002F52. */
#include "kk_auto.h"

/* Emit one sprite tile word (with optional RLE state) into sprite slot a0. */
static void spr_emit_tile(const f3mem_t *m, uint32_t a0, uint32_t *a1p,
                          uint32_t a2, uint32_t *d0p, uint32_t *d5p, int use_rle)
{
    uint32_t d0 = *d0p;
    uint32_t d5 = *d5p;

    if (use_rle) {
        if ((uint16_t)d5 != 0u) {
            if ((int16_t)(uint16_t)d5 < 0)
                d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + 1u);
            d5 = (d5 << 16) | (d5 >> 16);
            d5 = (d5 & 0xFFFF0000u) | (uint16_t)((uint16_t)d5 - 1u);
            if ((uint16_t)d5 == 0u)
                d5 = 0u;
            d5 = (d5 << 16) | (d5 >> 16);
        } else {
            uint16_t w = rd16(m, *a1p);
            *a1p += 2u;
            d0 = (d0 & 0xFFFF0000u) | w;
            if ((int16_t)w < 0) {
                if (w >= 0xF000u) {
                    d5 = 0xFFFFFFFFu;
                    d5 = (d5 << 16) | (d5 >> 16);
                    d5 = (d5 & 0xFFFF0000u) | (w & 0x0FFFu);
                    d5 = (d5 << 16) | (d5 >> 16);
                    d0 = (d0 & 0xFFFF0000u) | rd16(m, *a1p);
                    *a1p += 2u;
                } else if (w >= 0xE000u) {
                    d5 = 1u;
                    d5 = (d5 << 16) | (d5 >> 16);
                    d5 = (d5 & 0xFFFF0000u) | (w & 0x0FFFu);
                    d5 = (d5 << 16) | (d5 >> 16);
                    d0 = (d0 & 0xFFFF0000u) | rd16(m, *a1p);
                    *a1p += 2u;
                }
            }
        }
    } else {
        d0 = (d0 & 0xFFFF0000u) | rd16(m, *a1p);
    }

    if ((uint16_t)d0 != 0u) {
        uint32_t tile = a2 + (d0 & 0x0000FFFFu);
        wr16(m, a0, (uint16_t)tile);
        wr16(m, a0 + 0x0Au, (uint16_t)((tile >> 16) & 3u));
        d0 &= 0x0000FFFFu;
    } else {
        wr16(m, a0, 0u);
    }

    *d0p = d0;
    *d5p = d5;
}

/* ROM 0x002F52: unpack sprite metasprite stream at A1 into sprite RAM at A0. */
static int Kk_002F52_tail(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[0], a1 = r->a[1], a2;
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d4 = r->d[4], d5 = r->d[5], d6 = r->d[6], d7 = r->d[7];
    uint16_t w;

    /* 0x002F52 movem.l a2-a3, -(a7) */
    r->a[7] = sp - 8u;
    wr32(m, r->a[7] + 0u, r->a[2]);
    wr32(m, r->a[7] + 4u, r->a[3]);

    d2 = (d2 & 0xFFFF0000u) | ((uint16_t)d2 & 0x0FFFu); /* 0x002F56 */
    d3 = (d3 & 0xFFFF0000u) | ((uint16_t)d3 & 0x0FFFu); /* 0x002F5A */
    d4 = (d4 & 0xFFFF0000u) | ((uint16_t)d4 & 0x03FFu); /* 0x002F5E */
    d0 = (d0 & 0xFFFF0000u) | (((uint16_t)d4) >> 8);    /* 0x002F62..0x002F64 */

    switch ((uint16_t)d0) {
    case 0:                                        /* 0x002F78 (unflipped) */
        wr16(m, a0 + 4u, (uint16_t)d2);            /* 0x002F78 movem.w d2-d3, $4(a0) */
        wr16(m, a0 + 6u, (uint16_t)d3);
        wr16(m, a0 + 2u, (uint16_t)d5);            /* 0x002F7E move.w d5, $2(a0) */
        d5 = 0u;
        d2 = 0u;
        d3 = 0u;
        d2 = rd8(m, a1);                           /* 0x002F88 move.b (a1)+, d2 */
        a1 += 1u;
        if (d2 == 0u) {                            /* 0x002F8A beq.w $3112 */
            d3 = rd8(m, a1);                       /* 0x003112 move.b (a1)+, d3 */
            a1 += 1u;
            if (d3 == 0u) {                        /* 0x003114 beq.b $30de */
                a2 = rd32(m, a1);
                a1 += 4u;
                spr_emit_tile(m, a0, &a1, a2, &d0, &d5, 0);
                wr16(m, a0 + 8u, (uint16_t)d4);
                a0 += 0x10u;
                break;
            }
            a2 = rd32(m, a1);
            a1 += 4u;
            d4 |= 0x0800u;
            wr16(m, a0 + 8u, (uint16_t)d4);
            d4 = (d4 & 0xFFFF0000u) | 0x7C00u;
            spr_emit_tile(m, a0, &a1, a2, &d0, &d5, 1);
            a0 += 0x10u;
            for (;;) {
                w = (uint16_t)((uint16_t)d3 - 1u);
                d3 = (d3 & 0xFFFF0000u) | w;
                if (w == 0xFFFFu)
                    break;
                spr_emit_tile(m, a0, &a1, a2, &d0, &d5, 1);
                wr16(m, a0 + 8u, (uint16_t)d4);
                a0 += 0x10u;
            }
            wr16(m, a0 - 8u, 0x7400u);
            break;
        }
        d3 = rd8(m, a1);                           /* 0x002F8E move.b (a1)+, d3 */
        a1 += 1u;
        if (d3 == 0u) {                            /* 0x002F90 beq.w $31ee */
            a2 = rd32(m, a1);
            a1 += 4u;
            d4 |= 0x0800u;
            wr16(m, a0 + 8u, (uint16_t)d4);
            d4 = (d4 & 0xFFFF0000u) | 0xCC00u;
            spr_emit_tile(m, a0, &a1, a2, &d0, &d5, 1);
            a0 += 0x10u;
            for (;;) {
                w = (uint16_t)((uint16_t)d2 - 1u);
                d2 = (d2 & 0xFFFF0000u) | w;
                if (w == 0xFFFFu)
                    break;
                spr_emit_tile(m, a0, &a1, a2, &d0, &d5, 1);
                wr16(m, a0 + 8u, (uint16_t)d4);
                a0 += 0x10u;
            }
            wr16(m, a0 - 8u, 0xC400u);
            break;
        }
        a2 = rd32(m, a1);
        a1 += 4u;
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)d3;
        d3 = (d3 << 16) | (uint16_t)d1;
        d4 |= 0x0800u;
        wr16(m, a0 + 8u, (uint16_t)d4);
        d4 = (d4 & 0xFFFF0000u) | 0x7C00u;
        spr_emit_tile(m, a0, &a1, a2, &d0, &d5, 1);
        a0 += 0x10u;
        goto L_case0_join;
        for (;;) {
            spr_emit_tile(m, a0, &a1, a2, &d0, &d5, 1);
            wr16(m, a0 + 8u, 0xCC00u);
            d1 = (d3 << 16) | (d3 >> 16);
            d3 = (d3 & 0xFFFF0000u) | (uint16_t)d1;
            a0 += 0x10u;
L_case0_join:
            for (;;) {
                w = (uint16_t)((uint16_t)d3 - 1u);
                d3 = (d3 & 0xFFFF0000u) | w;
                if (w == 0xFFFFu)
                    break;
                spr_emit_tile(m, a0, &a1, a2, &d0, &d5, 1);
                wr16(m, a0 + 8u, (uint16_t)d4);
                a0 += 0x10u;
            }
            w = (uint16_t)((uint16_t)d2 - 1u);
            d2 = (d2 & 0xFFFF0000u) | w;
            if (w == 0xFFFFu)
                break;
        }
        wr16(m, a0 - 8u, 0x7400u);
        break;

    case 1:                                        /* 0x0032C6 (X-flipped) */
        d7 = ((uint32_t)(uint16_t)d3 << 16) | (uint16_t)d2;
        d2 = 0u;
        d3 = 0u;
        d2 = rd8(m, a1);
        a1 += 1u;
        if (d2 == 0u) {                            /* 0x003438 */
            d3 = rd8(m, a1);
            a1 += 1u;
            if (d3 == 0u) {                        /* 0x0033FA */
                a2 = rd32(m, a1);
                a1 += 4u;
                wr16(m, a0 + 2u, (uint16_t)d5);
                d7 = (d7 << 16) | (d7 >> 16);
                wr32(m, a0 + 4u, d7);
                spr_emit_tile(m, a0, &a1, a2, &d0, &d5, 0);
                wr16(m, a0 + 8u, (uint16_t)d4);
                a0 += 0x10u;
                break;
            }
            a2 = rd32(m, a1);
            a1 += 4u;
            wr16(m, a0 + 2u, (uint16_t)d5);
            d7 = (d7 << 16) | (d7 >> 16);
            wr32(m, a0 + 4u, d7);
            d5 = 0u;
            d4 |= 0x0900u;
            wr16(m, a0 + 8u, (uint16_t)d4);
            d4 = (d4 & 0xFFFF0000u) | 0x7D00u;
            spr_emit_tile(m, a0, &a1, a2, &d0, &d5, 1);
            a0 += 0x10u;
            for (;;) {
                w = (uint16_t)((uint16_t)d3 - 1u);
                d3 = (d3 & 0xFFFF0000u) | w;
                if (w == 0xFFFFu)
                    break;
                spr_emit_tile(m, a0, &a1, a2, &d0, &d5, 1);
                wr16(m, a0 + 8u, (uint16_t)d4);
                a0 += 0x10u;
            }
            wr16(m, a0 - 8u, 0x7500u);
            break;
        }
        d3 = rd8(m, a1);
        a1 += 1u;
        if (d3 == 0u) {                            /* 0x003520 */
            a2 = rd32(m, a1);
            a1 += 4u;
            wr16(m, a0 + 2u, (uint16_t)d5);
            d7 = (d7 << 16) | (d7 >> 16);
            wr32(m, a0 + 4u, d7);
            d5 = 0u;
            d4 |= 0x0900u;
            wr16(m, a0 + 8u, (uint16_t)d4);
            d6 = (d6 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 << 4);
            a0 += (uint32_t)(int32_t)(int16_t)d6;
            wr16(m, a0 + 8u, 0xC500u);
            d4 = (d4 & 0xFFFF0000u) | 0xCD00u;
            spr_emit_tile(m, a0, &a1, a2, &d0, &d5, 1);
            d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 - 1u);
            a0 -= 0x10u;
            for (;;) {
                w = (uint16_t)((uint16_t)d2 - 1u);
                d2 = (d2 & 0xFFFF0000u) | w;
                if (w == 0xFFFFu)
                    break;
                spr_emit_tile(m, a0, &a1, a2, &d0, &d5, 1);
                wr16(m, a0 + 8u, (uint16_t)d4);
                a0 -= 0x10u;
            }
            spr_emit_tile(m, a0, &a1, a2, &d0, &d5, 1);
            d6 = (d6 & 0xFFFF0000u) | (uint16_t)((uint16_t)d6 + 0x10u);
            a0 += (uint32_t)(int32_t)(int16_t)d6;
            break;
        }
        a2 = rd32(m, a1);
        a1 += 4u;
        wr16(m, a0 + 2u, (uint16_t)d5);
        d7 = (d7 << 16) | (d7 >> 16);
        wr32(m, a0 + 4u, d7);
        d5 = 0u;
        d4 |= 0x0900u;
        wr16(m, a0 + 8u, (uint16_t)d4);
        d4 = (d4 & 0xFFFF0000u) | 0x7D00u;
        d6 = (d6 & 0xFFFF0000u) | (uint16_t)(((uint16_t)d3 + 1u) << 4);
        d0 = (uint32_t)(uint16_t)d6 * (uint32_t)(uint16_t)d2; /* 0x0032FE mulu.w d2, d0 */
        a0 += (uint32_t)(int32_t)(int16_t)d0;
        d7 = (d7 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + (uint16_t)d6);
        d6 = (d6 & 0xFFFF0000u) | (uint16_t)((uint16_t)d6 * 2u);
        d3 = (d3 & 0xFFFF0000u) | (uint16_t)((uint16_t)d3 - 1u);
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)d3;
        d3 = (d3 << 16) | (uint16_t)d1;
        for (;;) {
            spr_emit_tile(m, a0, &a1, a2, &d0, &d5, 1);
            if ((uint16_t)d2 != 0u)
                wr16(m, a0 + 8u, 0xCD00u);
            a0 += 0x10u;
            d1 = (d3 << 16) | (d3 >> 16);
            d3 = (d3 & 0xFFFF0000u) | (uint16_t)d1;
            for (;;) {
                w = (uint16_t)((uint16_t)d3 - 1u);
                d3 = (d3 & 0xFFFF0000u) | w;
                if (w == 0xFFFFu)
                    break;
                spr_emit_tile(m, a0, &a1, a2, &d0, &d5, 1);
                wr16(m, a0 + 8u, (uint16_t)d4);
                a0 += 0x10u;
            }
            w = (uint16_t)((uint16_t)d2 - 1u);
            d2 = (d2 & 0xFFFF0000u) | w;
            if (w == 0xFFFFu)
                break;
            a0 -= (uint32_t)(int32_t)(int16_t)d6;
        }
        d6 = (d6 & 0xFFFF0000u) | (uint16_t)((uint16_t)d6 >> 1);
        d7 = (d7 & 0xFFFF0000u) | (uint16_t)((uint16_t)d7 - (uint16_t)d6);
        a0 += (uint32_t)(int32_t)(int16_t)d7;
        wr16(m, a0 - 8u, 0x7500u);
        break;

    case 2:                                        /* 0x00366A (Y-flipped) */
        d7 = ((uint32_t)(uint16_t)d3 << 16) | (uint16_t)d2;
        d2 = 0u;
        d3 = 0u;
        d2 = rd8(m, a1);
        a1 += 1u;
        if (d2 == 0u) {                            /* 0x0037E4 */
            d3 = rd8(m, a1);
            a1 += 1u;
            if (d3 == 0u) {                        /* 0x0037A6 */
                a2 = rd32(m, a1);
                a1 += 4u;
                wr16(m, a0 + 2u, (uint16_t)d5);
                d7 = (d7 << 16) | (d7 >> 16);
                wr32(m, a0 + 4u, d7);
                spr_emit_tile(m, a0, &a1, a2, &d0, &d5, 0);
                wr16(m, a0 + 8u, (uint16_t)d4);
                a0 += 0x10u;
                break;
            }
            a2 = rd32(m, a1);
            a1 += 4u;
            wr16(m, a0 + 2u, (uint16_t)d5);
            d7 = (d7 << 16) | (d7 >> 16);
            wr32(m, a0 + 4u, d7);
            d5 = 0u;
            d4 |= 0x0A00u;
            wr16(m, a0 + 8u, (uint16_t)d4);
            d6 = (d6 & 0xFFFF0000u) | (uint16_t)((uint16_t)d3 << 4);
            a0 += (uint32_t)(int32_t)(int16_t)d6;
            wr16(m, a0 + 8u, 0x7600u);
            d4 = (d4 & 0xFFFF0000u) | 0x7E00u;
            spr_emit_tile(m, a0, &a1, a2, &d0, &d5, 1);
            d3 = (d3 & 0xFFFF0000u) | (uint16_t)((uint16_t)d3 - 1u);
            a0 -= 0x10u;
            for (;;) {
                w = (uint16_t)((uint16_t)d3 - 1u);
                d3 = (d3 & 0xFFFF0000u) | w;
                if (w == 0xFFFFu)
                    break;
                spr_emit_tile(m, a0, &a1, a2, &d0, &d5, 1);
                wr16(m, a0 + 8u, (uint16_t)d4);
                a0 -= 0x10u;
            }
            spr_emit_tile(m, a0, &a1, a2, &d0, &d5, 1);
            d6 = (d6 & 0xFFFF0000u) | (uint16_t)((uint16_t)d6 + 0x10u);
            a0 += (uint32_t)(int32_t)(int16_t)d6;
            break;
        }
        d3 = rd8(m, a1);
        a1 += 1u;
        if (d3 == 0u) {                            /* 0x003932 */
            a2 = rd32(m, a1);
            a1 += 4u;
            wr16(m, a0 + 2u, (uint16_t)d5);
            d7 = (d7 << 16) | (d7 >> 16);
            wr32(m, a0 + 4u, d7);
            d5 = 0u;
            d4 |= 0x0A00u;
            wr16(m, a0 + 8u, (uint16_t)d4);
            d4 = (d4 & 0xFFFF0000u) | 0xCE00u;
            spr_emit_tile(m, a0, &a1, a2, &d0, &d5, 1);
            a0 += 0x10u;
            for (;;) {
                w = (uint16_t)((uint16_t)d2 - 1u);
                d2 = (d2 & 0xFFFF0000u) | w;
                if (w == 0xFFFFu)
                    break;
                spr_emit_tile(m, a0, &a1, a2, &d0, &d5, 1);
                wr16(m, a0 + 8u, (uint16_t)d4);
                a0 += 0x10u;
            }
            wr16(m, a0 - 8u, 0xC600u);
            break;
        }
        a2 = rd32(m, a1);
        a1 += 4u;
        wr16(m, a0 + 2u, (uint16_t)d5);
        d7 = (d7 << 16) | (d7 >> 16);
        wr32(m, a0 + 4u, d7);
        d5 = 0u;
        d4 |= 0x0A00u;
        wr16(m, a0 + 8u, (uint16_t)d4);
        d4 = (d4 & 0xFFFF0000u) | 0x7E00u;
        d6 = (d6 & 0xFFFF0000u) | (uint16_t)(((uint16_t)d3 + 1u) << 4);
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d6 - 0x10u);
        a0 += (uint32_t)(int32_t)(int16_t)d0;
        d6 = (d6 & 0xFFFF0000u) | (uint16_t)((uint16_t)d6 * 2u - 0x10u);
        d3 = (d3 & 0xFFFF0000u) | (uint16_t)((uint16_t)d3 - 1u);
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)d3;
        d3 = (d3 << 16) | (uint16_t)d1;
        d7 = 0u;
        for (;;) {
            d1 = (d3 << 16) | (d3 >> 16);
            d3 = (d3 & 0xFFFF0000u) | (uint16_t)d1;
            for (;;) {
                spr_emit_tile(m, a0, &a1, a2, &d0, &d5, 1);
                wr16(m, a0 + 8u, (uint16_t)d4);
                a0 -= 0x10u;
                w = (uint16_t)((uint16_t)d3 - 1u);
                d3 = (d3 & 0xFFFF0000u) | w;
                if (w == 0xFFFFu)
                    break;
            }
            spr_emit_tile(m, a0, &a1, a2, &d0, &d5, 1);
            if ((uint16_t)d7 == 0u)
                d7 = 1u;
            else
                wr16(m, a0 + 8u, 0xCE00u);
            a0 += (uint32_t)(int32_t)(int16_t)d6;
            w = (uint16_t)((uint16_t)d2 - 1u);
            d2 = (d2 & 0xFFFF0000u) | w;
            if (w == 0xFFFFu)
                break;
        }
        d6 = (d6 & 0xFFFF0000u) | (uint16_t)((uint16_t)d6 + 0x10u);
        d6 = (d6 & 0xFFFF0000u) | (uint16_t)((uint16_t)d6 >> 1);
        d6 = (d6 & 0xFFFF0000u) | (uint16_t)((uint16_t)d6 - 0x10u);
        a0 -= (uint32_t)(int32_t)(int16_t)d6;
        wr16(m, a0 - 8u, 0x7600u);
        break;

    default:                                       /* 0x003A16 (XY-flipped, case 3) */
        d7 = ((uint32_t)(uint16_t)d3 << 16) | (uint16_t)d2;
        d2 = 0u;
        d3 = 0u;
        d2 = rd8(m, a1);
        a1 += 1u;
        if (d2 == 0u) {                            /* 0x003B86 */
            d3 = rd8(m, a1);
            a1 += 1u;
            if (d3 == 0u) {                        /* 0x003B48 */
                a2 = rd32(m, a1);
                a1 += 4u;
                wr16(m, a0 + 2u, (uint16_t)d5);
                d7 = (d7 << 16) | (d7 >> 16);
                wr32(m, a0 + 4u, d7);
                spr_emit_tile(m, a0, &a1, a2, &d0, &d5, 0);
                wr16(m, a0 + 8u, (uint16_t)d4);
                a0 += 0x10u;
                break;
            }
            a2 = rd32(m, a1);
            a1 += 4u;
            wr16(m, a0 + 2u, (uint16_t)d5);
            d7 = (d7 << 16) | (d7 >> 16);
            wr32(m, a0 + 4u, d7);
            d5 = 0u;
            d4 |= 0x0B00u;
            wr16(m, a0 + 8u, (uint16_t)d4);
            d6 = (d6 & 0xFFFF0000u) | (uint16_t)((uint16_t)d3 << 4);
            a0 += (uint32_t)(int32_t)(int16_t)d6;
            wr16(m, a0 + 8u, 0x7700u);
            d4 = (d4 & 0xFFFF0000u) | 0x7F00u;
            spr_emit_tile(m, a0, &a1, a2, &d0, &d5, 1);
            d3 = (d3 & 0xFFFF0000u) | (uint16_t)((uint16_t)d3 - 1u);
            a0 -= 0x10u;
            for (;;) {
                w = (uint16_t)((uint16_t)d3 - 1u);
                d3 = (d3 & 0xFFFF0000u) | w;
                if (w == 0xFFFFu)
                    break;
                spr_emit_tile(m, a0, &a1, a2, &d0, &d5, 1);
                wr16(m, a0 + 8u, (uint16_t)d4);
                a0 -= 0x10u;
            }
            spr_emit_tile(m, a0, &a1, a2, &d0, &d5, 1);
            d6 = (d6 & 0xFFFF0000u) | (uint16_t)((uint16_t)d6 + 0x10u);
            a0 += (uint32_t)(int32_t)(int16_t)d6;
            break;
        }
        d3 = rd8(m, a1);
        a1 += 1u;
        if (d3 == 0u) {                            /* 0x003CD4 */
            a2 = rd32(m, a1);
            a1 += 4u;
            wr16(m, a0 + 2u, (uint16_t)d5);
            d7 = (d7 << 16) | (d7 >> 16);
            wr32(m, a0 + 4u, d7);
            d5 = 0u;
            d4 |= 0x0B00u;
            wr16(m, a0 + 8u, (uint16_t)d4);
            d6 = (d6 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 << 4);
            a0 += (uint32_t)(int32_t)(int16_t)d6;
            wr16(m, a0 + 8u, 0xC700u);
            d4 = (d4 & 0xFFFF0000u) | 0xCF00u;
            spr_emit_tile(m, a0, &a1, a2, &d0, &d5, 1);
            d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 - 1u);
            a0 -= 0x10u;
            for (;;) {
                w = (uint16_t)((uint16_t)d2 - 1u);
                d2 = (d2 & 0xFFFF0000u) | w;
                if (w == 0xFFFFu)
                    break;
                spr_emit_tile(m, a0, &a1, a2, &d0, &d5, 1);
                wr16(m, a0 + 8u, (uint16_t)d4);
                a0 -= 0x10u;
            }
            spr_emit_tile(m, a0, &a1, a2, &d0, &d5, 1);
            d6 = (d6 & 0xFFFF0000u) | (uint16_t)((uint16_t)d6 + 0x10u);
            a0 += (uint32_t)(int32_t)(int16_t)d6;
            break;
        }
        a2 = rd32(m, a1);
        a1 += 4u;
        d4 |= 0x0B00u;
        wr16(m, a0 + 8u, (uint16_t)d4);
        d4 = (d4 & 0xFFFF0000u) | 0x7F00u;
        wr16(m, a0 + 2u, (uint16_t)d5);
        d5 = 0u;
        d7 = (d7 << 16) | (d7 >> 16);
        wr32(m, a0 + 4u, d7);
        d6 = (uint32_t)(uint16_t)((uint16_t)d3 + 1u) * (uint32_t)(uint16_t)((uint16_t)d2 + 1u); /* 0x003A4E mulu.w d0, d6 */
        d6 = (d6 & 0xFFFF0000u) | (uint16_t)((uint16_t)d6 << 4); /* 0x003A50 lsl.w #$4, d6 */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)d6;    /* 0x003A52 move.w d6, d0 */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 0x10u);
        a0 += (uint32_t)(int32_t)(int16_t)d0;
        d3 = (d3 & 0xFFFF0000u) | (uint16_t)((uint16_t)d3 - 1u);
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)d3;
        d3 = (d3 << 16) | (uint16_t)d1;
        for (;;) {
            d1 = (d3 << 16) | (d3 >> 16);
            d3 = (d3 & 0xFFFF0000u) | (uint16_t)d1;
            for (;;) {
                spr_emit_tile(m, a0, &a1, a2, &d0, &d5, 1);
                wr16(m, a0 + 8u, (uint16_t)d4);
                a0 -= 0x10u;
                w = (uint16_t)((uint16_t)d3 - 1u);
                d3 = (d3 & 0xFFFF0000u) | w;
                if (w == 0xFFFFu)
                    break;
            }
            spr_emit_tile(m, a0, &a1, a2, &d0, &d5, 1);
            if ((uint16_t)d2 != 0u)
                wr16(m, a0 + 8u, 0xCF00u);
            a0 -= 0x10u;
            w = (uint16_t)((uint16_t)d2 - 1u);
            d2 = (d2 & 0xFFFF0000u) | w;
            if (w == 0xFFFFu)
                break;
        }
        d6 = (d6 & 0xFFFF0000u) | (uint16_t)((uint16_t)d6 + 0x10u);
        a0 += (uint32_t)(int32_t)(int16_t)d6;
        wr16(m, a0 - 8u, 0x7700u);
        break;
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->d[6] = d6;
    r->d[7] = d7;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = rd32(m, r->a[7] + 0u);
    r->a[3] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;                              /* rts */
    return 0;
}

int Kk_003F5A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a1 = r->a[1];
    uint16_t d7 = rd16(m, a4 + 6u);                /* 0x003F5A move.w $6(a4), d7 */
    uint16_t d6 = rd16(m, a4 + 4u);                /* 0x003F5E move.w $4(a4), d6 */
    uint32_t d0 = r->d[0];
    uint16_t d5 = (uint16_t)r->d[5];
    uint16_t sc;

    if (((r->d[4] >> 8) & 1u) == 0u) {             /* 0x003F62..0x003F66 btst.b #8, d4 ; bne */
        uint8_t b = (uint8_t)(1u + rd8(m, a1));    /* 0x003F68..0x003F6A */
        d0 = 0x00000001u;
        d0 = (d0 & 0xFFFFFF00u) | b;
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 << 4); /* 0x003F6C */
        d6 = (uint16_t)(d6 + (uint16_t)d0);        /* 0x003F6E */
        d6 = (uint16_t)(-(int16_t)d6);             /* 0x003F70 neg.w d6 */
    }

    sc = (uint16_t)(d5 >> 8);                      /* 0x003F72..0x003F74 */
    d0 = (d0 & 0xFFFF0000u) | sc;
    if (sc != 0u) {                                /* 0x003F76 beq.b $3f7e */
        int32_t p = (int32_t)(int16_t)d7 * (int32_t)(int16_t)sc; /* 0x003F78 muls.w d7, d0 */
        d0 = (uint32_t)p;
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((int16_t)d0 >> 8); /* 0x003F7A asr.w #$8, d0 */
        d7 = (uint16_t)(d7 - (uint16_t)d0);        /* 0x003F7C sub.w d0, d7 */
    }

    d0 &= 0xFFFF0000u;                             /* 0x003F7E clr.w d0 */
    d0 |= (uint8_t)d5;                             /* 0x003F80 move.b d5, d0 */
    if ((uint8_t)d5 != 0u) {                       /* 0x003F82 beq.b $3f8a */
        int32_t p = (int32_t)(int16_t)d6 * (int32_t)(int16_t)(uint16_t)d0; /* 0x003F84 muls.w d6, d0 */
        d0 = (uint32_t)p;
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((int16_t)d0 >> 8); /* 0x003F86 asr.w #$8, d0 */
        d6 = (uint16_t)(d6 - (uint16_t)d0);        /* 0x003F88 sub.w d0, d6 */
    }

    r->d[0] = d0;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[2] + d6); /* 0x003F8A */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[3] + d7); /* 0x003F8C */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | d6;
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
    return Kk_002F52_tail(m, r);                    /* 0x003F8E jmp $2f52.w */
}
