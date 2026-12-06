/* ROM 0x0ACB7E: item state 0x12 (falling): once y (+0xA) >= 0xD5 settle into
 * state 5 via 0x0ACB70; otherwise if +0x25 bit 0 is set dispatch pickup via
 * 0x0AC830, else fall by +2.0 px (+0x20000 to +0xA).
 * Stack fix: add 0x0A9E8C bsr 0x0A9E44 frame and 0x0AC834 jump-table + wrapper return pushes. */
#include "bb_auto.h"

/* ROM 0x005FE6: add long SP+4 to player SP+8 score A5+0x230+4p during play. */
static void h_005FE6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t p, d1;
    uint16_t d2;

    if (rd8(m, a5 - 0x326Bu) != 2u)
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

/* ROM 0x0A9E44: spawn score sparkle for item category D3 and player D1. */
static int h_0A9E44(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], a2 = r->a[2];
    int16_t d2 = (int16_t)(uint16_t)r->d[2];
    int16_t d3 = (int16_t)(uint16_t)r->d[3];
    uint16_t spk = rd16(m, 0x000A9EB4u + (uint32_t)(int32_t)d3 * 2u);

    r->d[5] = (r->d[5] & 0xFFFF0000u) | spk;   /* 0x0A9E44 */
    push_word(m, r, spk);                      /* 0x0A9E4A */
    push_word(m, r, rd16(m, a4 + 6u));         /* 0x0A9E4C */
    push_word(m, r, rd16(m, a4 + 0x0Au));      /* 0x0A9E50 */
    push_long(m, r, 0x000A9E5Au);              /* 0x0A9E54 jsr 0x0AFC24 */
    if (Bb_0AFC24(m, r) < 0)
        return -1;
    r->a[7] += 6u;                             /* 0x0A9E5A lea 6(a7),a7 */
    if (!(r->sr & 1u)) {                       /* 0x0A9E5E bcs 0x0A9E80 */
        uint32_t a1 = a5 - 0x36B8u + ((uint32_t)(uint16_t)r->d[1] << 7);
        uint16_t idx;
        wr16(m, r->a[3] + 4u, rd16(m, a2 + (uint32_t)(int32_t)d2 * 4u)); /* 0x0A9E60 */
        r->a[1] = a1;                          /* 0x0A9E66 */
        idx = (uint16_t)(rd16(m, a1 + 0x6Eu) + rd16(m, a1 + 0x66u)); /* 0x0A9E72-0x0A9E76 */
        r->d[5] = idx;
        wr8(m, r->a[3] + 0x0Eu, rd8(m, 0x000A9EA4u + (uint32_t)(int32_t)(int16_t)idx)); /* 0x0A9E7A */
    }
    r->a[7] += 4u;                             /* 0x0A9E80 rts */
    return 0;
}

/* ROM 0x0A9E82: spawn score sparkle and award points D2 to player D1. */
static int h_0A9E82(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = 0x000AA348u;
    int16_t d2 = (int16_t)(uint16_t)r->d[2];
    int16_t d3 = (int16_t)(uint16_t)r->d[3];
    uint32_t d5;

    r->a[2] = a2;                              /* 0x0A9E82 */
    if ((uint16_t)d3 != 4u) {                  /* 0x0A9E86-0x0A9E8A */
        push_long(m, r, 0x000A9E8Eu);          /* 0x0A9E8C bsr.b 0x0A9E44 */
        if (h_0A9E44(m, r) < 0)
            return -1;
    }
    d5 = rd16(m, a2 + (uint32_t)(int32_t)d2 * 4u + 2u); /* 0x0A9E8E-0x0A9E90 */
    r->d[5] = d5;
    push_word(m, r, (uint16_t)r->d[1]);        /* 0x0A9E94 */
    push_long(m, r, d5);                       /* 0x0A9E96 */
    push_long(m, r, 0x000A9E9Eu);              /* 0x0A9E98 jsr 0x005FE6 */
    h_005FE6(m, r);
    r->a[7] += 6u;                             /* 0x0A9E9E lea 6(a7),a7 */
    r->a[7] += 4u;                             /* 0x0A9EA2 rts */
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
    case 0u: case 1u: case 2u: case 3u: case 5u: case 6u:
        wr32(m, a4, 0u);
        r->a[7] += 4u;
        break;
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
    static const uint32_t ret_pc[12] = {
        0x000AC876u, 0x000AC882u, 0x000AC846u, 0x000AC86Au, 0u, 0x000AC85Eu,
        0x000AC86Au, 0x000AC85Eu, 0x000AC88Eu, 0x000AC88Eu, 0x000AC88Eu, 0x000AC88Eu
    };
    uint32_t a5 = r->a[5];
    uint16_t d3;

    push_long(m, r, 0x000AC834u);              /* 0x0AC830 bsr.w 0x0AE492 */
    if (h_0AE492(m, r) < 0)
        return -1;
    d3 = (uint16_t)r->d[3];
    push_long(m, r, 0x000AC83Au);              /* 0x0AC834 jsr ([$ac892,pc,d3.w*4]) */
    if (d3 < 12u && stat_off[d3] != 0u) {
        r->a[0] = a5 + stat_off[d3];
        push_long(m, r, ret_pc[d3]);           /* per-entry jsr 0x0B05E2 */
        h_0B05E2(m, r);
    }
    r->a[7] += 4u;                             /* per-entry rts (pops 0x000AC83A) */
    r->a[7] += 4u;                             /* 0x0AC83A rts */
    return 0;
}

int Bb_0ACB7E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    if ((int16_t)rd16(m, a4 + 0x0Au) >= 0xD5) { /* 0x0ACB7E cmpi.w #$d5,$a(a4) ; bge */
        wr8(m, a4 + 2u, (uint8_t)(rd8(m, a4 + 2u) | 0x40u)); /* 0x0ACB70 */
        wr8(m, a4 + 0x24u, 5u);                /* 0x0ACB76 */
        r->a[7] += 4u;                         /* 0x0ACB7C rts */
        return 0;
    }
    if (rd8(m, a4 + 0x25u) & 0x01u) {          /* 0x0ACB86 bclr #0,$25(a4) ; bne */
        wr8(m, a4 + 0x25u, (uint8_t)(rd8(m, a4 + 0x25u) & ~0x01u));
        return h_0AC830(m, r);                 /* 0x0ACB8C bne.w 0x0AC830 */
    }
    wr32(m, a4 + 0x0Au, rd32(m, a4 + 0x0Au) + 0x00020000u); /* 0x0ACB90 */
    r->a[7] += 4u;                             /* 0x0ACB98 rts */
    return 0;
}
