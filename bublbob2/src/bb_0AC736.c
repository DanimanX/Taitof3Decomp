/* ROM 0x0AC736: item state 9: count down word timer +0x26; on underflow,
 * stage timer A5+0x1B4 < 0x3C, or freeze bit 0 of A5+0x6A61 switch to expire
 * state 0x0E via 0x0ACA12; otherwise fall through to state 8 (0x0AC752).
 * Fixed (stack check): add bsr 0x0A9E44 return push in h_0A9E82 and jsr 0x0AC834 return/stat pushes in h_0AC830. */
#include "bb_auto.h"

/* ROM 0x005FE6: add long SP+4 to player SP+8 score A5+0x230+4p during play. */
static void h_005FE6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t p, d1;
    uint16_t d2;

    if (rd8(m, a5 - 0x326Bu) != 2u)            /* 0x005FEA */
        goto out;
    p = (uint32_t)(int32_t)(int16_t)rd16(m, sp + 8u); /* 0x005FF2 */
    d1 = rd32(m, a5 + 0x230u + p * 4u) + rd32(m, sp + 4u); /* 0x005FF6-0x005FFC */
    if (!((d1 - 0x05F5E0FFu) & 0x80000000u))   /* 0x006000 cmpi.l ; bmi */
        d1 = 0x05F5E0FFu;
    wr32(m, a5 + 0x230u + p * 4u, d1);         /* 0x00600E */
    if ((d1 - rd32(m, a5 + 0x220u)) & 0x80000000u) /* 0x006014 cmp.l ; bmi */
        goto out;
    if (d1 == rd32(m, a5 + 0x220u)) {          /* 0x00601A bne */
        d2 = rd16(m, a5 + 0x242u + p * 2u);    /* 0x00601C */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
        if ((uint16_t)(d2 - rd16(m, a5 + 0x240u)) & 0x8000u) /* 0x006022 cmp.w ; bmi */
            goto out;
    }
    wr32(m, a5 + 0x220u, d1);                  /* 0x006028 */
    wr16(m, a5 + 0x240u, rd16(m, a5 + 0x242u + p * 2u)); /* 0x00602C */
out:
    r->a[7] += 4u;                             /* 0x006034 */
}

/* ROM 0x0B05E2: increment counter byte (A0) saturating at 0xFF during play. */
static void h_0B05E2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0 = r->a[0];

    if (rd8(m, a5 - 0x326Bu) == 2u) {          /* 0x0B05E2 */
        uint8_t v = rd8(m, a0);
        wr8(m, a0, v == 0xFFu ? 0xFFu : (uint8_t)(v + 1u));
    }
    r->a[7] += 4u;                             /* 0x0B05F0 rts */
}

/* ROM 0x0ABE70: start animation script D2 (table 0x0AA418) on object A4. */
static int h_0ABE70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int16_t d2 = (int16_t)(uint16_t)r->d[2];

    wr32(m, a4 + 0x38u, rd32(m, 0x000AA418u + (uint32_t)(int32_t)d2 * 4u)); /* 0x0ABE70 */
    wr16(m, a4 + 0x3Eu, 0xFFFFu);              /* 0x0ABE78 */
    wr16(m, a4 + 0x3Cu, 0u);                   /* 0x0ABE7E */
    wr8(m, a4 + 0x25u, (uint8_t)(rd8(m, a4 + 0x25u) | 0x08u)); /* 0x0ABE82 */
    r->a[7] -= 4u; wr32(m, r->a[7], a4);       /* 0x0ABE88 pea (a4) */
    push_long(m, r, 0x000ABE90u);              /* 0x0ABE8A jsr 0x0431AE */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x0ABE90 */
    r->a[7] += 4u;                             /* 0x0ABE94 rts */
    return 0;
}

