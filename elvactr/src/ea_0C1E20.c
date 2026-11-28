/* ROM 0x0C1E20: choose the next elevator-step animation and refresh its collision geometry. */
#include "ea_auto.h"

/* 0x0BFA46: unpack a corner into the caller's stack argument slots. */
static void unpack_corner(const f3mem_t *m, f3regs_t *r)
{
    push_movem(m, r, 0x0107u);
    uint32_t sp = r->a[7];
    uint32_t cell = rd32(m, sp + 0x14u);
    int16_t side = (int16_t)rd16(m, sp + 0x18u);
    uint16_t mirrored = rd16(m, sp + 0x1Au);
    int16_t x = 0, y = 0;
    if (side >= 0) {
        if (side <= 3 && mirrored)
            side ^= 1;
        uint16_t packed = rd16(m, cell + 10u + 2u * (uint16_t)side);
        x = (int8_t)(packed >> 8);
        y = (int8_t)packed;
    }
    if (mirrored) {                                /* 0x0BFA72 */
        uint16_t width = rd16(m, rd32(m, cell) + 2u);
        x = (int16_t)(((width + 1u) << 4) - 1u - x);
    }
    wr16(m, sp + 0x14u, (uint16_t)x);              /* 0x0BFA88 */
    wr16(m, sp + 0x16u, (uint16_t)y);
    r->d[0] = rd32(m, sp);
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->a[0] = rd32(m, sp + 12u);
    r->a[7] = sp + 20u;
}

/* 0x0BFAA6: push the three arguments before calling the corner decoder. */
static void call_corner(const f3mem_t *m, f3regs_t *r, uint32_t ret,
                        uint32_t cell, uint16_t side, uint16_t mirror)
{
    push_word(m, r, mirror);
    push_word(m, r, side);
    push_long(m, r, cell);
    push_long(m, r, ret);
    unpack_corner(m, r);
}

/* 0x0BFA96: refresh all five collision corners. */
static void refresh_corners(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    if (rd16(m, a4 + 0x80u)) {
        r->d[3] = rd32(m, a4 + 0x9Cu);
        r->d[4] = set_word(r->d[4], rd16(m, a4 + 0x6Au));
        for (unsigned side = 0; side < 5; ++side) {
            call_corner(m, r, 0x0BFAB4u + 24u * side, r->d[3], (uint16_t)side,
                        (uint16_t)r->d[4]);
            wr16(m, a4 + 0xD2u + 4u * side, rd16(m, r->a[7]));
            r->a[7] += 2u;
            wr16(m, a4 + 0xD4u + 4u * side, rd16(m, r->a[7]));
            r->a[7] += 6u;
        }
    }
    r->a[7] += 4u;
}

/* 0x0C0508 / 0x0C055A: decode a corner and clamp its horizontal coordinate. */
static void clamped_corner(const f3mem_t *m, f3regs_t *r, uint32_t ret, uint16_t side)
{
    uint32_t a4 = r->a[4];
    call_corner(m, r, ret, rd32(m, a4 + 0x9Cu), side, rd16(m, a4 + 0x6Au));
    int16_t x = (int16_t)rd16(m, r->a[7]);
    r->d[1] = set_word(r->d[1], rd16(m, r->a[7] + 2u));
    r->a[7] += 8u;
    int16_t lo = (int16_t)rd16(m, a4 + 0xE6u);
    int16_t other_lo = (int16_t)rd16(m, a4 + 0xEEu);
    if (other_lo < lo)
        lo = other_lo;
    if (x < lo)
        x = lo;
    int16_t hi = (int16_t)rd16(m, a4 + 0xE8u);
    int16_t other_hi = (int16_t)rd16(m, a4 + 0xF0u);
    if (other_hi > hi)
        hi = other_hi;
    if (x > hi)
        x = hi;
    r->d[0] = set_word(r->d[0], (uint16_t)x);
    r->d[2] = set_word(r->d[2], (uint16_t)hi);
}

