/* ROM 0x0705A4: boss phase 5 handler (radial burst / tracking turn), entering shared boss update epilogue at 0x071E2A. */
#include "gl_auto.h"

/* 0x009E4E: signed cosine table lookup on D0.b -> D0.l */
static void s009E4E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0x00FFu);
    r->a[0] = 0x00009EF6u;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[0] + (uint32_t)idx * 2u);
    r->a[7] += 4u;
}

/* 0x009E5E: signed sine table lookup on D0.b -> D0.l */
static void s009E5E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0x00FFu);
    r->a[0] = 0x00009F76u;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[0] + (uint32_t)idx * 2u);
    r->a[7] += 4u;
}

/* 0x03C830: spawn aimed bullet/effect slot via 0x03C61C, returns 1 if A1 != 0, 0 if A1 == 0. */
static int s03C830(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d4w;
    int16_t speed;
    uint8_t angle;
    int32_t v;

    /* 0x03C830 jsr $3c61c(pc) */
    push_long(m, r, 0x0003C834u);
    if (Gl_03C61C(m, r) < 0)
        return -1;
    if (r->a[1] == 0u) {
        /* 0x03C642 popped 03C830's return address directly to caller */
        r->a[7] += 4u;
        return 0;
    }

    /* 0x03C834..0x03C83E */
    d4w = (uint16_t)(((r->d[4] & 0x0003u) << 4) + rd16(m, a5 - 0x5CF0u));
    speed = (int16_t)rd16(m, 0x0003C59Cu + (uint32_t)(int32_t)(int16_t)d4w * 2u);
    r->d[4] = set_word(r->d[4], (uint16_t)speed);

    /* 0x03C844 tst.b -$34ef(a5) ; 0x03C848 beq.w $3c87a */
    if (rd8(m, a5 - 0x34EFu) == 0u) {
        /* 0x03C87A (no capture reaches it yet, not counted) */
        wr32(m, r->a[1], 0xFFFFFFFFu);
        r->a[1] = 0u;
        r->a[7] += 4u;
        return 0;
    }

    /* 0x03C84C..0x03C872 */
    angle = (uint8_t)r->d[5];
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | angle;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | angle;
    push_long(m, r, 0x0003C856u);
    s009E5E(m, r);
    v = (int32_t)(int16_t)r->d[0] * (int32_t)speed;
    v <<= 6;
    v = (int32_t)(int16_t)((uint32_t)v >> 16);
    wr32(m, r->a[1] + 0x0014u, (uint32_t)v);

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | angle;
    push_long(m, r, 0x0003C86Au);
    s009E4E(m, r);
    v = (int32_t)(int16_t)r->d[0] * (int32_t)speed;
    v <<= 6;
    v = (int32_t)(int16_t)((uint32_t)v >> 16);
    wr32(m, r->a[1] + 0x0018u, (uint32_t)v);
    r->d[0] = (uint32_t)v;

    r->a[7] += 4u;
    return 1;
}