/* ROM 0x0A9E82: spawn score sparkle and award points D2 to player D1. */
static int h_0A9E82(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], a2 = 0x000AA348u;
    int16_t d2 = (int16_t)(uint16_t)r->d[2];
    int16_t d3 = (int16_t)(uint16_t)r->d[3];
    uint32_t d5;

    r->a[2] = a2;                              /* 0x0A9E82 */
    if ((uint16_t)d3 != 4u) {                  /* 0x0A9E86 */
        push_long(m, r, 0x000A9E8Eu);          /* 0x0A9E8C bsr.b 0x0A9E44 */
        uint16_t spk = rd16(m, 0x000A9EB4u + (uint32_t)(int32_t)d3 * 2u); /* 0x0A9E44 */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | spk;
        push_word(m, r, spk);                  /* 0x0A9E4A */
        push_word(m, r, rd16(m, a4 + 6u));     /* 0x0A9E4C */
        push_word(m, r, rd16(m, a4 + 0x0Au));  /* 0x0A9E50 */
        push_long(m, r, 0x000A9E5Au);          /* 0x0A9E54 jsr 0x0AFC24 */
        if (Bb_0AFC24(m, r) < 0)
            return -1;
        r->a[7] += 6u;                         /* 0x0A9E5A */
        if (!(r->sr & 1u)) {                   /* 0x0A9E5E bcs */
            uint32_t a1 = a5 - 0x36B8u + ((uint32_t)(uint16_t)r->d[1] << 7); /* 0x0A9E66 */
            uint16_t idx;
            wr16(m, r->a[3] + 4u, rd16(m, a2 + (uint32_t)(int32_t)d2 * 4u)); /* 0x0A9E60 */
            r->a[1] = a1;
            idx = (uint16_t)(rd16(m, a1 + 0x6Eu) + rd16(m, a1 + 0x66u)); /* 0x0A9E72-0x0A9E76 */
            r->d[5] = idx;
            wr8(m, r->a[3] + 0x0Eu, rd8(m, 0x000A9EA4u + (uint32_t)(int32_t)(int16_t)idx)); /* 0x0A9E7A */
        }
        r->a[7] += 4u;                         /* 0x0A9E80 rts */
    }
    d5 = rd16(m, a2 + (uint32_t)(int32_t)d2 * 4u + 2u); /* 0x0A9E8E-0x0A9E90 */
    r->d[5] = d5;
    push_word(m, r, (uint16_t)r->d[1]);        /* 0x0A9E94 */
    push_long(m, r, d5);                       /* 0x0A9E96 */
    push_long(m, r, 0x000A9E9Eu);              /* 0x0A9E98 jsr 0x005FE6 */
    h_005FE6(m, r);
    r->a[7] += 6u;                             /* 0x0A9E9E */
    r->a[7] += 4u;                             /* 0x0A9EA2 rts */
    return 0;
}