/* 0x0C04A2: refresh the two collision points. */
static void refresh_collision(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t cell = rd32(m, a4 + 0x9Cu);
    uint16_t mirror = rd16(m, a4 + 0x6Au);
    if (rd16(m, rd32(m, a4 + 0x72u) + 12u)) {
        /* 0x0C04AC: compute a midpoint from the packed cell geometry. */
        uint32_t a0 = cell + 0x1Cu;
        int16_t right = (int8_t)rd8(m, a0 + 1u);
        int16_t x = (int16_t)(((int8_t)rd8(m, a0) + right) >> 1);
        uint16_t y = (uint16_t)(int16_t)(int8_t)rd8(m, a0 + 3u);
        r->a[0] = a0 + 4u;
        if (mirror) {
            r->a[0] = rd32(m, cell);
            right = (int16_t)(((rd16(m, r->a[0] + 2u) + 1u) << 4) - 1u);
            x = (int16_t)(right - x);
        }
        r->d[0] = set_word(r->d[0], (uint16_t)x);
        r->d[1] = set_word(r->d[1], (uint16_t)right);
        r->d[2] = set_word(r->d[2], y);
        wr16(m, a4 + 0x8Eu, (uint16_t)x);
        wr16(m, a4 + 0x90u, y);
        wr16(m, a4 + 0x92u, (uint16_t)x);
        wr16(m, a4 + 0x94u, y);
    } else {
        /* 0x0C04F0: use the cell's side and then D4 for the second point. */
        uint16_t side = rd16(m, cell + 8u);
        if (side <= 3u && mirror)
            side ^= 1u;
        r->d[3] = set_word(r->d[3], side);
        clamped_corner(m, r, 0x0C0518u, side);
        wr16(m, a4 + 0x8Eu, (uint16_t)r->d[0]);
        wr16(m, a4 + 0x90u, (uint16_t)r->d[1]);
        if ((uint16_t)r->d[4] <= 3u) {
            r->d[4] ^= 1u;
            clamped_corner(m, r, 0x0C056Au, (uint16_t)r->d[4]);
        }
        wr16(m, a4 + 0x92u, (uint16_t)r->d[0]);
        wr16(m, a4 + 0x94u, (uint16_t)r->d[1]);
    }
    r->a[7] += 4u;
}

/* 0x0C01AE..0x0C01D4: move.b (a0)+,dX ; ext.w dX ; swap dX ;
 * move.b (a0)+,dX ; ext.w dX - the long is (sext16 b_hi)<<16 | (sext16 b_lo). */
static uint32_t pack_sb(uint8_t b_hi, uint8_t b_lo)
{
    int16_t hi = (int16_t)((b_hi & 0x80u) ? (int)b_hi - 0x100 : (int)b_hi);
    int16_t lo = (int16_t)((b_lo & 0x80u) ? (int)b_lo - 0x100 : (int)b_lo);

    return ((uint32_t)(uint16_t)hi << 16) | (uint32_t)(uint16_t)lo;
}

static uint32_t swap32(uint32_t v)
{
    return (v << 16) | (v >> 16);
}

/* .w only: keep the high word, replace the low word. */
static uint32_t wneg(uint32_t d)
{
    return (d & 0xFFFF0000u) | (uint16_t)(0u - (d & 0xFFFFu));
}

static uint32_t wadd(uint32_t d, uint32_t v)
{
    return (d & 0xFFFF0000u) | (uint16_t)((d & 0xFFFFu) + (v & 0xFFFFu));
}

/* One easing step, e.g. 0x0C023A..0x0C0256:
 *   move.w src(a4),d0 ; [add.w $a0(a4),d0] ; sub.w dst(a4),d0 ; beq done
 *   bmi neg: asr.w #1,d0 ; add.w d0,dst(a4)
 *   pos    : neg.w d0 ; asr.w #1,d0 ; neg.w d0 ; add.w d0,dst(a4)
 * i.e. dst += diff rounded away from zero by one half; d0.w ends as that step. */
