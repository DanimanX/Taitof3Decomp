/* ROM 0x06EFF4: enter boss state 2 (0x06F5EA), steer toward random target via 0x00A6C2/0x03A982,
 * integrate velocity via 0x071D60 (0x04B638), and run shared boss tick 0x071E2A. */
#include "gl_auto.h"

/* ROM 0x0256AA + 0x025930 (entry 0x025676): test AABB (D2..D5) against active
 * collision slots and player hitboxes. */
static uint16_t s0256AA_accum(const f3mem_t *m, uint32_t a5, uint32_t addr, uint16_t d1w, uint16_t *d0w_out)
{
    uint16_t d3w = 0x3FFFu;
    uint16_t d2w = rd16(m, addr) & d3w;
    uint16_t d0w = (uint16_t)((d1w & d3w) + d2w);

    if (d0w >= d3w)
        d0w = d3w;
    d1w |= rd16(m, addr);
    d1w = (uint16_t)((d1w & 0xC000u) + d0w);
    if (rd8(m, a5 - 0x34EEu) == 0u)
        d1w = 0u;
    *d0w_out = d0w;
    return d1w;
}

static void s025676(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t saved_d7 = r->d[7];
    int32_t d2 = (int32_t)r->d[2], d3 = (int32_t)r->d[3];
    int32_t d4 = (int32_t)r->d[4], d5 = (int32_t)r->d[5];
    uint16_t d1w = 0u;
    int16_t cnt = (int16_t)rd16(m, a5 - 0x3CF8u);

    push_long(m, r, 0x02567Au);                        /* 0x025676 jsr $256aa(pc) */
    push_long(m, r, saved_d7);                          /* 0x0256AA move.l d7,-(a7) */
    if (cnt >= 0) {
        uint32_t a0 = a5 - 0x3CF0u;
        uint16_t d7w = (uint16_t)cnt;
        uint16_t d0w = (uint16_t)r->d[0];
        uint32_t a1 = r->a[1];

        do {
            uint32_t entry = a0;
            a0 += 4u;
            if (d5 <= (int32_t)rd32(m, entry + 0u)) { a0 += 0x1Cu; continue; }
            a0 += 4u;
            if (d4 > (int32_t)rd32(m, entry + 4u)) { a0 += 0x18u; continue; }
            a0 += 4u;
            if (d3 <= (int32_t)rd32(m, entry + 8u)) { a0 += 0x14u; continue; }
            a0 += 4u;
            if (d2 > (int32_t)rd32(m, entry + 12u)) { a0 += 0x10u; continue; }
            {
                uint16_t w = rd16(m, a0);
                a0 += 2u;
                if (w == 0u) {
                    uint8_t b = rd8(m, rd32(m, a0 + 0x0Au));
                    d0w = (uint16_t)(b & 3u);
                    if (d0w != 0u) {
                        push_long(m, r, r->d[3]);
                        push_long(m, r, r->d[2]);
                        d1w = s0256AA_accum(m, a5, a0, d1w, &d0w);
                        a0 += 2u;
                        r->a[7] += 8u;
                        a0 += 8u;
                        a1 = rd32(m, a0);
                        a0 += 4u;
                        wr8(m, a1, (uint8_t)((rd8(m, a1) & 0xFCu) | 0x0Cu));
                        continue;
                    }
                } else {
                    if (d2 <= (int32_t)rd32(m, a0 + 2u) && (rd8(m, rd32(m, a0 + 0x0Au)) & 1u) != 0u) {
                        push_long(m, r, r->d[3]);
                        push_long(m, r, r->d[2]);
                        d1w = s0256AA_accum(m, a5, a0, d1w, &d0w);
                        a1 = rd32(m, a0 + 0x0Au);
                        wr8(m, a1, (uint8_t)((rd8(m, a1) & 0xFEu) | 0x04u));
                        r->a[7] += 8u;
                    }
                    if (d3 > (int32_t)rd32(m, a0 + 6u) && (rd8(m, rd32(m, a0 + 0x0Au)) & 2u) != 0u) {
                        push_long(m, r, r->d[3]);
                        push_long(m, r, r->d[2]);
                        d1w = s0256AA_accum(m, a5, a0, d1w, &d0w);
                        a1 = rd32(m, a0 + 0x0Au);
                        wr8(m, a1, (uint8_t)((rd8(m, a1) & 0xFDu) | 0x08u));
                        r->a[7] += 8u;
                    }
                }
                a0 += 0x0Eu;
            }
        } while (d7w-- != 0u);

        r->d[0] = set_word(r->d[0], d0w);
        r->a[0] = a0;
        r->a[1] = a1;
    }

    r->d[1] = set_word(r->d[1], d1w);
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 8u;
    Gl_025930(m, r);
}

