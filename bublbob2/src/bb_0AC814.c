/* ROM 0x0AC814: shared item animation and pickup tail: if +0x25 bit 3 is set,
 * step animation via 0x0431AE; if +0x25 bit 0 is set, clear it, run pickup
 * reward 0x0AE492, and bump the item category stat via 0x0AC834. */
#include "bb_auto.h"

/* ROM 0x005FE6: add long SP+4 to player SP+8 score A5+0x230+4p during play. */
static void h_005FE6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t p, d1;
    uint16_t d2;

    if (rd8(m, a5 - 0x326Bu) != 2u)            /* 0x005FEA */
        goto out;
    p = (uint32_t)(int32_t)(int16_t)rd16(m, sp + 8u);
    d1 = rd32(m, a5 + 0x230u + p * 4u) + rd32(m, sp + 4u);
    if (!((d1 - 0x05F5E0FFu) & 0x80000000u))
        d1 = 0x05F5E0FFu;
    wr32(m, a5 + 0x230u + p * 4u, d1);
    if ((d1 - rd32(m, a5 + 0x220u)) & 0x80000000u)
        goto out;
    if (d1 == rd32(m, a5 + 0x220u)) {
        d2 = rd16(m, a5 + 0x242u + p * 2u);
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
        if ((uint16_t)(d2 - rd16(m, a5 + 0x240u)) & 0x8000u)
            goto out;
    }
    wr32(m, a5 + 0x220u, d1);
    wr16(m, a5 + 0x240u, rd16(m, a5 + 0x242u + p * 2u));
out:
    r->a[7] += 4u;
}

/* ROM 0x0B05E2: increment counter byte (A0) saturating at 0xFF during play. */
static void h_0B05E2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0 = r->a[0];

    if (rd8(m, a5 - 0x326Bu) == 2u) {
        uint8_t v = rd8(m, a0);
        wr8(m, a0, v == 0xFFu ? 0xFFu : (uint8_t)(v + 1u));
    }
    r->a[7] += 4u;
}

/* ROM 0x0B045E: set +0x6C = 0xFFFF for active players. */
static void h_0B045E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int d0;

    for (d0 = 1; d0 >= 0; d0--) {
        if (rd8(m, a5 - 0x3280u + (uint32_t)d0) == 2u) {
            uint32_t d1 = (r->d[1] & 0xFFFF0000u) | (uint16_t)d0;
            uint32_t a1;
            d1 <<= 7;
            r->d[1] = d1;
            a1 = a5 - 0x36B8u + (uint32_t)(int32_t)(int16_t)(uint16_t)d1;
            r->a[1] = a1;
            wr16(m, a1 + 0x6Cu, 0xFFFFu);
        }
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu;
    r->a[7] += 4u;
}