static uint32_t ease_word(const f3mem_t *m, uint32_t a4, uint32_t d0,
                          uint32_t src_off, uint32_t dst_off, uint16_t bias)
{
    uint16_t dst = rd16(m, a4 + dst_off);
    uint16_t diff = (uint16_t)((uint16_t)(rd16(m, a4 + src_off) + bias) - dst);
    uint16_t step = 0u;

    if (diff != 0u) {
        if ((diff & 0x8000u) == 0u)                       /* bmi not taken */
            step = (uint16_t)(((uint32_t)diff + 1u) / 2u); /* neg/asr/neg */
        else
            step = (uint16_t)(0u - (uint16_t)(((uint32_t)(0x10000u - diff) + 1u) / 2u));
        wr16(m, a4 + dst_off, (uint16_t)(dst + step));    /* add.w d0,dst(a4) */
    }
    return (d0 & 0xFFFF0000u) | step;
}

static int ease_target_box(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d4 = r->d[4];
    uint32_t a0 = r->a[0];

    /* 0x0C019E tst.w $80(a4) ; 0x0C01A2 beq.w $c023a - mode 0 keeps the
     * targets A4+0xE6..0xF4 as they are and goes straight to the easing. */
    if (rd16(m, a4 + 0x080u) != 0u) {
        /* 0x0C01A6 lea.l ([$9c,a4],$18),a0 - full-format memory indirect:
         * a0 = long (A4+0x9C) + word outer displacement 0x18. */
        a0 = rd32(m, a4 + 0x09Cu) + 0x18u;
        d0 = pack_sb(rd8(m, a0 + 0u), rd8(m, a0 + 1u)); /* 0x0C01AE..0x0C01B6 */
        d1 = pack_sb(rd8(m, a0 + 2u), rd8(m, a0 + 3u)); /* 0x0C01B8..0x0C01C0 */
        d2 = pack_sb(rd8(m, a0 + 4u), rd8(m, a0 + 5u)); /* 0x0C01C2..0x0C01CA */
        d3 = pack_sb(rd8(m, a0 + 6u), rd8(m, a0 + 7u)); /* 0x0C01CC..0x0C01D4 */
        a0 += 8u;                                       /* four (a0)+ pairs */

        /* 0x0C01D6 tst.w $6a(a4) ; 0x0C01DA beq.b $c0200 */
        if (rd16(m, a4 + 0x06Au) != 0u) {
            uint32_t p = rd32(m, rd32(m, a4 + 0x09Cu));          /* 0x0C01DC movea.l $9c(a4),a0 */
            a0 = p;
            /* d4 = ((word (a0+2)) + 1) << 4) - 1, word ops only */
            d4 = (d4 & 0xFFFF0000u) | (uint16_t)(rd16(m, p + 2u) + 1u); /* 0x0C01E2..0x0C01E6 */
            d4 = (d4 & 0xFFFF0000u) | (uint16_t)((uint16_t)(d4 & 0xFFFFu) << 4); /* 0x0C01E8 */
            d4 = (d4 & 0xFFFF0000u) | (uint16_t)((d4 & 0xFFFFu) - 1u); /* 0x0C01EA */
            /* 0x0C01EC..0x0C01FE: mirror d0/d2 inside a d4-sized cell */
            d0 = wadd(wneg(d0), d4);
            d2 = wadd(wneg(d2), d4);
            d0 = swap32(d0);
            d2 = swap32(d2);
            d0 = wadd(wneg(d0), d4);
            d2 = wadd(wneg(d2), d4);
        }
        wr32(m, a4 + 0x0E6u, d0);                       /* 0x0C0200 */
        wr32(m, a4 + 0x0EAu, d1);                       /* 0x0C0204 */
        wr32(m, a4 + 0x0EEu, d2);                       /* 0x0C0208 */
        wr32(m, a4 + 0x0F2u, d3);                       /* 0x0C020C */

        {
            uint16_t e2 = rd16(m, a4 + 0x0E2u);         /* 0x0C0210 move.w $e2(a4),d0 */
            uint16_t e4 = rd16(m, a4 + 0x0E4u);         /* 0x0C021E move.w $e4(a4),d1 */

            d0 = swap32((d0 & 0xFFFF0000u) | (uint16_t)(e2 - 3u)); /* 0x0C0214..0x0C0216 */
            d0 = (d0 & 0xFFFF0000u) | (uint16_t)(e2 + 3u);         /* 0x0C0218..0x0C021C */
            d1 = swap32((d1 & 0xFFFF0000u) | (uint16_t)(e4 - 6u)); /* 0x0C0222..0x0C0224 */
            d1 = (d1 & 0xFFFF0000u) | e4;                          /* 0x0C0226 */
        }
        wr32(m, a4 + 0x0F6u, d0);                       /* 0x0C022A */
        wr32(m, a4 + 0x0FAu, d1);                       /* 0x0C022E */
        wr32(m, a4 + 0x0FEu, d0);                       /* 0x0C0232 */
        wr32(m, a4 + 0x102u, d1);                       /* 0x0C0236 */
    }

    /* 0x0C023A..0x0C033A: eight half-distance steps, source A4+0xE6..0xF4
     * against the mirrored box A4+0xF6..0x104. */
    d0 = ease_word(m, a4, d0, 0x0E6u, 0x0F6u, 0u);      /* 0x0C023A */
    d0 = ease_word(m, a4, d0, 0x0E8u, 0x0F8u, 0u);      /* 0x0C025A */
    d0 = ease_word(m, a4, d0, 0x0EAu, 0x0FAu, 0u);      /* 0x0C027A */
    d0 = ease_word(m, a4, d0, 0x0ECu, 0x0FCu, 0u);      /* 0x0C029A */
    d0 = ease_word(m, a4, d0, 0x0EEu, 0x0FEu, 0u);      /* 0x0C02BA */
    d0 = ease_word(m, a4, d0, 0x0F0u, 0x100u, 0u);      /* 0x0C02DA */
    d0 = ease_word(m, a4, d0, 0x0F2u, 0x102u, 0u);      /* 0x0C02FA */
    d0 = ease_word(m, a4, d0, 0x0F4u, 0x104u, 0u);      /* 0x0C031A */

    /* 0x0C033A..0x0C03C6: the same step for the biased copy at A4+0x83E..0x844,
     * source A4+0xE6/E8/EE/F0 plus word $a0(a4). */
    d0 = ease_word(m, a4, d0, 0x0E6u, 0x83Eu, rd16(m, a4 + 0x0A0u)); /* 0x0C033A */
    d0 = ease_word(m, a4, d0, 0x0E8u, 0x840u, rd16(m, a4 + 0x0A0u)); /* 0x0C035E */
    d0 = ease_word(m, a4, d0, 0x0EEu, 0x842u, rd16(m, a4 + 0x0A0u)); /* 0x0C0382 */
    d0 = ease_word(m, a4, d0, 0x0F0u, 0x844u, rd16(m, a4 + 0x0A0u)); /* 0x0C03A6 */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->a[0] = a0;
    r->a[7] += 4u;                                      /* 0x0C03CA rts */
    return 0;
}