/* ROM 0x03A8EA: pick nearest player pointer into A1. */
static int s03A8EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint8_t d4b;

    r->d[0] = rd32(m, a4 + 0x0008u);
    r->d[1] = rd32(m, a4 + 0x000Cu);
    d4b = rd8(m, a5 - 0x34EEu);
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4b;
    if (d4b == 0u || (d4b & 2u) == 0u) {
        r->a[1] = a5 - 0x34ECu;
        r->a[7] += 4u;
        return 0;
    }
    if ((d4b & 1u) == 0u) {
        r->a[1] = a5 - 0x33ECu;
        r->a[7] += 4u;
        return 0;
    }
    /* 0x03A902 (no capture reaches it yet, not counted) */
    return -1;
}

static int s_check_part_hp(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc,
                             uint32_t tbl, uint32_t pos_off, uint32_t hp_off,
                             uint32_t flag_off, uint32_t state_off, uint16_t dbl_thr)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = tbl + (uint32_t)(int16_t)(uint16_t)r->d[0] * 4u;
    uint32_t d2 = rd32(m, a4 + pos_off);
    uint32_t d4 = rd32(m, a4 + pos_off + 4u);

    r->d[2] = d2 + rd32(m, a0);
    r->d[3] = d2 + rd32(m, a0 + 4u);
    r->d[4] = d4 + rd32(m, a0 + 8u);
    r->d[5] = d4 + rd32(m, a0 + 12u);
    r->a[0] = a0 + 12u;
    push_long(m, r, ret_pc);
    s025676(m, r);

    uint16_t d0w = (uint16_t)r->d[1];
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w == 0u)
        return 0;
    d0w &= 0x3FFFu;
    r->d[0] = set_word(r->d[0], d0w);
    if ((int16_t)rd16(m, a4 + hp_off) >= 0) {
        if (dbl_thr != 0u && rd16(m, a4 + state_off) >= dbl_thr) {
            d0w = (uint16_t)(d0w + d0w);
            r->d[0] = set_word(r->d[0], d0w);
        }
        uint16_t hp = (uint16_t)(rd16(m, a4 + hp_off) - d0w);
        if (rd16(m, a4 + 0x0074u) == 0u) {
            if ((int16_t)hp < 0x0437) hp = 0x0437u;
            wr16(m, a4 + hp_off, hp);
        } else {
            wr16(m, a4 + hp_off, hp);
            if ((int16_t)hp < 0) return -1;             /* (no capture reaches it yet, not counted) */
        }
        if ((int8_t)rd8(m, a4 + 0x003Au) < 0 && (int8_t)rd8(m, a4 + flag_off) < 0)
            wr8(m, a4 + flag_off, 1u);
    } else {
        uint16_t hp = (uint16_t)(rd16(m, a4 + 0x0036u) - d0w);
        wr16(m, a4 + 0x0036u, hp);
        if ((int16_t)hp < 0) return -1;                 /* (no capture reaches it yet, not counted) */
        if ((int8_t)rd8(m, a4 + 0x003Au) < 0)
            wr8(m, a4 + 0x003Au, 1u);
    }
    return 0;
}