/* ROM 0x0AE492: process item pickup reward and SFX. */
static int h_0AE492(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], a3 = 0x000AAA60u;
    uint16_t d0, d1, d2, d3, d5;

    wr8(m, a4 + 1u, (uint8_t)(rd8(m, a4 + 1u) | 0x80u)); /* 0x0AE492 */
    r->a[3] = a3;                              /* 0x0AE498 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a4 + 0x25u); /* 0x0AE49C */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 1); /* 0x0AE4A0 */
    d1 = (uint16_t)(r->d[1] & 3u);             /* 0x0AE4A2 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    wr8(m, a4 + 0x29u, (uint8_t)d1);           /* 0x0AE4A6 */
    d0 = rd16(m, a4 + 0x22u);                  /* 0x0AE4AA */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    d2 = rd16(m, a3 + (uint32_t)(int32_t)(int16_t)d0 * 8u + 2u); /* 0x0AE4AE */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    d3 = rd16(m, a3 + (uint32_t)(int32_t)(int16_t)d0 * 8u + 6u); /* 0x0AE4B2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;
    push_long(m, r, 0x000AE4BCu);              /* 0x0AE4B6 jsr 0x0A9E82 */
    if (h_0A9E82(m, r) < 0)
        return -1;
    d5 = (uint16_t)(d3 * 2u + d1);             /* 0x0AE4BC-0x0AE4C0 */
    d5 = rd8(m, 0x000AE69Au + (uint32_t)(int32_t)(int16_t)d5); /* 0x0AE4C2-0x0AE4CA */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | d5;
    if (rd8(m, a5 - 0x7E62u) != 0u || rd8(m, a5 + 0x21Cu) == 0u ||
        rd8(m, a5 - 0x326Bu) == 2u || d5 == 0x8Bu) { /* 0x0AE4CE-0x0AE4EC */
        wr16(m, a5 - 0x32B4u, d5);             /* 0x0AE4EE */
        push_word(m, r, d5);                   /* 0x0AE4F2 */
        push_long(m, r, 0x000AE4FAu);          /* 0x0AE4F4 jsr 0x0F42E6 */
        if (Bb_0F42E6(m, r) < 0)
            return -1;
        r->a[7] += 2u;                         /* 0x0AE4FA */
    }
    push_long(m, r, r->d[3]);                  /* 0x0AE4FC */
    push_long(m, r, 0x000AE504u);              /* 0x0AE4FE */
    switch (d3) {
    case 0u: case 1u: case 2u: case 3u: case 5u: case 6u:
        wr32(m, a4, 0u);                       /* 0x0AE516 clr.l (a4) */
        r->a[7] += 4u;
        break;
    default:
        /* 0xAE51A unreached cases (no capture reaches it yet, not counted) */
        return -1;
    }
    r->d[3] = rd32(m, r->a[7]);                /* 0x0AE504 */
    r->a[7] += 4u;
    r->a[7] += 4u;                             /* 0x0AE506 rts */
    return 0;
}

/* ROM 0x0AC830: run pickup reward 0x0AE492 and bump category stat counter. */
static int h_0AC830(const f3mem_t *m, f3regs_t *r)
{
    static const uint16_t stat_off[12] = {
        0x6A85u, 0x6A89u, 0x6A88u, 0x6A86u, 0x0000u, 0x6A87u,
        0x6A86u, 0x6A87u, 0x6A84u, 0x6A84u, 0x6A84u, 0x6A84u
    };
    static const uint32_t stat_ret[12] = {
        0x000AC876u, 0x000AC882u, 0x000AC846u, 0x000AC86Au, 0u, 0x000AC85Eu,
        0x000AC86Au, 0x000AC85Eu, 0x000AC88Eu, 0x000AC88Eu, 0x000AC88Eu, 0x000AC88Eu
    };
    uint32_t a5 = r->a[5];
    uint16_t d3;

    push_long(m, r, 0x000AC834u);              /* 0x0AC830 bsr.w 0x0AE492 */
    if (h_0AE492(m, r) < 0)
        return -1;
    d3 = (uint16_t)r->d[3];                    /* 0x0AC834 */
    if (d3 < 12u) {
        push_long(m, r, 0x000AC83Au);          /* 0x0AC834 jsr ([$ac892,pc,d3.w*4]) */
        if (stat_off[d3] != 0u) {
            r->a[0] = a5 + stat_off[d3];
            push_long(m, r, stat_ret[d3]);     /* jsr 0x0B05E2 */
            h_0B05E2(m, r);
        }
        r->a[7] += 4u;                         /* rts from stat handler */
    }
    r->a[7] += 4u;                             /* 0x0AC83A rts */
    return 0;
}

