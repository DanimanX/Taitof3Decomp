/* ROM 0x0C54D8: draw the tile line of the object at A4 for the half of the
 * A5+0x978 blink it is on. When the object is off-screen (A5+0x1BF0), has a
 * positive +0x82A or a zero +0x96 it returns at once; otherwise it takes the
 * sprite span (0x0C555A), finds the free column in front of it (0x0C5572),
 * walks the wall (0x0C5622) and pushes one 18-byte 0x48-tagged display entry
 * through A5+0x1CFA / A5+0x1D14. */
#include "ea_auto.h"

/* asr.w: arithmetic right shift of a 16-bit word (rounds towards -inf). */
static uint16_t asr16(uint16_t v, unsigned n)
{
    int16_t s = (int16_t)v;
    return s >= 0 ? (uint16_t)(s >> n) : (uint16_t)~((uint16_t)(~s) >> n);
}

/* 0x0BD5D8: tile at (D0,D1); D0.w = 0x8000 with A0 = 0x0BD5AE when off map. */
static uint16_t h_BD5D8(const f3mem_t *m, uint32_t a5, uint32_t *d0p, uint32_t *d1p,
                        uint32_t *d2p, uint32_t *a0p)
{
    uint32_t d0 = *d0p, d1 = *d1p, d2 = *d2p, a0 = *a0p;
    uint16_t sd2 = (uint16_t)d2;

    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x0998u)));
    d0 = set_word(d0, asr16((uint16_t)d0, 2));
    if ((uint16_t)d0 >= rd16(m, a5 + 0x099Cu))
        goto oob;
    d2 = set_word(d2, (uint16_t)d1);
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 - rd16(m, a5 + 0x099Au)));
    d2 = set_word(d2, asr16((uint16_t)d2, 1));
    if ((uint16_t)d2 >= rd16(m, a5 + 0x099Eu))
        goto oob;
    a0 = rd32(m, a5 + 0x0984u);
    d0 = set_word(d0, rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d0 * 2u));
    d0 = set_word(d0, (uint16_t)(-(int16_t)(uint16_t)d0));
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d0 * 2u - 2u);
    a0 -= 4u;
    do {
        a0 += 4u;
    } while ((int16_t)d1 < (int16_t)rd16(m, a0));
    d0 = set_word(d0, rd16(m, a0));
    a0 += 2u;
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0);
    d2 = (d2 & 0xFFFF0000u) | sd2;
    *d0p = d0; *d1p = d1; *d2p = d2; *a0p = a0;
    return (uint16_t)d0;

oob:
    d0 = set_word(d0, 0x8000u);
    a0 = 0x000BD5AEu;
    d2 = (d2 & 0xFFFF0000u) | sd2;
    *d0p = d0; *d1p = d1; *d2p = d2; *a0p = a0;
    return (uint16_t)d0;
}

/* 0x0BD790: collect a column of tiles between two x coordinates; the results
 * are handed back through the caller's argument words (D0.w, A0). */