/* ROM 0x0ABE70: start animation script D2 (table 0x0AA418) on object A4. */
static int h_0ABE70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int16_t d2 = (int16_t)(uint16_t)r->d[2];

    wr32(m, a4 + 0x38u, rd32(m, 0x000AA418u + (uint32_t)(int32_t)d2 * 4u));
    wr16(m, a4 + 0x3Eu, 0xFFFFu);
    wr16(m, a4 + 0x3Cu, 0u);
    wr8(m, a4 + 0x25u, (uint8_t)(rd8(m, a4 + 0x25u) | 0x08u));
    r->a[7] -= 4u; wr32(m, r->a[7], a4);
    push_long(m, r, 0x000ABE90u);
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0A9E82: spawn score sparkle (unless D3 == 4) and award points D2 to player D1. */
static int h_0A9E82(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], a2 = 0x000AA348u;
    int16_t d2 = (int16_t)(uint16_t)r->d[2];
    int16_t d3 = (int16_t)(uint16_t)r->d[3];
    uint32_t d5;

    r->a[2] = a2;
    if ((uint16_t)d3 != 4u) {
        uint16_t spk = rd16(m, 0x000A9EB4u + (uint32_t)(int32_t)d3 * 2u);
        r->d[5] = (r->d[5] & 0xFFFF0000u) | spk;
        push_long(m, r, 0x000A9E8Eu);              /* 0x0A9E8C bsr.b 0x0A9E44 */
        push_word(m, r, spk);
        push_word(m, r, rd16(m, a4 + 6u));
        push_word(m, r, rd16(m, a4 + 0x0Au));
        push_long(m, r, 0x000A9E5Au);
        if (Bb_0AFC24(m, r) < 0)
            return -1;
        r->a[7] += 6u;
        if (!(r->sr & 1u)) {
            uint32_t a1 = a5 - 0x36B8u + ((uint32_t)(uint16_t)r->d[1] << 7);
            uint16_t idx;
            wr16(m, r->a[3] + 4u, rd16(m, a2 + (uint32_t)(int32_t)d2 * 4u));
            r->a[1] = a1;
            idx = (uint16_t)(rd16(m, a1 + 0x6Eu) + rd16(m, a1 + 0x66u));
            r->d[5] = idx;
            wr8(m, r->a[3] + 0x0Eu, rd8(m, 0x000A9EA4u + (uint32_t)(int32_t)(int16_t)idx));
        }
        r->a[7] += 4u;                             /* 0x0A9E80 rts of the bsr'd block */
    }
    d5 = rd16(m, a2 + (uint32_t)(int32_t)d2 * 4u + 2u);
    r->d[5] = d5;
    push_word(m, r, (uint16_t)r->d[1]);
    push_long(m, r, d5);
    push_long(m, r, 0x000A9E9Eu);
    h_005FE6(m, r);
    r->a[7] += 6u;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0AE492: process item pickup reward, SFX and category handler. */