/* ROM 0x0ACA12: expire item into state 0x0E and start vanish animation if category != 4. */
static int h_0ACA12(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a2 = 0x000AAA60u;
    uint16_t d3, d2;

    wr8(m, a4 + 1u, (uint8_t)(rd8(m, a4 + 1u) | 0x80u)); /* 0x0ACA12 */
    wr8(m, a4 + 0x0Eu, 0u);                    /* 0x0ACA18 */
    r->a[2] = a2;                              /* 0x0ACA1C */
    d3 = rd16(m, a4 + 0x22u);                  /* 0x0ACA20 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;
    d2 = rd16(m, a2 + (uint32_t)(int32_t)(int16_t)d3 * 8u + 6u); /* 0x0ACA24 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    if (d2 != 4u) {                            /* 0x0ACA28 cmpi.w #4,d2 ; beq */
        r->d[2] &= 0xFFFF0000u;                /* 0x0ACA2E clr.w d2 */
        push_long(m, r, 0x000ACA34u);          /* 0x0ACA30 bsr.w 0x0ABE70 */
        if (h_0ABE70(m, r) < 0)
            return -1;
    }
    wr8(m, a4 + 0x24u, 0x0Eu);                 /* 0x0ACA34 */
    r->a[7] += 4u;                             /* 0x0ACA3A rts */
    return 0;
}

int Bb_0AC736(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t t = rd16(m, a4 + 0x26u);
    int d0;

    wr16(m, a4 + 0x26u, (uint16_t)(t - 1u));    /* 0x0AC736 subq.w #1,$26(a4) */
    if (t == 0u || rd16(m, a5 + 0x1B4u) < 0x3Cu || (rd8(m, a5 + 0x6A61u) & 0x01u)) /* 0x0AC73A-0x0AC74E */
        return h_0ACA12(m, r);
    /* Fall through to 0x0AC752 */
    if (rd8(m, a5 + 0x6CE4u) != 0u) {          /* 0x0AC752 */
        r->a[7] += 4u;                         /* 0x0AC7BE rts */
        return 0;
    }
    if (!(rd8(m, a4 + 2u) & 0x80u)) {          /* 0x0AC75A */
        r->a[7] -= 4u; wr32(m, r->a[7], a4);   /* 0x0AC762 pea (a4) */
        push_long(m, r, 0x000AC76Au);          /* 0x0AC764 jsr 0x0431AE */
        if (Bb_0431AE(m, r) < 0)
            return -1;
        r->a[7] += 4u;                         /* 0x0AC76A */
        wr8(m, a4 + 0x25u, (uint8_t)(rd8(m, a4 + 0x25u) & ~0x01u)); /* 0x0AC76E */
        r->a[7] += 4u;                         /* 0x0AC7BE rts */
        return 0;
    }
    for (d0 = 1; d0 >= 0; d0--) {              /* 0x0AC776..0x0AC7BA */
        uint32_t a1;
        uint16_t d1;

        wr8(m, a5 + 0x6CE7u, (uint8_t)d0);     /* 0x0AC77A */
        if (rd8(m, a5 - 0x3280u + (uint32_t)d0) != 2u) /* 0x0AC77E */
            continue;
        a1 = rd32(m, 0x000AC7C0u + (uint32_t)d0 * 4u); /* 0x0AC788 */
        r->a[1] = a1;
        {
            uint16_t x4 = rd16(m, a4 + 6u), x1 = rd16(m, a1 + 6u);
            d1 = (uint16_t)(x4 - x1);
            if (x4 < x1)
                d1 = (uint16_t)-d1;
        }
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        if (d1 >= 3u)
            continue;
        {
            uint16_t y4 = rd16(m, a4 + 0x0Au), y1 = rd16(m, a1 + 0x0Au);
            d1 = (uint16_t)(y4 - y1);
            if (y4 < y1)
                d1 = (uint16_t)-d1;
        }
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        if (d1 >= 2u)
            continue;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)d0;
        wr8(m, a4 + 0x25u, (uint8_t)((rd8(m, a4 + 0x25u) & ~0x06u) | (((uint8_t)d0 & 3u) << 1)));
        return h_0AC830(m, r);                 /* 0x0AC7B8 bra.b 0x0AC830 */
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu; /* 0x0AC7BA */
    r->a[7] += 4u;                             /* 0x0AC7BE rts */
    return 0;
}