/* 0x0307F4: accumulate player lock-on damage against boss flags in A4+0x3C. */
static void s0307F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a0 = a4 + 0x003Cu;
    uint32_t a1;
    uint16_t d0 = 0u, d1 = 0u, d2 = 8u;
    uint8_t d3;

    r->a[0] = a0;
    r->d[1] = 0u;

    /* 0x0307FA..0x030838 player 1 locks */
    d3 = rd8(m, a0);
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3;
    if (d3 != 0u) {
        /* 0x0307FE (no capture reaches it yet, not counted) */
        a1 = a5 + 0x4648u;
        d0 = 0u;
        do {
            if ((d3 & (1u << (d0 & 31u))) != 0u &&
                rd16(m, a1) != 0u && rd8(m, a5 - 0x34EEu) != 0u) {
                uint16_t t = (uint16_t)((d1 & 0x3FFFu) + 0x0010u);
                if (t > 0x3FFFu) t = 0x3FFFu;
                d1 = (uint16_t)(((d1 | rd16(m, a1)) & 0xC000u) + t);
            }
            a1 += 0x01C0u;
            d0 = (uint16_t)(d0 + 1u);
        } while (d0 < d2);
        r->a[1] = a1;
        r->d[0] = d0;
    }

    /* 0x03083A..0x03087A player 2 locks */
    d3 = rd8(m, a0 + 2u);
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3;
    if (d3 != 0u) {
        /* 0x030840 (no capture reaches it yet, not counted) */
        a1 = a5 + 0x5448u;
        d0 = 0u;
        do {
            if ((d3 & (1u << (d0 & 31u))) != 0u &&
                rd16(m, a1) != 0u && rd8(m, a5 - 0x34EEu) != 0u) {
                uint16_t t = (uint16_t)((d1 & 0x3FFFu) + 0x0010u);
                if (t > 0x3FFFu) t = 0x3FFFu;
                d1 = (uint16_t)(((d1 | rd16(m, a1)) & 0xC000u) + t);
            }
            a1 += 0x01C0u;
            d0 = (uint16_t)(d0 + 1u);
        } while (d0 < d2);
        r->a[1] = a1;
        r->d[0] = d0;
    }

    r->d[1] = set_word(r->d[1], d1);
    r->a[7] += 4u;
}

/* 0x03A8EA: pick nearest active player record into A1. */
static int s03A8EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint8_t d4b;

    /* 0x03A8EA movem.l $8(a4),d0-d1 ; 0x03A8F0 move.b -$34ee(a5),d4 */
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
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    r->d[2] = rd32(m, a5 - 0x34E4u);
    r->d[3] = rd32(m, a5 - 0x34E0u);
    push_long(m, r, 0x0003A912u);
    if (Gl_00B7B6(m, r) < 0)
        return -1;
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[1]);
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[2] = rd32(m, a5 - 0x33E4u);
    r->d[3] = rd32(m, a5 - 0x33E0u);
    push_long(m, r, 0x0003A924u);
    if (Gl_00B7B6(m, r) < 0)
        return -1;
    if ((uint16_t)r->d[1] > (uint16_t)r->d[4]) {
        r->d[1] = set_word(r->d[1], (uint16_t)r->d[4]);
        r->a[1] = a5 - 0x34ECu;
    } else {
        r->a[1] = a5 - 0x33ECu;
    }
    r->a[7] += 4u;
    return 0;
}

static int draw_boss_part_a(const f3mem_t *m, f3regs_t *r, uint32_t a0_val, uint16_t d5_val,
                            uint32_t pos_off, uint32_t d2_bias, uint32_t ret_pc,
                            uint32_t zero_ret_pc, uint32_t out_off)
{
    uint32_t a4 = r->a[4];
    uint16_t d3 = rd16(m, a4 + 0x0046u);
    if ((int8_t)rd8(m, a4 + 0x003Au) >= 0)
        d3 = 2u;
    r->d[3] = set_word(r->d[3], d3);
    r->a[0] = a0_val;
    r->d[5] = set_word(r->d[5], d5_val);
    r->d[0] = rd32(m, a4 + pos_off);
    r->d[1] = rd32(m, a4 + pos_off + 4u);
    r->d[2] = rd32(m, a4 + 0x0010u);
    if (r->d[2] == 0u) {
        /* 0x072968.. (no capture reaches it yet, not counted) */
        push_long(m, r, zero_ret_pc);
        if (Gl_02DB44(m, r) < 0)
            return -1;
    } else {
        r->d[2] += d2_bias;
        push_long(m, r, ret_pc);
        if (Gl_029BD8(m, r) < 0)
            return -1;
    }
    if (out_off != 0u) {
        wr16(m, a4 + out_off, (uint16_t)r->d[0]);
        wr16(m, a4 + out_off + 2u, (uint16_t)r->d[1]);
    }
    return 0;
}