static void h_BD790(const f3mem_t *m, uint32_t a5, uint16_t arg_y, uint32_t arg_x2,
                    uint16_t arg_xlo, uint16_t *out_w, uint32_t *out_a0)
{
    uint32_t d0, d1, d2, d3, a0, a1, a2;

    d0 = arg_y;
    d0 = (uint16_t)(d0 - rd16(m, a5 + 0x099Au));
    d0 = asr16((uint16_t)d0, 1);
    if ((uint16_t)d0 >= rd16(m, a5 + 0x099Eu)) {           /* 0x0BD7A2 bcc */
        *out_w = 0x7FFFu;
        *out_a0 = 0x000BD5AEu;
        return;
    }
    d2 = arg_xlo;
    d2 = (uint16_t)(d2 - rd16(m, a5 + 0x0998u));
    if ((int16_t)d2 < 0) {
        d2 = 0u;
    } else {
        d2 = asr16((uint16_t)d2, 2);
        if ((uint16_t)d2 >= rd16(m, a5 + 0x099Cu)) {
            d2 = (uint16_t)(rd16(m, a5 + 0x099Cu) - 1u);
        }
    }
    d1 = (uint16_t)(arg_x2 >> 16);
    d1 = (uint16_t)(d1 - rd16(m, a5 + 0x0998u));
    if ((int16_t)d1 < 0) {
        d1 = 0u;
    } else {
        d1 = asr16((uint16_t)d1, 2);
        if ((uint16_t)d1 >= rd16(m, a5 + 0x099Cu)) {
            d1 = (uint16_t)(rd16(m, a5 + 0x099Cu) - 1u);
        }
    }
    a1 = rd32(m, a5 + 0x0988u);

    /* 0x0BD838 */
    d1 = rd16(m, a1 + (uint32_t)(int32_t)(int16_t)d1 * 2u);
    d2 = rd16(m, a1 + (uint32_t)(int32_t)(int16_t)d2 * 2u);
    d2 = (uint16_t)(d2 - d1);
    d0 = 0x7FFFu;
    d3 = arg_y;
    a0 = 0x000BD5AEu;
    d1 = (uint16_t)(-(int16_t)d1);
    d1 = (uint16_t)(d1 - 1u);
    d1 = (uint16_t)(d1 + d1);
    for (;;) {
        /* 0x0BD856 */
        a2 = a1 + (uint32_t)(int32_t)(int16_t)rd16(m, a1 + (uint32_t)(int32_t)(int16_t)d1);
        a2 -= 4u;
        do {
            a2 += 4u;
        } while ((int16_t)d3 > (int16_t)rd16(m, a2));
        if ((int16_t)d0 > (int16_t)rd16(m, a2)) {           /* 0x0BD866 ble */
            d0 = rd16(m, a2);
            a2 += 2u;
            a0 = a2 + (uint32_t)(int32_t)(int16_t)rd16(m, a2);
        }
        d1 = (uint16_t)(d1 - 2u);                          /* 0x0BD86E */
        if (d2 == 0u)
            break;
        d2--;
    }
    *out_w = (uint16_t)d0;
    *out_a0 = a0;
}

/* 0x0C555A: tile span of the object's sprite (D7/D6 = width, height * 16). */
static void h_C555A(const f3mem_t *m, uint32_t a4, uint32_t *d6p, uint32_t *d7p,
                    uint32_t *a0p)
{
    /* 0x0C555A movea.l ([$9c,a4]),a0: memory-indirect, so the pointer is the
     * long at (a4+0x9C) and a0 is the long stored there. */
    uint32_t a0 = rd32(m, rd32(m, a4 + 0x09Cu));
    uint32_t d7, d6;

    d7 = set_word(*d7p, rd16(m, a0));
    a0 += 2u;
    d6 = set_word(*d6p, rd16(m, a0));
    a0 += 2u;
    d7 = set_word(d7, (uint16_t)((uint16_t)d7 << 4));
    d6 = set_word(d6, (uint16_t)((uint16_t)d6 << 4));
    d7 = set_word(d7, (uint16_t)((uint16_t)d7 + 0x000Fu));
    d6 = set_word(d6, (uint16_t)((uint16_t)d6 + 0x000Fu));

    *d6p = d6; *d7p = d7; *a0p = a0;
}

/* 0x0C5572: find the free tile column in front of the object; D0.w = -1 when
 * there is no room, 0 otherwise. */