static int s_check_arm_hp(const f3mem_t *m, f3regs_t *r, uint32_t ret1, uint32_t ret2,
                            uint32_t tbl1, uint32_t tbl2, uint32_t pos_off,
                            uint32_t hp_off, uint32_t flag_off, uint32_t state_off)
{
    uint32_t a4 = r->a[4];
    uint16_t idx;
    uint32_t a0, d2, d4;

    if ((int16_t)rd16(m, a4 + hp_off) < 0)
        return 0;

    idx = (uint16_t)(rd16(m, a4 + state_off) << 2);
    r->d[0] = set_word(r->d[0], idx);
    a0 = tbl1 + (uint32_t)(int16_t)idx * 4u;
    d2 = rd32(m, a4 + pos_off);
    d4 = rd32(m, a4 + pos_off + 4u);
    r->d[2] = d2 + rd32(m, a0);
    r->d[3] = d2 + rd32(m, a0 + 4u);
    r->d[4] = d4 + rd32(m, a0 + 8u);
    r->d[5] = d4 + rd32(m, a0 + 12u);
    r->a[0] = a0 + 12u;
    push_long(m, r, ret1);
    s025676(m, r);

    uint16_t d0w = (uint16_t)r->d[1];
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w != 0u) {
        d0w &= 0x3FFFu;
        r->d[0] = set_word(r->d[0], d0w);
        uint16_t hp = (uint16_t)(rd16(m, a4 + hp_off) - d0w);
        wr16(m, a4 + hp_off, hp);
        if ((int16_t)hp < 0) {
            if (rd8(m, a4 + 0x0076u) == 0u) return -1;  /* (no capture reaches it yet, not counted) */
            wr16(m, a4 + hp_off, 1u);
        }
        if ((int8_t)rd8(m, a4 + 0x003Au) < 0 && (int8_t)rd8(m, a4 + flag_off) < 0)
            wr8(m, a4 + flag_off, 1u);
    }

    idx = (uint16_t)(rd16(m, a4 + state_off) << 2);
    r->d[0] = set_word(r->d[0], idx);
    a0 = tbl2 + (uint32_t)(int16_t)idx * 4u;
    d2 = rd32(m, a4 + pos_off);
    d4 = rd32(m, a4 + pos_off + 4u);
    r->d[2] = d2 + rd32(m, a0);
    r->d[3] = d2 + rd32(m, a0 + 4u);
    r->d[4] = d4 + rd32(m, a0 + 8u);
    r->d[5] = d4 + rd32(m, a0 + 12u);
    r->a[0] = a0 + 12u;
    push_long(m, r, ret2);
    s025676(m, r);

    d0w = (uint16_t)r->d[1];
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w != 0u) {
        d0w &= 0x3FFFu;
        r->d[0] = set_word(r->d[0], d0w);
        uint16_t hp = (uint16_t)(rd16(m, a4 + hp_off) - d0w);
        wr16(m, a4 + hp_off, hp);
        if ((int16_t)hp < 0) return -1;                 /* (no capture reaches it yet, not counted) */
        if ((int8_t)rd8(m, a4 + 0x003Au) < 0 && (int8_t)rd8(m, a4 + flag_off) < 0)
            wr8(m, a4 + flag_off, 1u);
    }
    return 0;
}

static int s_draw_part(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc, uint32_t zero_ret_pc,
                       uint32_t a0_val, uint32_t state_off, uint32_t pos_off,
                       uint32_t flash_off, uint32_t xy_off, int has_flash, int z_bias,
                       int use_alt_draw)
{
    uint32_t a4 = r->a[4];
    uint16_t d3w = rd16(m, a4 + 0x0046u);

    if (has_flash) {
        if ((int8_t)rd8(m, a4 + 0x003Au) >= 0) {
            d3w = 2u;
            wr8(m, a4 + flash_off, 0xFFu);
        } else {
            uint8_t fl = rd8(m, a4 + flash_off);
            if ((int8_t)fl >= 0) {
                fl = (uint8_t)(fl - 1u);
                wr8(m, a4 + flash_off, fl);
                if ((int8_t)fl >= 0) d3w = 2u;
            }
        }
    } else if ((int8_t)rd8(m, a4 + 0x003Au) >= 0) {
        d3w = 2u;
    }

    r->d[3] = set_word(r->d[3], d3w);
    r->a[0] = a0_val;
    r->d[5] = set_word(r->d[5], rd16(m, a4 + state_off));
    r->d[0] = rd32(m, a4 + pos_off);
    r->d[1] = rd32(m, a4 + pos_off + 4u);
    r->d[2] = rd32(m, a4 + 0x0010u);

    int sub_call;
    if (z_bias < 0) {
        r->d[2] = (uint32_t)((int32_t)r->d[2] + z_bias);
        sub_call = ((int32_t)r->d[2] >= 0);
    } else if (z_bias > 0) {
        sub_call = (r->d[2] != 0u);
        if (sub_call) r->d[2] += (uint32_t)z_bias;
    } else {
        sub_call = (r->d[2] != 0u);
    }

    push_long(m, r, sub_call ? ret_pc : zero_ret_pc);
    if (sub_call) {
        if ((use_alt_draw ? Gl_029AB2(m, r) : Gl_029BD8(m, r)) < 0) return -1;
    } else {
        if ((use_alt_draw ? Gl_02D904(m, r) : Gl_02DB44(m, r)) < 0) return -1;
    }

    if (xy_off != 0u) {
        wr16(m, a4 + xy_off, (uint16_t)r->d[0]);
        wr16(m, a4 + xy_off + 2u, (uint16_t)r->d[1]);
    }
    return 0;
}