static int draw_boss_part_b(const f3mem_t *m, f3regs_t *r, uint32_t a0_val, uint16_t d5_val,
                            uint32_t pos_off, uint32_t d2_bias, uint32_t ret_pc,
                            uint32_t zero_ret_pc)
{
    uint32_t a4 = r->a[4];
    uint16_t d3 = rd16(m, a4 + 0x0046u);
    if ((int8_t)rd8(m, a4 + 0x003Au) >= 0)
        d3 = 2u;
    r->d[3] = set_word(r->d[3], d3);
    r->a[0] = a0_val;
    r->d[5] = set_word(r->d[5], d5_val);
    r->d[0] = rd32(m, a4 + pos_off);
    r->d[1] = rd32(m, a4 + pos_off + 4u);
    r->d[2] = rd32(m, a4 + 0x0010u);
    if (r->d[2] == 0u) {
        push_long(m, r, zero_ret_pc);
        if (Gl_02D904(m, r) < 0)
            return -1;
    } else {
        r->d[2] += d2_bias;
        push_long(m, r, ret_pc);
        if (Gl_029AB2(m, r) < 0)
            return -1;
    }
    return 0;
}

static int draw_boss_part_c(const f3mem_t *m, f3regs_t *r, uint32_t a0_val, uint16_t d5_val,
                            uint32_t pos_off, uint32_t flash_off, uint32_t ret_pc,
                            uint32_t zero_ret_pc, uint32_t out_off)
{
    uint32_t a4 = r->a[4];
    uint16_t d3 = rd16(m, a4 + 0x0046u);
    if ((int8_t)rd8(m, a4 + 0x003Au) >= 0) {
        d3 = 2u;
        wr8(m, a4 + flash_off, 0xFFu);
    } else if ((int8_t)rd8(m, a4 + flash_off) >= 0) {
        wr8(m, a4 + flash_off, (uint8_t)(rd8(m, a4 + flash_off) - 1u));
        if ((int8_t)rd8(m, a4 + flash_off) >= 0)
            d3 = 2u;
    }
    r->d[3] = set_word(r->d[3], d3);
    r->a[0] = a0_val;
    r->d[5] = set_word(r->d[5], d5_val);
    r->d[0] = rd32(m, a4 + pos_off);
    r->d[1] = rd32(m, a4 + pos_off + 4u);
    r->d[2] = rd32(m, a4 + 0x0010u) - 0x00000100u;
    if ((int32_t)r->d[2] < 0) {
        push_long(m, r, zero_ret_pc);
        if (Gl_02DB44(m, r) < 0)
            return -1;
    } else {
        push_long(m, r, ret_pc);
        if (Gl_029BD8(m, r) < 0)
            return -1;
    }
    wr16(m, a4 + out_off, (uint16_t)r->d[0]);
    wr16(m, a4 + out_off + 2u, (uint16_t)r->d[1]);
    return 0;
}