static int h_0AE492(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], a3 = 0x000AAA60u;
    uint16_t d0, d1, d2, d3, d5;

    wr8(m, a4 + 1u, (uint8_t)(rd8(m, a4 + 1u) | 0x80u));
    r->a[3] = a3;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a4 + 0x25u);
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 1);
    d1 = (uint16_t)(r->d[1] & 3u);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    wr8(m, a4 + 0x29u, (uint8_t)d1);
    d0 = rd16(m, a4 + 0x22u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    d2 = rd16(m, a3 + (uint32_t)(int32_t)(int16_t)d0 * 8u + 2u);
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    d3 = rd16(m, a3 + (uint32_t)(int32_t)(int16_t)d0 * 8u + 6u);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;
    push_long(m, r, 0x000AE4BCu);
    if (h_0A9E82(m, r) < 0)
        return -1;
    d5 = (uint16_t)(d3 * 2u + d1);
    d5 = rd8(m, 0x000AE69Au + (uint32_t)(int32_t)(int16_t)d5);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | d5;
    if (rd8(m, a5 - 0x7E62u) != 0u || rd8(m, a5 + 0x21Cu) == 0u ||
        rd8(m, a5 - 0x326Bu) == 2u || d5 == 0x8Bu) {
        wr16(m, a5 - 0x32B4u, d5);
        push_word(m, r, d5);
        push_long(m, r, 0x000AE4FAu);
        if (Bb_0F42E6(m, r) < 0)
            return -1;
        r->a[7] += 2u;
    }
    push_long(m, r, r->d[3]);
    push_long(m, r, 0x000AE504u);
    switch (d3) {
    case 0u: case 1u: case 2u: case 3u: case 5u: case 6u:
        wr32(m, a4, 0u);
        r->a[7] += 4u;
        break;
    case 4u: {                                 /* 0x0AE75C, bsr 0x0AE770 */
        uint32_t a1 = a5 - 0x36B8u;
        uint16_t idx0, idx1;
        r->a[3] = a5 + 0x6A52u;
        wr16(m, r->a[3] + (uint32_t)(int32_t)(int16_t)d1 * 2u,
             (uint16_t)(rd16(m, r->a[3] + (uint32_t)(int32_t)(int16_t)d1 * 2u) + 1u));
        wr16(m, a5 + 0x6A5Au, (uint16_t)(rd16(m, a5 + 0x6A5Au) - 1u));
        push_long(m, r, 0x000AE76Cu);          /* 0x0AE768 bsr.w 0x0AE770 */
        push_word(m, r, rd16(m, a5 + 0x6A52u));
        idx0 = (uint16_t)(rd16(m, a1 + 0x6Eu) + rd16(m, a1 + 0x66u));
        d0 = (uint16_t)rd8(m, 0x000AE7B6u + (uint32_t)(int32_t)(int16_t)idx0);
        push_word(m, r, d0);
        a1 += 0x80u;
        r->a[1] = a1;
        push_word(m, r, rd16(m, a5 + 0x6A54u));
        idx1 = (uint16_t)(rd16(m, a1 + 0x6Eu) + rd16(m, a1 + 0x66u));
        d0 = (uint16_t)rd8(m, 0x000AE7B6u + (uint32_t)(int32_t)(int16_t)idx1);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        push_word(m, r, d0);
        push_word(m, r, 7u);
        push_long(m, r, 0x000AE7B0u);
        if (Bb_00606A(m, r) < 0)
            return -1;
        r->a[7] += 10u;
        r->a[7] += 4u;                         /* 0x0AE76C clr.l (a4) ; rts */
        wr32(m, a4, 0u);
        r->a[7] += 4u;
        break;
    }
    case 8u: {                                 /* 0x0AE7C8 */
        uint16_t sub = (uint16_t)(rd16(m, a4 + 0x22u) - 0xC8u);
        uint8_t cap = 0u, cur;
        r->d[3] = (r->d[3] & 0xFFFF0000u) | sub;
        push_long(m, r, 0x000AE7D4u);          /* 0x0AE7D0 bsr.w 0x0AE7D8 */
        push_long(m, r, 0x000AE7DEu);          /* 0x0AE7D8 jsr ([$ae82c,pc,d3.w*4]) */
        if (sub == 0u) {
            r->a[0] = a5 + 0x6A7Au; push_long(m, r, 0x000AE7FAu); h_0B05E2(m, r);
            r->a[3] = a5 + 0x025Au; cap = 3u;
        } else if (sub == 1u) {
            /* 0x0AE804 (no capture reaches it yet, not counted) */
            return -1;
        } else if (sub == 2u) {
            /* 0x0AE818 (no capture reaches it yet, not counted) */
            return -1;
        }
        r->d[5] = (r->d[5] & 0xFFFF0000u) | cap;
        cur = (uint8_t)(rd8(m, r->a[3] + (uint32_t)(int32_t)(int16_t)d1) + 7u);
        if ((int8_t)cap < (int8_t)cur)
            cur = cap;
        r->d[4] = (r->d[4] & 0xFFFFFF00u) | cur;
        wr8(m, r->a[3] + (uint32_t)(int32_t)(int16_t)d1, cur); /* 0x0AE7DE-0x0AE7EA */
        r->a[7] += 4u;                         /* 0x0AE7DE rts of the handler */
        wr32(m, a4, 0u);                       /* 0x0AE7D4 clr.l (a4) */
        r->a[7] += 4u;                         /* 0x0AE7D4 rts */
        r->a[7] += 4u;                         /* 0x0AE504 handler rts */
        break;
    }
    case 9u: {                                 /* 0x0AE83C */
        uint16_t amt = (uint16_t)(rd16(m, a4 + 0x22u) - 0xCBu + 1u);
        uint8_t val = (uint8_t)(rd8(m, a5 + 0x262u + (uint32_t)(int32_t)(int16_t)d1) + (uint8_t)amt);
        r->d[5] = (r->d[5] & 0xFFFF0000u) | amt;
        push_long(m, r, 0x000AE848u);          /* 0x0AE844 bsr.w 0x0AE84C */
        if ((int8_t)val > 3)
            val = 3u;
        r->d[4] = (r->d[4] & 0xFFFFFF00u) | val;
        wr8(m, a5 + 0x262u + (uint32_t)(int32_t)(int16_t)d1, val);
        r->a[7] += 4u;                         /* 0x0AE84C rts */
        wr32(m, a4, 0u);                       /* 0x0AE848 clr.l (a4) */
        r->a[7] += 4u;
        break;
    }
    case 11u: {                                /* 0x0AE90A */
        wr8(m, a4 + 0x0Eu, 0u);
        r->d[2] = (r->d[2] & 0xFFFF0000u) | 4u;
        push_long(m, r, 0x000AE916u);
        if (h_0ABE70(m, r) < 0)
            return -1;
        wr16(m, a4 + 0x26u, 0x20u);
        wr8(m, a4 + 0x24u, 0x1Cu);
        push_long(m, r, 0x000AE928u);
        h_0B045E(m, r);
        if (rd8(m, a5 - 0x7E62u) != 0u || rd8(m, a5 + 0x21Cu) == 0u || rd8(m, a5 - 0x326Bu) == 2u) {
            wr16(m, a5 - 0x32B4u, 0x75u);
            push_word(m, r, 0x75u);
            push_long(m, r, 0x000AE95Au);
            if (Bb_0F42E6(m, r) < 0)
                return -1;
            r->a[7] += 2u;
        }
        r->a[7] += 4u;
        break;
    }
    default:
        /* 0xAE51A unreached cases (no capture reaches it yet, not counted) */
        return -1;
    }
    r->d[3] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;
    return 0;
}