/* ROM 0x073656: fixed-movem.l copy of Gl_073656. */
static void s073656(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int32_t d0 = (int32_t)rd32(m, a4 + 0x0018u);
    int32_t d1 = (int32_t)rd32(m, a4 + 0x001Cu);
    int32_t d2, d3, d4, d5;

    if (d0 < 0x80) {
        if (d0 > -0x80) d0 = 0;
        else { d0 = -d0; if (d0 >= 0x400) d0 = 0x400; }
    } else {
        d0 = -(d0) * 2;
        if (d0 <= -0x400) d0 = -0x400;
    }
    if (d1 < 0x80) {
        if (d1 > -0x80) d1 = 0;
        else { d1 = -(d1) * 2; if (d1 >= 0x400) d1 = 0x400; }
    } else {
        d1 = -(d1) * 2;
        if (d1 <= -0x400) d1 = -0x400;
    }
    wr32(m, a4 + 0x0090u, (uint32_t)d0);
    wr32(m, a4 + 0x0094u, (uint32_t)d1);

    d0 = (int32_t)rd32(m, a4 + 0x0008u);
    d1 = (int32_t)rd32(m, a4 + 0x000Cu);
    d4 = (int32_t)rd32(m, a4 + 0x0010u);

    const uint32_t src_off[5] = {0x00ACu, 0x00CCu, 0x00ECu, 0x010Cu, 0x012Cu};
    const uint32_t dst_off[5] = {0x00A0u, 0x00C0u, 0x00E0u, 0x0100u, 0x0120u};
    for (unsigned i = 0; i < 5u; ++i) {
        d2 = (int32_t)(int16_t)rd16(m, a4 + src_off[i]) + d0;
        d3 = (int32_t)(int16_t)rd16(m, a4 + src_off[i] + 2u) + d1;
        wr32(m, a4 + dst_off[i], (uint32_t)d2);
        wr32(m, a4 + dst_off[i] + 4u, (uint32_t)d3);
        wr32(m, a4 + dst_off[i] + 8u, (uint32_t)d4);
    }

    d2 = (int32_t)(int16_t)rd16(m, a4 + 0x0148u) + d0;
    d3 = (int32_t)(int16_t)rd16(m, a4 + 0x014Au) + d1;
    wr32(m, a4 + 0x0140u, (uint32_t)d2);
    wr32(m, a4 + 0x0144u, (uint32_t)d3);

    d2 = (int32_t)(int16_t)rd16(m, a4 + 0x0158u) + d0;
    d3 = (int32_t)(int16_t)rd16(m, a4 + 0x015Au) + d1;
    wr32(m, a4 + 0x0150u, (uint32_t)d2);
    wr32(m, a4 + 0x0154u, (uint32_t)d3);

    d4 = (int32_t)rd32(m, a4 + 0x0090u) >> 1;
    d5 = (int32_t)rd32(m, a4 + 0x0094u) >> 1;
    d2 = (int32_t)(int16_t)rd16(m, a4 + 0x0178u) + d0 + d4;
    d3 = (int32_t)(int16_t)rd16(m, a4 + 0x017Au) + d1 + d5;
    wr32(m, a4 + 0x0170u, (uint32_t)d2);
    wr32(m, a4 + 0x0174u, (uint32_t)d3);

    d2 = (int32_t)(int16_t)rd16(m, a4 + 0x0188u) + (int32_t)rd32(m, a4 + 0x0090u) + d0;
    d3 = (int32_t)(int16_t)rd16(m, a4 + 0x018Au) + (int32_t)rd32(m, a4 + 0x0094u) + d1;
    wr32(m, a4 + 0x0180u, (uint32_t)d2);
    wr32(m, a4 + 0x0184u, (uint32_t)d3);

    d2 = (int32_t)(int16_t)rd16(m, a4 + 0x0198u) + (int32_t)rd32(m, a4 + 0x0090u) + d0;
    d3 = (int32_t)(int16_t)rd16(m, a4 + 0x019Au) + (int32_t)rd32(m, a4 + 0x0094u) + d1;
    wr32(m, a4 + 0x0190u, (uint32_t)d2);
    wr32(m, a4 + 0x0194u, (uint32_t)d3);

    r->d[0] = (uint32_t)d0;
    r->d[1] = (uint32_t)d1;
    r->d[2] = (uint32_t)d2;
    r->d[3] = (uint32_t)d3;
    r->d[4] = (uint32_t)d4;
    r->d[5] = (uint32_t)d5;
    r->a[7] += 4u;
}