/* 0x071E2A: shared boss update / render epilogue (when A4+0x10 != 0 -> 0x072968..0x072E2E). */
static int boss_epilogue(const f3mem_t *m, f3regs_t *r, uint32_t sp)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t w;

    /* 0x071E2A jsr $73656(pc) */
    push_long(m, r, 0x00071E2Eu);
    if (Gl_073656(m, r) < 0)
        return -1;

    /* 0x071E2E tst.l $10(a4) ; 0x071E32 bne.w $72968 */
    if (rd32(m, a4 + 0x0010u) == 0u) {
        /* 0x071E36 (no capture reaches it yet, not counted) */
        return -1;
    }

    /* 0x072968 jsr $307f4.l ; 0x07296E beq.w $729ce */
    push_long(m, r, 0x0007296Eu);
    s0307F4(m, r);
    if ((uint16_t)r->d[1] != 0u) {
        /* 0x072972 (no capture reaches it yet, not counted) */
        uint16_t dmg = (uint16_t)((r->d[1] & 0x3FFFu) >> 4);
        r->d[0] = set_word(r->d[0], dmg);
        if ((int16_t)rd16(m, a4 + 0x00B6u) >= 0) {
            uint16_t hp = rd16(m, a4 + 0x00B6u);
            if ((int16_t)hp > 0x003C) {
                hp = (uint16_t)(hp - dmg);
                if ((int16_t)hp < 0x003C) hp = 0x003Cu;
                wr16(m, a4 + 0x00B6u, hp);
            }
            if ((int8_t)rd8(m, a4 + 0x00B4u) < 0)
                wr8(m, a4 + 0x00B4u, 1u);
        } else {
            uint16_t hp = rd16(m, a4 + 0x0036u);
            if ((int16_t)hp > 0x003C) {
                hp = (uint16_t)(hp - dmg);
                if ((int16_t)hp < 0x003C) hp = 0x003Cu;
                wr16(m, a4 + 0x0036u, hp);
            }
            if ((int8_t)rd8(m, a4 + 0x003Au) < 0)
                wr8(m, a4 + 0x003Au, 1u);
        }
    }

    /* 0x0729CE..0x0729DC */
    w = (uint16_t)(rd16(m, a4 + 0x006Au) + 1u);
    if (w > 0x7FFFu) w = 0x7FFFu;
    wr16(m, a4 + 0x006Au, w);
    /* 0x0729E0 addq.w #$1,$72(a4) */
    wr16(m, a4 + 0x0072u, (uint16_t)(rd16(m, a4 + 0x0072u) + 1u));

    /* 0x0729E4 jsr $3a8ea.l ; 0x0729EA move.l a1,$6c(a4) */
    push_long(m, r, 0x000729EAu);
    if (s03A8EA(m, r) < 0)
        return -1;
    wr32(m, a4 + 0x006Cu, r->a[1]);

    /* 0x0729EE..0x0729F4 */
    if ((int8_t)rd8(m, a4 + 0x003Au) >= 0) {
        /* 0x0729F4 (no capture reaches it yet, not counted) */
        wr8(m, a4 + 0x003Au, (uint8_t)(rd8(m, a4 + 0x003Au) - 1u));
    }

    /* 0x0729F8 cmpi.w #$e,$11c(a4) ; 0x0729FE bne.w $72abe */
    if (rd16(m, a4 + 0x011Cu) == 0x000Eu) {
        /* 0x072A02 (no capture reaches it yet, not counted) */
        if ((int16_t)rd16(m, a4 + 0x0116u) >= 0) {
            if (draw_boss_part_c(m, r, 0x000C3804u, rd16(m, a4 + 0x011Cu), 0x0100u,
                                 0x0114u, 0x00072A5Au, 0x00072A4Cu, 0x0110u) < 0)
                return -1;
        }
        if ((int16_t)rd16(m, a4 + 0x0136u) >= 0) {
            if (draw_boss_part_c(m, r, 0x000C37AAu, rd16(m, a4 + 0x013Cu), 0x0120u,
                                 0x0134u, 0x00072AB8u, 0x00072AAAu, 0x0130u) < 0)
                return -1;
        }
    }

    /* 0x072ABE tst.b $b5(a4) ; 0x072AC2 beq.b $72b0a */
    if (rd8(m, a4 + 0x00B5u) != 0u) {
        uint16_t d3 = rd16(m, a4 + 0x0046u);
        if ((int8_t)rd8(m, a4 + 0x003Au) >= 0) {
            d3 = 2u;
            wr8(m, a4 + 0x00B4u, 0xFFu);
        } else if ((int8_t)rd8(m, a4 + 0x00B4u) >= 0) {
            wr8(m, a4 + 0x00B4u, (uint8_t)(rd8(m, a4 + 0x00B4u) - 1u));
            if ((int8_t)rd8(m, a4 + 0x00B4u) >= 0)
                d3 = 2u;
        }
        r->d[3] = set_word(r->d[3], d3);
        r->a[0] = 0x000C385Eu;
        r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x00BCu));
        r->d[0] = rd32(m, a4 + 0x00A0u);
        r->d[1] = rd32(m, a4 + 0x00A4u);
        r->d[2] = rd32(m, a4 + 0x0010u);
        push_long(m, r, 0x00072B0Au);
        if (Gl_029BD8(m, r) < 0)
            return -1;
    }

    /* 0x072B0A tst.b $d5(a4) ; 0x072B0E beq.b $72b62 */
    if (rd8(m, a4 + 0x00D5u) != 0u) {
        uint16_t d3 = rd16(m, a4 + 0x0046u);
        if ((int8_t)rd8(m, a4 + 0x003Au) >= 0) {
            d3 = 2u;
            wr8(m, a4 + 0x00D4u, 0xFFu);
        } else if ((int8_t)rd8(m, a4 + 0x00D4u) >= 0) {
            wr8(m, a4 + 0x00D4u, (uint8_t)(rd8(m, a4 + 0x00D4u) - 1u));
            if ((int8_t)rd8(m, a4 + 0x00D4u) >= 0)
                d3 = 2u;
        }
        r->d[3] = set_word(r->d[3], d3);
        r->a[0] = 0x000C390Cu;
        r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x00DCu));
        r->d[0] = rd32(m, a4 + 0x00C0u);
        r->d[1] = rd32(m, a4 + 0x00C4u);
        r->d[2] = rd32(m, a4 + 0x0010u);
        push_long(m, r, 0x00072B5Cu);
        if (Gl_029BD8(m, r) < 0)
            return -1;
        wr16(m, a4 + 0x00D0u, (uint16_t)r->d[0]);
        wr16(m, a4 + 0x00D2u, (uint16_t)r->d[1]);
    }

    /* 0x072B62 tst.b $f5(a4) ; 0x072B66 beq.b $72bba */
    if (rd8(m, a4 + 0x00F5u) != 0u) {
        uint16_t d3 = rd16(m, a4 + 0x0046u);
        if ((int8_t)rd8(m, a4 + 0x003Au) >= 0) {
            d3 = 2u;
            wr8(m, a4 + 0x00F4u, 0xFFu);
        } else if ((int8_t)rd8(m, a4 + 0x00F4u) >= 0) {
            wr8(m, a4 + 0x00F4u, (uint8_t)(rd8(m, a4 + 0x00F4u) - 1u));
            if ((int8_t)rd8(m, a4 + 0x00F4u) >= 0)
                d3 = 2u;
        }
        r->d[3] = set_word(r->d[3], d3);
        r->a[0] = 0x000C38A6u;
        r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x00FCu));
        r->d[0] = rd32(m, a4 + 0x00E0u);
        r->d[1] = rd32(m, a4 + 0x00E4u);
        r->d[2] = rd32(m, a4 + 0x0010u);
        push_long(m, r, 0x00072BB4u);
        if (Gl_029BD8(m, r) < 0)
            return -1;
        wr16(m, a4 + 0x00F0u, (uint16_t)r->d[0]);
        wr16(m, a4 + 0x00F2u, (uint16_t)r->d[1]);
    }

    /* 0x072BBA cmpi.w #$e,$11c(a4) ; 0x072BC0 beq.w $72c80 */
    if (rd16(m, a4 + 0x011Cu) != 0x000Eu) {
        if ((int16_t)rd16(m, a4 + 0x0116u) >= 0) {
            /* 0x072BC8 (no capture reaches it yet, not counted) */
            if (draw_boss_part_c(m, r, 0x000C3804u, rd16(m, a4 + 0x011Cu), 0x0100u,
                                 0x0114u, 0x00072C1Cu, 0x00072C0Eu, 0x0110u) < 0)
                return -1;
        }
        if ((int16_t)rd16(m, a4 + 0x0136u) >= 0) {
            /* 0x072C26 (no capture reaches it yet, not counted) */
            if (draw_boss_part_c(m, r, 0x000C37AAu, rd16(m, a4 + 0x013Cu), 0x0120u,
                                 0x0134u, 0x00072C7Au, 0x00072C6Cu, 0x0130u) < 0)
                return -1;
        }
    }

    /* 0x072C80 tst.b $14c(a4) */
    if (rd8(m, a4 + 0x014Cu) != 0u) {
        if (draw_boss_part_a(m, r, 0x000C39DEu, rd16(m, a4 + 0x014Eu), 0x0140u,
                             0x0100u, 0x00072CBCu, 0x00072CAEu, 0u) < 0)
            return -1;
    }
    /* 0x072CBC tst.b $15c(a4) */
    if (rd8(m, a4 + 0x015Cu) != 0u) {
        if (draw_boss_part_a(m, r, 0x000C3972u, rd16(m, a4 + 0x015Eu), 0x0150u,
                             0x0100u, 0x00072CF8u, 0x00072CEAu, 0u) < 0)
            return -1;
    }
    /* 0x072CF8 tst.b $16c(a4) */
    if (rd8(m, a4 + 0x016Cu) != 0u) {
        if (draw_boss_part_a(m, r, 0x000C3A4Au, rd16(m, a4 + 0x016Eu), 0x0008u,
                             0x0200u, 0x00072D40u, 0x00072D26u, 0x0024u) < 0)
            return -1;
        wr8(m, a4 + 0x0044u, (uint8_t)r->d[4]);
    }
    /* 0x072D4A tst.b $17c(a4) */
    if (rd8(m, a4 + 0x017Cu) != 0u) {
        if (draw_boss_part_a(m, r, 0x000C3A80u, rd16(m, a4 + 0x017Eu), 0x0170u,
                             0x0300u, 0x00072D86u, 0x00072D78u, 0u) < 0)
            return -1;
    }
    /* 0x072D86 tst.b $18c(a4) */
    if (rd8(m, a4 + 0x018Cu) != 0u) {
        if (draw_boss_part_b(m, r, 0x000C3A86u, rd16(m, a4 + 0x018Eu), 0x0180u,
                             0x0400u, 0x00072DC2u, 0x00072DB4u) < 0)
            return -1;
    }
    /* 0x072DC2 tst.b $19c(a4) */
    if (rd8(m, a4 + 0x019Cu) != 0u) {
        if (draw_boss_part_b(m, r, 0x000C3A8Cu, rd16(m, a4 + 0x019Eu), 0x0190u,
                             0x0400u, 0x00072DFEu, 0x00072DF0u) < 0)
            return -1;
    }

    /* 0x072DFE jsr $737d0(pc) */
    push_long(m, r, 0x00072E02u);
    if (Gl_0737D0(m, r) < 0)
        return -1;

    /* 0x072E02 jsr $73968(pc) */
    push_long(m, r, 0x00072E06u);
    if (Gl_073968(m, r) < 0)
        return -1;

    /* 0x072E06..0x072E28 */
    if (rd16(m, a4 + 0x0064u) != 0u && (int16_t)rd16(m, a4 + 0x0036u) >= 0) {
        r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x0044u);
        r->d[2] = 5u;
        push_long(m, r, 0x00072E2Eu);
        if (Gl_03058A(m, r) < 0)
            return -1;
    }

    (void)a5;
    r->a[7] = sp + 4u;
    return 0;
}