int Bb_0AC814(const f3mem_t *m, f3regs_t *r)
{
    static const uint16_t stat_off[12] = {
        0x6A85u, 0x6A89u, 0x6A88u, 0x6A86u, 0x0000u, 0x6A87u,
        0x6A86u, 0x6A87u, 0x6A84u, 0x6A84u, 0x6A84u, 0x6A84u
    };
    /* the handler thunk of 0x0AC892[d3]: lea (4 bytes) ; jsr 0x0B05E2 (6) ; rts */
    static const uint32_t bump_h[12] = {
        0x0AC86Cu, 0x0AC878u, 0x0AC83Cu, 0x0AC860u, 0x0AC890u, 0x0AC854u,
        0x0AC860u, 0x0AC854u, 0x0AC884u, 0x0AC884u, 0x0AC884u, 0x0AC884u
    };
    uint32_t a4 = r->a[4], a5 = r->a[5];

    if (rd8(m, a4 + 0x25u) & 0x08u) {          /* 0x0AC814 */
        r->a[7] -= 4u; wr32(m, r->a[7], a4);   /* 0x0AC81C pea (a4) */
        push_long(m, r, 0x000AC824u);          /* 0x0AC81E jsr 0x0431AE */
        if (Bb_0431AE(m, r) < 0)
            return -1;
        r->a[7] += 4u;                         /* 0x0AC824 */
    }
    if (rd8(m, a4 + 0x25u) & 0x01u) {          /* 0x0AC828 bclr #0,$25(a4) ; beq */
        uint16_t d3;

        wr8(m, a4 + 0x25u, (uint8_t)(rd8(m, a4 + 0x25u) & ~0x01u));
        push_long(m, r, 0x000AC834u);          /* 0x0AC830 bsr.w 0x0AE492 */
        if (h_0AE492(m, r) < 0)
            return -1;
        d3 = (uint16_t)r->d[3];                /* 0x0AC834 jsr ([$ac892,pc,d3.w*4]) */
        if (d3 < 12u) {
            push_long(m, r, 0x000AC83Au);          /* 0x0AC834 jsr ([$ac892,pc,d3.w*4]) */
            if (stat_off[d3] != 0u) {
                r->a[0] = a5 + stat_off[d3];
                push_long(m, r, bump_h[d3] + 0x0Au);   /* jsr 0x0B05E2 inside the thunk */
                h_0B05E2(m, r);
            }
            r->a[7] += 4u;                         /* 0x0AC83A rts (thunk or bare) */
        }
    }
    r->a[7] += 4u;                             /* 0x0AC83A rts */
    return 0;
}