static uint16_t h_C5572(const f3mem_t *m, uint32_t a4, uint32_t a5, uint32_t *d0p,
                        uint32_t *d1p, uint32_t *d2p, uint32_t *d3p, uint32_t *d4p,
                        uint32_t *d5p, uint32_t *d6p, uint32_t *d7p, uint32_t *a0p)
{
    uint32_t d0 = *d0p, d1 = *d1p, d2 = 0u, d3 = 0u, d4 = *d4p, d5 = *d5p,
             d6 = *d6p, d7 = *d7p,
             a0 = *a0p;
    uint16_t out_w;
    uint32_t out_a;

    d2 = 4u;
    d3 = 8u;
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 + rd16(m, a4 + 0x0A0u)));
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 + rd16(m, a4 + 0x0A4u)));
    d1 = set_word(d1, (uint16_t)d3);
    d0 = set_word(d0, (uint16_t)d2);
    (void)h_BD5D8(m, a5, &d0, &d1, &d2, &a0);
    if ((uint16_t)d0 != 0x8000u) {                          /* 0x0C558C bne */
        d0 = 0u;
        goto out;
    }
    d1 = set_word(d1, (uint16_t)d3);
    d0 = set_word(d0, (uint16_t)d2);
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d6));
    (void)h_BD5D8(m, a5, &d0, &d1, &d2, &a0);
    if ((uint16_t)d0 == 0x8000u) {                          /* 0x0C55A0 beq */
        d0 = 0xFFFFFFFFu;
        goto out;
    }
    d4 = set_word(d4, (uint16_t)d2);
    d4 = set_word(d4, (uint16_t)((uint16_t)d4 + (uint16_t)d6));
    h_BD790(m, a5, (uint16_t)d3, ((uint16_t)d2 << 16) | (uint16_t)d4, (uint16_t)d4,
            &out_w, &out_a);
    d0 = set_word(d0, out_w);
    a0 = out_a;
    d5 = set_word(d5, (uint16_t)d3);
    d5 = set_word(d5, (uint16_t)((uint16_t)d5 + (uint16_t)d7));
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 1u));
    if ((int16_t)d5 > (int16_t)d0)                          /* 0x0C55C0 ble */
        d5 = set_word(d5, (uint16_t)d0);
    for (;;) {
        /* 0x0C55CA */
        d1 = set_word(d1, (uint16_t)d3);
        d0 = set_word(d0, (uint16_t)d4);
        (void)h_BD5D8(m, a5, &d0, &d1, &d2, &a0);
        if ((uint16_t)d0 == 0x8000u)                        /* 0x0C55D8 bne */
            break;
        d4 = set_word(d4, rd16(m, a0));                     /* 0x0C55C6 */
        d4 = set_word(d4, (uint16_t)((uint16_t)d4 - 1u));
    }
    d4 = set_word(d4, (uint16_t)((uint16_t)d4 - 0x002Fu));
    d5 = set_word(d5, (uint16_t)((uint16_t)d5 - 0x002Fu));
    d4 = set_word(d4, (uint16_t)((uint16_t)d4 - rd16(m, a5 + 0x1BC4u)));
    d5 = set_word(d5, (uint16_t)((uint16_t)d5 - rd16(m, a5 + 0x1BC6u)));
    if (rd16(m, a5 + 0x1CFAu) != 0) {
        a0 = rd32(m, a5 + 0x1D14u);
        a0 -= 2u; wr16(m, a0, 0u);
        a0 -= 2u; wr16(m, a0, 0u);
        a0 -= 2u; wr16(m, a0, 0x00C0u);
        a0 -= 2u; wr16(m, a0, (uint16_t)d5);
        a0 -= 2u; wr16(m, a0, (uint16_t)d4);
        a0 -= 2u; wr16(m, a0, 0u);
        a0 -= 2u; wr16(m, a0, 0u);
        a0 -= 4u; wr32(m, a0, 0x0003412Eu);
        wr16(m, a5 + 0x1CFAu, (uint16_t)(rd16(m, a5 + 0x1CFAu) - 1u));
        wr32(m, a5 + 0x1D14u, a0);
    }
    d0 = 0u;