int Gl_0705A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0, d1;
    uint16_t w;
    int32_t vx, vy;

    /* 0x0705A4 move.l #$705ca,$4(a4) */
    wr32(m, a4 + 0x0004u, 0x000705CAu);
    /* 0x0705AC move.w $64(a4),$66(a4) ; 0x0705B2 move.w #$5,$64(a4) */
    wr16(m, a4 + 0x0066u, rd16(m, a4 + 0x0064u));
    wr16(m, a4 + 0x0064u, 5u);

    /* 0x0705B8 tst.w $b6(a4) ; 0x0705BC bmi.b $705e2 */
    if ((int16_t)rd16(m, a4 + 0x00B6u) >= 0) {
        /* 0x0705BE clr.w $7a(a4) ; 0x0705C2 move.l #$706e8,$7c(a4) */
        wr16(m, a4 + 0x007Au, 0u);
        wr32(m, a4 + 0x007Cu, 0x000706E8u);
        /* 0x0705CA tst.b -$34ef(a5) ; 0x0705CE beq.w $71d94 */
        if (rd8(m, a5 - 0x34EFu) == 0u) {
            /* 0x071D94 (no capture reaches it yet, not counted) */
            goto L71D94;
        }
        /* 0x0705D2 move.l #$705da,$4(a4) ; 0x0705DA jsr $73542(pc) ; 0x0705DE bpl.w $7067e */
        wr32(m, a4 + 0x0004u, 0x000705DAu);
        push_long(m, r, 0x000705DEu);
        if (Gl_073542(m, r) < 0)
            return -1;
        if ((int32_t)r->d[0] >= 0)
            goto L7067E;
    }

    /* 0x0705E2 move.l #$7060c,$4(a4) */
    wr32(m, a4 + 0x0004u, 0x0007060Cu);
    /* 0x0705EA..0x070606 */
    w = (uint16_t)((rd16(m, a5 - 0x5CF0u) >> 1) + 0x000Bu);
    if ((int16_t)rd16(m, a4 + 0x00B6u) < 0)
        w = (uint16_t)(w + 8u);
    r->d[0] = set_word(r->d[0], w);
    wr16(m, a4 + 0x0062u, w);
    wr16(m, a4 + 0x0060u, 0u);
    wr16(m, a4 + 0x0080u, 0xC000u);

    /* 0x07060C subq.w #$1,$60(a4) ; 0x070610 bpl.b $7067e */
    wr16(m, a4 + 0x0060u, (uint16_t)(rd16(m, a4 + 0x0060u) - 1u));
    /* 0x070612 subq.w #$1,$62(a4) ; 0x070616 bmi.w $706c0 */
    wr16(m, a4 + 0x0062u, (uint16_t)(rd16(m, a4 + 0x0062u) - 1u));
    if ((int16_t)rd16(m, a4 + 0x0062u) < 0) {
        /* 0x0706C0 (no capture reaches it yet, not counted) */
        return -1;
    }

    /* 0x07061A..0x070624 */
    w = (uint16_t)((uint16_t)(-(int16_t)(rd16(m, a5 - 0x5CF0u) >> 3)) + 6u);
    r->d[0] = set_word(r->d[0], w);
    wr16(m, a4 + 0x0060u, w);

    /* 0x070628 movem.l $a0(a4),d0-d1 ; 0x07062E jsr $4b590.l ; 0x070634 move.b d0,d5 */
    r->d[0] = rd32(m, a4 + 0x00A0u);
    r->d[1] = rd32(m, a4 + 0x00A4u);
    push_long(m, r, 0x00070634u);
    if (Gl_04B590(m, r) < 0)
        return -1;
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (r->d[0] & 0xFFu);

    /* 0x070636..0x070642 */
    r->d[0] = rd32(m, a4 + 0x00A0u);
    r->d[1] = rd32(m, a4 + 0x00A4u) - 0x00000800u;
    r->d[4] = 0x00070002u;

    /* 0x070648 move.w $62(a4),d2 ; 0x07064C andi.w #$3,d2 ; 0x070650 beq.b $70662 */
    w = (uint16_t)(rd16(m, a4 + 0x0062u) & 3u);
    r->d[2] = set_word(r->d[2], w);
    if (w != 0u) {
        uint16_t d4w = (uint16_t)(rd8(m, a5 - 0x7F0Au) & 3u);
        int8_t d2b = (int8_t)rd8(m, a5 - 0x7F09u) >> 2;
        r->d[4] = set_word(r->d[4], d4w);
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)d2b;
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[5] + (uint8_t)d2b);
    }

    /* 0x070662..0x070670 */
    if ((int32_t)rd32(m, a4 + 0x000Cu) <= 0x00001000) {
        /* 0x07066C (no capture reaches it yet, not counted) */
        int8_t b = (int8_t)((uint8_t)r->d[4] - 2u);
        r->d[4] = (r->d[4] & 0xFFFFFF00u) | (b < 0 ? 0u : (uint8_t)b);
    }

    /* 0x070672 lea.l $8(a4),a0 ; 0x070676 jsr $3c830.l ; 0x07067C beq.b $706c0 */
    r->a[0] = a4 + 0x0008u;
    push_long(m, r, 0x0007067Cu);
    if (s03C830(m, r) <= 0) {
        /* 0x0706C0 (no capture reaches it yet, not counted) */
        return -1;
    }