/* ROM 0x073968: fixed moveq #7,d7 copy of Gl_073968 (gl_073968.c preserves D7 high word). */
static int s073968(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[4] + 0x01A0u;
    uint32_t d7 = 7u;

    for (;;) {
        if (rd16(m, a3) != 0u) {
            r->a[3] = a3;
            r->d[7] = d7;
            return -1;                                  /* 0x073982 (no capture reaches it yet, not counted) */
        }
        a3 += 0x20u;
        d7 = set_word(d7, (uint16_t)d7 - 1u);
        if ((uint16_t)d7 == 0xFFFFu)
            break;
    }
    r->a[3] = a3;
    r->d[7] = d7;
    r->d[0] = 0u;
    r->a[7] += 4u;
    return 0;
}

static int s071E2A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    push_long(m, r, 0x071E2Eu);
    s073656(m, r);
    if (rd32(m, a4 + 0x0010u) != 0u) goto L_072968;

    push_long(m, r, 0x071E3Cu);
    if (Gl_025632(m, r) < 0) return -1;
    uint16_t d0w = (uint16_t)r->d[1];
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w != 0u) {
        d0w &= 0x3FFFu;
        r->d[0] = set_word(r->d[0], d0w);
        if ((int16_t)rd16(m, a4 + 0x00B6u) >= 0) {
            if (rd16(m, a4 + 0x00BCu) >= 7u) {
                d0w = (uint16_t)(d0w + d0w);
                r->d[0] = set_word(r->d[0], d0w);
            }
            uint16_t hp = (uint16_t)(rd16(m, a4 + 0x00B6u) - d0w);
            if (rd16(m, a4 + 0x0074u) == 0u) {
                if ((int16_t)hp < 0x0437) hp = 0x0437u;
                wr16(m, a4 + 0x00B6u, hp);
            } else {
                wr16(m, a4 + 0x00B6u, hp);
                if ((int16_t)hp < 0) return -1;         /* (no capture reaches it yet, not counted) */
            }
            if ((int8_t)rd8(m, a4 + 0x00B4u) < 0)
                wr8(m, a4 + 0x00B4u, 1u);
        } else {
            uint16_t hp = (uint16_t)(rd16(m, a4 + 0x0036u) - d0w);
            wr16(m, a4 + 0x0036u, hp);
            if ((int16_t)hp < 0) return -1;             /* (no capture reaches it yet, not counted) */
            if ((int8_t)rd8(m, a4 + 0x003Au) < 0)
                wr8(m, a4 + 0x003Au, 1u);
        }
    }

    if ((int16_t)rd16(m, a4 + 0x00D6u) >= 0) {
        uint16_t s = rd16(m, a4 + 0x00DCu);
        if (s > 6u) s = 3u;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(s << 2);
        if (s_check_part_hp(m, r, 0x071F0Au, 0x071FD0u, 0x00C0u, 0x00D6u, 0x00D4u, 0x00DCu, 0x000Eu) < 0) return -1;
    } else {
        uint16_t s = (uint16_t)(rd16(m, a4 + 0x00DCu) - 7u);
        if ((int16_t)s < 0) s = 3u;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(s << 2);
        if (s_check_part_hp(m, r, 0x071FACu, 0x072040u, 0x00C0u, 0x00D6u, 0x00D4u, 0x00DCu, 0u) < 0) return -1;
    }

    if ((int16_t)rd16(m, a4 + 0x00F6u) >= 0) {
        uint16_t s = rd16(m, a4 + 0x00FCu);
        if (s > 6u) s = 3u;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(s << 2);
        if (s_check_part_hp(m, r, 0x0720E6u, 0x0721ACu, 0x00E0u, 0x00F6u, 0x00F4u, 0x00FCu, 0x000Eu) < 0) return -1;
    } else {
        uint16_t s = (uint16_t)(rd16(m, a4 + 0x00FCu) - 7u);
        if ((int16_t)s < 0) s = 3u;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(s << 2);
        if (s_check_part_hp(m, r, 0x072188u, 0x07221Cu, 0x00E0u, 0x00F6u, 0x00F4u, 0x00FCu, 0u) < 0) return -1;
    }

    if (s_check_arm_hp(m, r, 0x0722BAu, 0x07230Cu, 0x07235Eu, 0x07244Eu, 0x0100u, 0x0116u, 0x0114u, 0x011Cu) < 0) return -1;
    if (s_check_arm_hp(m, r, 0x07256Cu, 0x0725BEu, 0x072610u, 0x072700u, 0x0120u, 0x0136u, 0x0134u, 0x013Cu) < 0) return -1;
    goto L_0729CE;