int Ea_0C1E20(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x0C1E20: save the old cell and choose an animation table. */
    wr16(m, a4 + 0xA8u, rd16(m, a4 + 0x6Au));
    wr32(m, a4 + 0xAAu, rd32(m, a4 + 0x9Cu));
    uint16_t index = rd16(m, a4 + 0x4Eu);
    r->d[0] = set_word(r->d[0], index);
    r->a[1] = rd32(m, 0x0C1E14u + (uint32_t)((int16_t)index * 4));
    if (rd16(m, a4 + 0x828u)) {                     /* 0x0C1E3A */
        wr16(m, a4 + 0xC6u, (uint16_t)(rd16(m, a4 + 0xC6u) - 1u));
        wr16(m, a4 + 0xA4u, (uint16_t)(rd16(m, a4 + 0xA4u) - 1u));
        wr16(m, a4 + 0x86u, 0xFFFFu);
        r->a[1] += 0x20u;
        r->d[0] = (int8_t)rd8(m, a4 + 0x827u) < 0 ? 0xFFFF0000u : 0x10000u;
        wr32(m, a4 + 0xC2u, rd32(m, a4 + 0xC2u) + r->d[0]);
    } else {                                       /* 0x0C1E62 */
        r->d[0] = (uint32_t)((int16_t)rd16(m, a4 + 0x82u) * 16);
        r->a[0] = rd32(m, rd32(m, a4 + 0x72u)) + (uint32_t)(int32_t)(int16_t)r->d[0];
        r->d[0] = rd32(m, r->a[0] + 12u) & 0x180u;
        if (r->d[0]) {
            r->a[1] += 0x10u;
            r->d[0] &= 0x100u;
            if (r->d[0])
                r->a[1] += 0x10u;
        }
    }

    /* 0x0C1E8E: apply facing and resolve the selected cell. */
    int negative = (int8_t)rd8(m, a4 + 0x827u) < 0;
    r->d[3] = negative ? 0xFFFF0000u : 0x10000u;
    wr32(m, a4 + 0xC2u, rd32(m, a4 + 0xC2u) + r->d[3]);
    uint16_t mirror = rd16(m, a4 + 0x6Au) ^ rd16(m, a4 + 0x7Cu);
    r->d[0] = set_word(r->d[0], mirror);
    wr16(m, a4 + 0x6Au, mirror);
    wr16(m, a4 + 0x7Cu, 0);
    uint16_t offset = (int8_t)rd8(m, a4 + 0x826u) < 0 ? 8u : 0u;
    r->d[1] = set_word(r->d[1], offset);
    if (!(negative ^ (mirror != 0)))
        offset += 4u;
    r->d[2] = set_word(r->d[2], offset);
    if ((int32_t)rd32(m, a4 + 0x52u) <= 0)
        r->a[1] += 0x30u;
    uint32_t record = rd32(m, r->a[1] + offset);   /* 0x0C1ED8 */
    wr32(m, a4 + 0x72u, record);
    wr32(m, a4 + 0x76u, rd32(m, record + 8u));
    wr16(m, a4 + 0x82u, 0);
    wr16(m, a4 + 0x7Au, 0);
    uint32_t cells = rd32(m, record);
    wr32(m, a4 + 0xAEu, cells);
    offset = (uint16_t)(rd16(m, a4 + 0xB2u) << 2);
    r->d[1] = set_word(r->d[1], offset);
    uint32_t cell = rd32(m, cells + (uint32_t)(int32_t)(int16_t)offset);
    r->a[0] = cell;
    wr32(m, a4 + 0x9Cu, cell);
    r->d[0] = set_word(r->d[0], (rd8(m, cell + 0x21u) & 0x20u) != 0);
    wr16(m, a4 + 0x7Cu, (uint16_t)(rd16(m, a4 + 0x7Cu) | r->d[0]));
    wr16(m, a4 + 0x84u, rd16(m, cell + 4u));
    wr16(m, a4 + 0x80u, 0xFFFFu);
    wr16(m, a4 + 0x7Eu, 0xFFFFu);
    wr16(m, a4 + 0x834u, 0);
    push_long(m, r, 0x0C1F2Cu);                     /* 0x0C1F28 */
    refresh_corners(m, r);
    push_long(m, r, 0x0C1F30u);
    if (rd16(m, a4 + 0x80u) && rd16(m, a4 + 0x6Au))
        ease_target_box(m, r); /* 0x0C01DC uses a memory-indirect width lookup. */
    else
        Ea_0C019E(m, r);
    push_long(m, r, 0x0C1F34u);
    refresh_collision(m, r);
    wr16(m, a4 + 0x828u, 0);
    r->a[7] += 4u;
    return 0;
}
