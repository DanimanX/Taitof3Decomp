/* ROM 0x0AC7DA: item state 6: blink palette byte +0xE to 0x78 when (+0x26 % 60) < 3,
 * switch to state 0x0E via 0x0ACA12 if stage timer A5+0x1B4 < 0x3C, freeze bit 0
 * of A5+0x6A61 is set, or +0x26 underflows; otherwise run 0x0AC814 pickup/anim.
 * Round 3: 0x005FE6/0x0A9E82 write their call frames (movem.l d0-d1 and the
 * 0x0A9E8C bsr return), 0x0AE7D0/0x0AE7D8 push their 0x0AE7D4/0x0AE7DE
 * returns and 0x0AC830 pushes the stat stub's jsr return. */
#include "bb_auto.h"

/* ROM 0x005FE6: add long SP+4 to player SP+8 score A5+0x230+4p during play. */
static void h_005FE6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t p, d1;
    uint16_t d2;

    wr32(m, sp - 8u, r->d[0]);                 /* 0x005FE6 movem.l d0-d1,-(a7) */
    wr32(m, sp - 4u, r->d[1]);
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
    r->d[0] = rd32(m, sp - 8u);                /* 0x006034 movem.l (a7)+,d0-d1 */
    r->d[1] = rd32(m, sp - 4u);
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

/* ROM 0x0A9E82: spawn score sparkle and award points D2 to player D1. */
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
        push_long(m, r, 0x000A9E8Eu);          /* 0x0A9E8C bsr.b $a9e44 */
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
        r->a[7] += 4u;                         /* 0x0A9E80 rts (bsr frame) */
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

/* ROM 0x0AE492: process item pickup reward and SFX. */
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
    case 8u: {                                 /* 0x0AE7C8 */
        uint16_t sub = (uint16_t)(rd16(m, a4 + 0x22u) - 0xC8u);
        uint8_t cap = 0u, cur;
        r->d[3] = (r->d[3] & 0xFFFF0000u) | sub;
        if (sub == 0u) {
            /* 0x0AE7D0 bsr.w $ae7d8 ; 0x0AE7D8 jsr ([$ae82c,pc,d3.w*4]) */
            push_long(m, r, 0x000AE7D4u);
            push_long(m, r, 0x000AE7DEu);
            r->a[0] = a5 + 0x6A7Au; push_long(m, r, 0x000AE7FAu); h_0B05E2(m, r);
            r->a[7] += 8u;                         /* 0x0AE7DE rts ; 0x0AE7D4 clr.l (a4) ; rts */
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
        wr8(m, r->a[3] + (uint32_t)(int32_t)(int16_t)d1, cur);
        wr32(m, a4, 0u);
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

/* ROM 0x0AC830: run pickup reward 0x0AE492 and bump category stat counter. */
static int h_0AC830(const f3mem_t *m, f3regs_t *r)
{
    static const uint16_t stat_off[12] = {
        0x6A85u, 0x6A89u, 0x6A88u, 0x6A86u, 0x0000u, 0x6A87u,
        0x6A86u, 0x6A87u, 0x6A84u, 0x6A84u, 0x6A84u, 0x6A84u
    };
    uint32_t a5 = r->a[5];
    uint16_t d3;

    push_long(m, r, 0x000AC834u);
    if (h_0AE492(m, r) < 0)
        return -1;
    d3 = (uint16_t)r->d[3];
    if (d3 < 12u && stat_off[d3] != 0u) {
        /* return address of the stub's jsr 0x0B05E2 (0x0AC83C..0x0AC890) */
        static const uint32_t stub_ret[12] = {
            0x000AC876u, 0x000AC882u, 0x000AC846u, 0x000AC86Au, 0x000AC890u, 0x000AC85Eu,
            0x000AC86Au, 0x000AC85Eu, 0x000AC88Eu, 0x000AC88Eu, 0x000AC88Eu, 0x000AC88Eu
        };
        r->a[0] = a5 + stat_off[d3];
        push_long(m, r, 0x000AC83Au);          /* 0x0AC834 jsr ([$ac892,pc,d3.w*4]) */
        push_long(m, r, stub_ret[d3]);         /* stub's jsr 0x0B05E2 */
        h_0B05E2(m, r);
        r->a[7] += 4u;                         /* stub rts */
    }
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0ACA12: expire item into state 0x0E and start vanish animation if category != 4. */
static int h_0ACA12(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a2 = 0x000AAA60u;
    uint16_t d3, d2;

    wr8(m, a4 + 1u, (uint8_t)(rd8(m, a4 + 1u) | 0x80u));
    wr8(m, a4 + 0x0Eu, 0u);
    r->a[2] = a2;
    d3 = rd16(m, a4 + 0x22u);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;
    d2 = rd16(m, a2 + (uint32_t)(int32_t)(int16_t)d3 * 8u + 6u);
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    if (d2 != 4u) {
        r->d[2] &= 0xFFFF0000u;
        push_long(m, r, 0x000ACA34u);
        if (h_0ABE70(m, r) < 0)
            return -1;
    }
    wr8(m, a4 + 0x24u, 0x0Eu);
    r->a[7] += 4u;
    return 0;
}

int Bb_0AC7DA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t t0, quot, rem;
    uint16_t t;

    wr8(m, a4 + 0x0Eu, 0u);                    /* 0x0AC7DA */
    t0 = rd16(m, a4 + 0x26u);                  /* 0x0AC7DE-0x0AC7E0 */
    quot = t0 / 0x3Cu;                         /* 0x0AC7E4 divu.w #$3c,d0 */
    rem = t0 % 0x3Cu;                          /* 0x0AC7E8 swap d0 */
    r->d[0] = (quot << 16) | rem;
    if (rem < 3u)                              /* 0x0AC7EA-0x0AC7EE */
        wr8(m, a4 + 0x0Eu, 0x78u);             /* 0x0AC7F2 */
    if (rd16(m, a5 + 0x1B4u) < 0x3Cu || (rd8(m, a5 + 0x6A61u) & 0x01u)) /* 0x0AC7F8-0x0AC808 */
        return h_0ACA12(m, r);
    t = rd16(m, a4 + 0x26u);                   /* 0x0AC80C subq.w #1,$26(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)(t - 1u));
    if (t == 0u)                               /* 0x0AC810 bcs */
        return h_0ACA12(m, r);
    /* Fall through to 0x0AC814 */
    if (rd8(m, a4 + 0x25u) & 0x08u) {          /* 0x0AC814 */
        r->a[7] -= 4u; wr32(m, r->a[7], a4);
        push_long(m, r, 0x000AC824u);
        if (Bb_0431AE(m, r) < 0)
            return -1;
        r->a[7] += 4u;
    }
    if (rd8(m, a4 + 0x25u) & 0x01u) {          /* 0x0AC828 bclr #0,$25(a4) */
        wr8(m, a4 + 0x25u, (uint8_t)(rd8(m, a4 + 0x25u) & ~0x01u));
        return h_0AC830(m, r);                 /* 0x0AC830-0x0AC83A */
    }
    r->a[7] += 4u;                             /* 0x0AC83A rts */
    return 0;
}