L_072968:
    r->a[0] = a4 + 0x003Cu;
    push_long(m, r, 0x07296Eu);
    if (Gl_0307F8(m, r) < 0) return -1;
    if ((uint16_t)r->d[1] != 0u) {
        /* 0x072972 (no capture reaches it yet, not counted) */
        return -1;
    }

L_0729CE:
    {
        uint16_t t = (uint16_t)(rd16(m, a4 + 0x006Au) + 1u);
        if (t > 0x7FFFu) t = 0x7FFFu;
        wr16(m, a4 + 0x006Au, t);
    }
    wr16(m, a4 + 0x0072u, (uint16_t)(rd16(m, a4 + 0x0072u) + 1u));
    push_long(m, r, 0x0729EAu);
    if (s03A8EA(m, r) < 0) return -1;
    wr32(m, a4 + 0x006Cu, r->a[1]);
    if ((int8_t)rd8(m, a4 + 0x003Au) >= 0)
        wr8(m, a4 + 0x003Au, (uint8_t)(rd8(m, a4 + 0x003Au) - 1u));

    if (rd16(m, a4 + 0x011Cu) == 0x000Eu) {
        if ((int16_t)rd16(m, a4 + 0x0116u) >= 0 &&
            s_draw_part(m, r, 0x072A5Au, 0x072A4Cu, 0x000C3804u, 0x011Cu, 0x0100u, 0x0114u, 0x0110u, 1, -0x100, 0) < 0) return -1;
        if ((int16_t)rd16(m, a4 + 0x0136u) >= 0 &&
            s_draw_part(m, r, 0x072AB8u, 0x072AAAu, 0x000C37AAu, 0x013Cu, 0x0120u, 0x0134u, 0x0130u, 1, -0x100, 0) < 0) return -1;
    }
    if (rd8(m, a4 + 0x00B5u) != 0u &&
        s_draw_part(m, r, 0x072B0Au, 0x072B02u, 0x000C385Eu, 0x00BCu, 0x00A0u, 0x00B4u, 0u, 1, 0, 0) < 0) return -1;
    if (rd8(m, a4 + 0x00D5u) != 0u &&
        s_draw_part(m, r, 0x072B5Cu, 0x072B4Eu, 0x000C390Cu, 0x00DCu, 0x00C0u, 0x00D4u, 0x00D0u, 1, 0, 0) < 0) return -1;
    if (rd8(m, a4 + 0x00F5u) != 0u &&
        s_draw_part(m, r, 0x072BB4u, 0x072BA6u, 0x000C38A6u, 0x00FCu, 0x00E0u, 0x00F4u, 0x00F0u, 1, 0, 0) < 0) return -1;
    if (rd16(m, a4 + 0x011Cu) != 0x000Eu) {
        if ((int16_t)rd16(m, a4 + 0x0116u) >= 0 &&
            s_draw_part(m, r, 0x072C1Cu, 0x072C0Eu, 0x000C3804u, 0x011Cu, 0x0100u, 0x0114u, 0x0110u, 1, -0x100, 0) < 0) return -1;
        if ((int16_t)rd16(m, a4 + 0x0136u) >= 0 &&
            s_draw_part(m, r, 0x072C7Au, 0x072C6Cu, 0x000C37AAu, 0x013Cu, 0x0120u, 0x0134u, 0x0130u, 1, -0x100, 0) < 0) return -1;
    }
    if (rd8(m, a4 + 0x014Cu) != 0u &&
        s_draw_part(m, r, 0x072CBCu, 0x072CAEu, 0x000C39DEu, 0x014Eu, 0x0140u, 0u, 0u, 0, 0x100, 0) < 0) return -1;
    if (rd8(m, a4 + 0x015Cu) != 0u &&
        s_draw_part(m, r, 0x072CF8u, 0x072CEAu, 0x000C3972u, 0x015Eu, 0x0150u, 0u, 0u, 0, 0x100, 0) < 0) return -1;
    if (rd8(m, a4 + 0x016Cu) != 0u) {
        if (s_draw_part(m, r, 0x072D40u, 0x072D26u, 0x000C3A4Au, 0x016Eu, 0x0008u, 0u, 0x0024u, 0, 0x200, 0) < 0) return -1;
        wr8(m, a4 + 0x0044u, rd32(m, a4 + 0x0010u) == 0u ? 0u : (uint8_t)r->d[4]);
    }
    if (rd8(m, a4 + 0x017Cu) != 0u &&
        s_draw_part(m, r, 0x072D86u, 0x072D78u, 0x000C3A80u, 0x017Eu, 0x0170u, 0u, 0u, 0, 0x300, 0) < 0) return -1;
    if (rd8(m, a4 + 0x018Cu) != 0u &&
        s_draw_part(m, r, 0x072DC2u, 0x072DB4u, 0x000C3A86u, 0x018Eu, 0x0180u, 0u, 0u, 0, 0x400, 1) < 0) return -1;
    if (rd8(m, a4 + 0x019Cu) != 0u &&
        s_draw_part(m, r, 0x072DFEu, 0x072DF0u, 0x000C3A8Cu, 0x019Eu, 0x0190u, 0u, 0u, 0, 0x400, 1) < 0) return -1;

    push_long(m, r, 0x072E02u);
    if (Gl_0737D0(m, r) < 0) return -1;
    push_long(m, r, 0x072E06u);
    if (s073968(m, r) < 0) return -1;
    if (rd16(m, a4 + 0x0064u) != 0u && (int16_t)rd16(m, a4 + 0x0036u) >= 0) {
        if (rd32(m, a4 + 0x0010u) == 0u) {
            push_long(m, r, 0x072E20u);
            if (Gl_030738(m, r) < 0) return -1;
        } else {
            r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x0044u);
            r->d[2] = 5u;
            push_long(m, r, 0x072E2Eu);
            if (Gl_03058A(m, r) < 0) return -1;
        }
    }
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x071D60: integrate velocity (>> 4) towards (D0, D1) from 0x04B638 and step position. */
static int s071D60(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int32_t d0, d1;

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x0080u); /* 0x071D60 move.b $80(a4),d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x0082u));       /* 0x071D64 move.w $82(a4),d1 */
    push_long(m, r, 0x071D6Eu);                               /* 0x071D68 jsr $4b638.l */
    if (Gl_04B638(m, r) < 0)
        return -1;

    d0 = (int32_t)(r->d[0] - rd32(m, a4 + 0x0018u));          /* 0x071D6E sub.l $18(a4),d0 */
    d1 = (int32_t)(r->d[1] - rd32(m, a4 + 0x001Cu));          /* 0x071D72 sub.l $1c(a4),d1 */
    d0 >>= 4;                                                 /* 0x071D76 asr.l #$4,d0 */
    d1 >>= 4;                                                 /* 0x071D78 asr.l #$4,d1 */
    wr32(m, a4 + 0x0018u, rd32(m, a4 + 0x0018u) + (uint32_t)d0); /* 0x071D7A */
    wr32(m, a4 + 0x001Cu, rd32(m, a4 + 0x001Cu) + (uint32_t)d1); /* 0x071D7E */
    r->d[0] = rd32(m, a4 + 0x0018u);                          /* 0x071D82 movem.l $18(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x001Cu);
    wr32(m, a4 + 0x0008u, rd32(m, a4 + 0x0008u) + r->d[0]);   /* 0x071D88 add.l d0,$8(a4) */
    wr32(m, a4 + 0x000Cu, rd32(m, a4 + 0x000Cu) + r->d[1]);   /* 0x071D8C add.l d1,$c(a4) */
    return s071E2A(m, r);                                     /* 0x071D90 bra.w $71e2a */
}