out:
    *d0p = d0; *d1p = d1; *d2p = d2; *d3p = d3; *d4p = d4;
    *d5p = d5; *d6p = d6; *d7p = d7; *a0p = a0;
    return (uint16_t)d0;
}

int Ea_0C54D8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d4 = r->d[4], d5 = r->d[5], d6 = r->d[6], d7 = r->d[7];
    uint32_t a0 = r->a[0];

    /* 0x0C54D8: only on the object's half of the blink, in range and with a
     * live +0x96 */
    d0 = set_word(d0, (uint16_t)(rd16(m, a5 + 0x0978u) & 1u));
    if ((int16_t)(uint16_t)d0 != (int16_t)rd16(m, a4 + 0x0004u))
        goto out;                                          /* 0x0C54E4 bne */
    if (rd16(m, a5 + 0x1BF0u) != 0u)
        goto out;                                          /* 0x0C54EA bne */
    if ((int16_t)rd16(m, a4 + 0x082Au) >= 0)
        goto out;                                          /* 0x0C54F0 bpl */
    if (rd16(m, a4 + 0x0096u) == 0u)
        goto out;                                          /* 0x0C54F6 beq */

    h_C555A(m, a4, &d6, &d7, &a0);                         /* 0x0C54F8 */
    (void)h_C5572(m, a4, a5, &d0, &d1, &d2, &d3, &d4, &d5, &d6, &d7, &a0);
    d0 = set_word(d0, (uint16_t)d0);
    if ((int16_t)(uint16_t)d0 < 0)                         /* 0x0C5500 bmi */
        goto out;
    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
    r->d[4] = d4; r->d[5] = d5; r->d[6] = d6; r->d[7] = d7;
    r->a[0] = a0;
    push_long(m, r, 0x000C5508u);                          /* 0x0C5504 bsr.w */
    if (Ea_0C5622(m, r) != 0) return -1;

    /* 0x0C5508: mirror bit of the sprite record, xored with the object's +0x6A */
    d0 = r->d[0]; d1 = r->d[1]; d2 = r->d[2]; d3 = r->d[3];
    d4 = r->d[4]; d5 = r->d[5]; d6 = r->d[6]; d7 = r->d[7];
    a0 = r->a[0];
    d1 = set_word(d1, rd16(m, rd32(m, a4 + 0x009Cu) + 6u));
    d0 = set_word(d0, rd16(m, a4 + 0x006Au));
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 ^ (uint16_t)d0));
    d2 = set_word(4u, (uint16_t)(4u + rd16(m, a4 + 0x0A0u)));
    d3 = set_word(8u, (uint16_t)(8u + rd16(m, a4 + 0x0A4u)));
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 - rd16(m, a5 + 0x1BC4u)));
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 - rd16(m, a5 + 0x1BC6u)));
    if (rd16(m, a5 + 0x1CFAu) != 0) {                      /* 0x0C552A beq */
        a0 = rd32(m, a5 + 0x1D14u);
        a0 -= 2u; wr16(m, a0, 0u);
        a0 -= 2u; wr16(m, a0, (uint16_t)d1);
        a0 -= 2u; wr16(m, a0, 0x0048u);
        a0 -= 2u; wr16(m, a0, (uint16_t)d3);
        a0 -= 2u; wr16(m, a0, (uint16_t)d2);
        a0 -= 2u; wr16(m, a0, 0u);
        a0 -= 2u; wr16(m, a0, 0u);
        a0 -= 4u; wr32(m, a0, rd32(m, rd32(m, a4 + 0x009Cu)));
        wr16(m, a5 + 0x1CFAu, (uint16_t)(rd16(m, a5 + 0x1CFAu) - 1u));
        wr32(m, a5 + 0x1D14u, a0);
    }

out:
    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
    r->d[4] = d4; r->d[5] = d5; r->d[6] = d6; r->d[7] = d7;
    r->a[0] = a0;
    r->a[7] = sp + 4u;
    return 0;
}