L7067E:
    /* 0x07067E tst.w $b6(a4) ; 0x070682 bpl.w $71e2a */
    if ((int16_t)rd16(m, a4 + 0x00B6u) >= 0)
        return boss_epilogue(m, r, sp);

    /* 0x070686..0x070696 */
    r->d[0] = rd32(m, a4 + 0x0008u);
    r->d[1] = rd32(m, a4 + 0x000Cu);
    {
        uint32_t p6c = rd32(m, a4 + 0x006Cu);
        r->d[2] = rd32(m, p6c + 0x0008u);
        r->d[3] = rd32(m, p6c + 0x000Cu);
    }
    /* 0x070696 jsr $afa4.l */
    push_long(m, r, 0x0007069Cu);
    if (Gl_00AFA4(m, r) < 0)
        return -1;

    /* 0x07069C..0x0706B8 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (r->d[0] & 0xFFu);
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0080u));
    r->d[1] = set_word(r->d[1], 0x0A00u);
    push_long(m, r, 0x000706ACu);
    if (Gl_03A982(m, r) < 0)
        return -1;
    wr16(m, a4 + 0x0080u, (uint16_t)r->d[0]);
    w = (uint16_t)(rd16(m, a5 - 0x5CF0u) + 0x0080u);
    r->d[0] = set_word(r->d[0], w);
    wr16(m, a4 + 0x0082u, w);

    /* 0x071D2C move.b $80(a4),d0 ; 0x071D30 move.w $82(a4),d1 ; 0x071D34 jsr $4b638.l */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x0080u);
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x0082u));
    push_long(m, r, 0x00071D3Au);
    if (Gl_04B638(m, r) < 0)
        return -1;
    d0 = (uint32_t)((int32_t)(r->d[0] - rd32(m, a4 + 0x0018u)) >> 3);
    d1 = (uint32_t)((int32_t)(r->d[1] - rd32(m, a4 + 0x001Cu)) >> 3);
    r->d[0] = d0;
    r->d[1] = d1;
    vx = (int32_t)rd32(m, a4 + 0x0018u) + (int32_t)d0;
    vy = (int32_t)rd32(m, a4 + 0x001Cu) + (int32_t)d1;
    wr32(m, a4 + 0x0018u, (uint32_t)vx);
    wr32(m, a4 + 0x001Cu, (uint32_t)vy);
    r->d[0] = (uint32_t)vx;
    r->d[1] = (uint32_t)vy;
    wr32(m, a4 + 0x0008u, rd32(m, a4 + 0x0008u) + (uint32_t)vx);
    wr32(m, a4 + 0x000Cu, rd32(m, a4 + 0x000Cu) + (uint32_t)vy);
    return boss_epilogue(m, r, sp);

L71D94:
    /* 0x071D94 (no capture reaches it yet, not counted) */
    vx = (int32_t)rd32(m, a4 + 0x0018u) >> 3;
    vy = (int32_t)rd32(m, a4 + 0x001Cu) >> 3;
    r->d[0] = (uint32_t)vx;
    r->d[1] = (uint32_t)vy;
    if (vx <= 1 && vx >= -1 && vy <= 1 && vy >= -1) {
        wr32(m, a4 + 0x0018u, 0u);
        wr32(m, a4 + 0x001Cu, 0u);
    } else {
        vx = (int32_t)rd32(m, a4 + 0x0018u) - vx;
        vy = (int32_t)rd32(m, a4 + 0x001Cu) - vy;
        wr32(m, a4 + 0x0018u, (uint32_t)vx);
        wr32(m, a4 + 0x001Cu, (uint32_t)vy);
        r->d[0] = (uint32_t)vx;
        r->d[1] = (uint32_t)vy;
        wr32(m, a4 + 0x0008u, rd32(m, a4 + 0x0008u) + (uint32_t)vx);
        wr32(m, a4 + 0x000Cu, rd32(m, a4 + 0x000Cu) + (uint32_t)vy);
    }
    return boss_epilogue(m, r, sp);
}