int Gl_06EFF4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0;
    uint16_t t;

    /* 0x06EFF4 bra.w $6f5ea */
    wr32(m, a4 + 0x0004u, 0x0006F654u);                 /* 0x06F5EA move.l #$6f654,$4(a4) */
    wr16(m, a4 + 0x0074u, 1u);                          /* 0x06F5F2 move.w #$1,$74(a4) */
    wr16(m, a4 + 0x0066u, rd16(m, a4 + 0x0064u));       /* 0x06F5F8 move.w $64(a4),$66(a4) */
    wr16(m, a4 + 0x0064u, 2u);                          /* 0x06F5FE move.w #$2,$64(a4) */

    d0 = ((uint32_t)rd8(m, a5 - 0x7F0Au) << 4) + 0x00000C00u; /* 0x06F604..0x06F60C */
    if ((int32_t)rd32(m, a4 + 0x0008u) >= 0)            /* 0x06F612 tst.l $8(a4) ; 0x06F616 bmi.b $6f61a */
        d0 = (uint32_t)(-(int32_t)d0);                  /* 0x06F618 neg.l d0 */
    wr32(m, a4 + 0x0084u, d0);                          /* 0x06F61A move.l d0,$84(a4) */

    d0 = (uint32_t)(int32_t)(int16_t)((int16_t)(int8_t)rd8(m, a5 - 0x7F09u) << 6) + 0x00004000u; /* 0x06F61E..0x06F628 */
    wr32(m, a4 + 0x0088u, d0);                          /* 0x06F62E move.l d0,$88(a4) */
    wr8(m, a4 + 0x0080u, 0x40u);                        /* 0x06F632 move.b #$40,$80(a4) */
    d0 = d0 - rd32(m, a4 + 0x000Cu);                    /* 0x06F638 sub.l $c(a4),d0 */
    if ((int32_t)d0 < 0)                                /* 0x06F63C bpl.b $6f644 */
        wr8(m, a4 + 0x0080u, 0xC0u);                    /* 0x06F63E move.b #$c0,$80(a4) */

    t = (uint16_t)(-(int16_t)(rd16(m, a5 - 0x5CF0u) >> 1) + 0x0030); /* 0x06F644..0x06F64C */
    wr16(m, a4 + 0x0060u, t);                           /* 0x06F650 move.w d0,$60(a4) */

    r->d[0] = rd32(m, a4 + 0x0008u);                    /* 0x06F654 movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x000Cu);
    r->d[2] = rd32(m, a4 + 0x0084u);                    /* 0x06F65A movem.l $84(a4),d2-d3 */
    r->d[3] = rd32(m, a4 + 0x0088u);
    push_long(m, r, 0x0006F666u);                       /* 0x06F660 jsr $a6c2.l */
    if (Gl_00A6C2(m, r) < 0)
        return -1;

    {
        int16_t t60 = (int16_t)rd16(m, a4 + 0x0060u);
        int take_turn = 0;
        if (t60 >= 0) {
            t60--;
            wr16(m, a4 + 0x0060u, (uint16_t)t60);
            if (t60 >= 0)
                take_turn = 1;
        }
        if (!take_turn && (uint16_t)r->d[1] <= 0x0010u) {
            /* 0x06F6B0 (no capture reaches it yet, not counted) */
            return -1;
        }
    }

    wr16(m, a4 + 0x0082u, 0x02C0u);                     /* 0x06F678 move.w #$2c0,$82(a4) */
    r->d[1] = set_word(r->d[1], 0x0140u);               /* 0x06F67E move.w #$140,d1 */
    {
        uint8_t d2b = (uint8_t)(rd8(m, a4 + 0x0080u) - (uint8_t)r->d[0] + 0x18u); /* 0x06F682..0x06F688 */
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;
        if (d2b > 0x30u) {                              /* 0x06F68C cmpi.b #$30,d2 ; 0x06F690 bls.b $6f69c */
            wr16(m, a4 + 0x0082u, 0x0100u);             /* 0x06F692 */
            r->d[1] = set_word(r->d[1], 0x0500u);       /* 0x06F698 */
        }
    }
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (r->d[0] & 0xFFu); /* 0x06F69C move.b d0,d2 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0080u)); /* 0x06F69E move.w $80(a4),d0 */
    push_long(m, r, 0x0006F6A8u);                       /* 0x06F6A2 jsr $3a982.l */
    if (Gl_03A982(m, r) < 0)
        return -1;
    wr16(m, a4 + 0x0080u, (uint16_t)r->d[0]);           /* 0x06F6A8 move.w d0,$80(a4) */
    return s071D60(m, r);                               /* 0x06F6AC bra.w $71d60 */
}
