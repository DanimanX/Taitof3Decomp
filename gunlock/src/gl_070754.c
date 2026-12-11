/* ROM 0x070754: boss phase 6 handler (approach target point above player, steer angle), entering shared boss update epilogue at 0x071D2C. */
#include "gl_auto.h"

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

/* 0x073656: ROM uses movem.l $18(a4),d0-d1 (gunlock/src/gl_073656.c mistakenly
 * uses movem.w, which diverges when |vx| or |vy| >= 0x80 as in pairs 10-11). */
static void s073656(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int32_t d0 = (int32_t)rd32(m, a4 + 0x0018u);
    int32_t d1 = (int32_t)rd32(m, a4 + 0x001Cu);
    int32_t d2, d3, d4, d5;

    if (d0 < 0x80) {
        if (d0 > -0x80) {
            d0 = 0;
        } else {
            d0 = -d0;
            if (d0 >= 0x400) d0 = 0x400;
        }
    } else {
        d0 = -d0;
        d0 = d0 + d0;
        if (d0 <= -0x400) d0 = -0x400;
    }
    if (d1 < 0x80) {
        if (d1 > -0x80) {
            d1 = 0;
        } else {
            d1 = -d1;
            d1 = d1 + d1;
            if (d1 >= 0x400) d1 = 0x400;
        }
    } else {
        d1 = -d1;
        d1 = d1 + d1;
        if (d1 <= -0x400) d1 = -0x400;
    }

    wr32(m, a4 + 0x0090u, (uint32_t)d0);
    wr32(m, a4 + 0x0094u, (uint32_t)d1);

    d0 = (int32_t)rd32(m, a4 + 0x0008u);
    d1 = (int32_t)rd32(m, a4 + 0x000Cu);
    d4 = (int32_t)rd32(m, a4 + 0x0010u);

    static const uint16_t qoff[5] = {0x00ACu, 0x00CCu, 0x00ECu, 0x010Cu, 0x012Cu};
    static const uint16_t qdst[5] = {0x00A0u, 0x00C0u, 0x00E0u, 0x0100u, 0x0120u};
    for (unsigned i = 0; i < 5u; ++i) {
        d2 = (int32_t)(int16_t)rd16(m, a4 + qoff[i]) + d0;
        d3 = (int32_t)(int16_t)rd16(m, a4 + qoff[i] + 2u) + d1;
        wr32(m, a4 + qdst[i], (uint32_t)d2);
        wr32(m, a4 + qdst[i] + 4u, (uint32_t)d3);
        wr32(m, a4 + qdst[i] + 8u, (uint32_t)d4);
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

static int boss_epilogue(const f3mem_t *m, f3regs_t *r, uint32_t sp)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    /* 0x071E2A jsr $73656(pc) */
    push_long(m, r, 0x00071E2Eu);
    s073656(m, r);
    if (rd32(m, a4 + 0x0010u) == 0u)
        return -1;

    /* 0x072968 jsr $307f4.l */
    push_long(m, r, 0x0007296Eu);
    s0307F4(m, r);
    if ((uint16_t)r->d[1] != 0u) {
        /* 0x072972 (no capture reaches it yet, not counted) */
        return -1;
    }

    w = (uint16_t)(rd16(m, a4 + 0x006Au) + 1u);
    if (w > 0x7FFFu) w = 0x7FFFu;
    wr16(m, a4 + 0x006Au, w);
    wr16(m, a4 + 0x0072u, (uint16_t)(rd16(m, a4 + 0x0072u) + 1u));

    /* 0x0729E4 jsr $3a8ea.l ; 0x0729EA move.l a1,$6c(a4) */
    push_long(m, r, 0x000729EAu);
    if (s03A8EA(m, r) < 0)
        return -1;
    wr32(m, a4 + 0x006Cu, r->a[1]);

    if ((int8_t)rd8(m, a4 + 0x003Au) >= 0) {
        /* 0x0729F4 (no capture reaches it yet, not counted) */
        wr8(m, a4 + 0x003Au, (uint8_t)(rd8(m, a4 + 0x003Au) - 1u));
    }

    if (rd16(m, a4 + 0x011Cu) == 0x000Eu) {
        if ((int16_t)rd16(m, a4 + 0x0116u) >= 0 &&
            draw_boss_part_c(m, r, 0x000C3804u, rd16(m, a4 + 0x011Cu), 0x0100u,
                             0x0114u, 0x00072A5Au, 0x00072A4Cu, 0x0110u) < 0)
            return -1;
        if ((int16_t)rd16(m, a4 + 0x0136u) >= 0 &&
            draw_boss_part_c(m, r, 0x000C37AAu, rd16(m, a4 + 0x013Cu), 0x0120u,
                             0x0134u, 0x00072AB8u, 0x00072AAAu, 0x0130u) < 0)
            return -1;
    }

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
    if (rd8(m, a4 + 0x00D5u) != 0u) {
        if (draw_boss_part_c(m, r, 0x000C390Cu, rd16(m, a4 + 0x00DCu), 0x00C0u,
                             0x00D4u, 0x00072B5Cu, 0x00072B4Eu, 0x00D0u) < 0)
            return -1;
    }
    if (rd8(m, a4 + 0x00F5u) != 0u) {
        if (draw_boss_part_c(m, r, 0x000C38A6u, rd16(m, a4 + 0x00FCu), 0x00E0u,
                             0x00F4u, 0x00072BB4u, 0x00072BA6u, 0x00F0u) < 0)
            return -1;
    }
    if (rd16(m, a4 + 0x011Cu) != 0x000Eu) {
        if ((int16_t)rd16(m, a4 + 0x0116u) >= 0 &&
            draw_boss_part_c(m, r, 0x000C3804u, rd16(m, a4 + 0x011Cu), 0x0100u,
                             0x0114u, 0x00072C1Cu, 0x00072C0Eu, 0x0110u) < 0)
            return -1;
        if ((int16_t)rd16(m, a4 + 0x0136u) >= 0 &&
            draw_boss_part_c(m, r, 0x000C37AAu, rd16(m, a4 + 0x013Cu), 0x0120u,
                             0x0134u, 0x00072C7Au, 0x00072C6Cu, 0x0130u) < 0)
            return -1;
    }
    if (rd8(m, a4 + 0x014Cu) != 0u &&
        draw_boss_part_a(m, r, 0x000C39DEu, rd16(m, a4 + 0x014Eu), 0x0140u,
                         0x0100u, 0x00072CBCu, 0x00072CAEu, 0u) < 0)
        return -1;
    if (rd8(m, a4 + 0x015Cu) != 0u &&
        draw_boss_part_a(m, r, 0x000C3972u, rd16(m, a4 + 0x015Eu), 0x0150u,
                         0x0100u, 0x00072CF8u, 0x00072CEAu, 0u) < 0)
        return -1;
    if (rd8(m, a4 + 0x016Cu) != 0u) {
        if (draw_boss_part_a(m, r, 0x000C3A4Au, rd16(m, a4 + 0x016Eu), 0x0008u,
                             0x0200u, 0x00072D40u, 0x00072D26u, 0x0024u) < 0)
            return -1;
        wr8(m, a4 + 0x0044u, (uint8_t)r->d[4]);
    }
    if (rd8(m, a4 + 0x017Cu) != 0u &&
        draw_boss_part_a(m, r, 0x000C3A80u, rd16(m, a4 + 0x017Eu), 0x0170u,
                         0x0300u, 0x00072D86u, 0x00072D78u, 0u) < 0)
        return -1;
    if (rd8(m, a4 + 0x018Cu) != 0u &&
        draw_boss_part_b(m, r, 0x000C3A86u, rd16(m, a4 + 0x018Eu), 0x0180u,
                         0x0400u, 0x00072DC2u, 0x00072DB4u) < 0)
        return -1;
    if (rd8(m, a4 + 0x019Cu) != 0u &&
        draw_boss_part_b(m, r, 0x000C3A8Cu, rd16(m, a4 + 0x019Eu), 0x0190u,
                         0x0400u, 0x00072DFEu, 0x00072DF0u) < 0)
        return -1;

    push_long(m, r, 0x00072E02u);
    if (Gl_0737D0(m, r) < 0)
        return -1;
    push_long(m, r, 0x00072E06u);
    if (Gl_073968(m, r) < 0)
        return -1;

    if (rd16(m, a4 + 0x0064u) != 0u && (int16_t)rd16(m, a4 + 0x0036u) >= 0) {
        r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x0044u);
        r->d[2] = 5u;
        push_long(m, r, 0x00072E2Eu);
        if (Gl_03058A(m, r) < 0)
            return -1;
    }

    r->a[7] = sp + 4u;
    return 0;
}

int Gl_070754(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0, d1;
    int32_t target_x, target_y, vx, vy;
    uint16_t w;
    uint8_t diff;

    /* 0x070754 move.l #$707b2,$4(a4) */
    wr32(m, a4 + 0x0004u, 0x000707B2u);
    /* 0x07075C move.w $64(a4),$66(a4) ; 0x070762 move.w #$6,$64(a4) */
    wr16(m, a4 + 0x0066u, rd16(m, a4 + 0x0064u));
    wr16(m, a4 + 0x0064u, 6u);

    /* 0x070768..0x070778 */
    d0 = (uint32_t)((uint16_t)rd8(m, a5 - 0x7F0Au) << 4);
    if ((int32_t)rd32(m, a4 + 0x0008u) >= 0)
        d0 = (uint32_t)(-(int32_t)d0);
    target_x = (int32_t)d0;
    wr32(m, a4 + 0x0084u, (uint32_t)target_x);

    /* 0x07077C..0x07078C */
    target_y = (int32_t)(int16_t)((int16_t)(int8_t)rd8(m, a5 - 0x7F09u) << 5) + 0x00006000;
    wr32(m, a4 + 0x0088u, (uint32_t)target_y);

    /* 0x070790..0x07079C */
    wr8(m, a4 + 0x0080u, 0x40u);
    if ((int32_t)((uint32_t)target_y - rd32(m, a4 + 0x000Cu)) < 0)
        wr8(m, a4 + 0x0080u, 0xC0u);

    /* 0x0707A2..0x0707AE */
    w = (uint16_t)((uint16_t)(-(int16_t)(rd16(m, a5 - 0x5CF0u) >> 1)) + 0x0028u);
    r->d[0] = set_word(r->d[0], w);
    wr16(m, a4 + 0x0060u, w);

    /* 0x0707B2 movem.l $8(a4),d0-d1 ; 0x0707B8 movem.l $84(a4),d2-d3 ; 0x0707BE jsr $a6c2.l */
    r->d[0] = rd32(m, a4 + 0x0008u);
    r->d[1] = rd32(m, a4 + 0x000Cu);
    r->d[2] = rd32(m, a4 + 0x0084u);
    r->d[3] = rd32(m, a4 + 0x0088u);
    push_long(m, r, 0x000707C4u);
    if (Gl_00A6C2(m, r) < 0)
        return -1;

    /* 0x0707C4..0x0707D4 */
    if ((int16_t)rd16(m, a4 + 0x0060u) >= 0) {
        w = (uint16_t)(rd16(m, a4 + 0x0060u) - 1u);
        wr16(m, a4 + 0x0060u, w);
        if ((int16_t)w < 0 && (uint16_t)r->d[1] <= 0x0010u) {
            /* 0x07080E (no capture reaches it yet, not counted) */
            return -1;
        }
    } else if ((uint16_t)r->d[1] <= 0x0010u) {
        /* 0x07080E (no capture reaches it yet, not counted) */
        return -1;
    }

    /* 0x0707D6..0x0707FA */
    wr16(m, a4 + 0x0082u, 0x02E0u);
    r->d[1] = set_word(r->d[1], 0x0140u);
    diff = (uint8_t)(rd8(m, a4 + 0x0080u) - (uint8_t)r->d[0] + 0x18u);
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | diff;
    if (diff > 0x30u) {
        wr16(m, a4 + 0x0082u, 0x0100u);
        r->d[1] = set_word(r->d[1], 0x0500u);
    }

    /* 0x0707FA..0x070806 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (r->d[0] & 0xFFu);
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0080u));
    push_long(m, r, 0x00070806u);
    if (Gl_03A982(m, r) < 0)
        return -1;
    wr16(m, a4 + 0x0080u, (uint16_t)r->d[0]);

    /* 0x071D2C..0x071D5C */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x0080u);
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x0082u));
    push_long(m, r, 0x00071D3Au);
    if (Gl_04B638(m, r) < 0)
        return -1;
    d0 = (uint32_t)((int32_t)(r->d[0] - rd32(m, a4 + 0x0018u)) >> 3);
    d1 = (uint32_t)((int32_t)(r->d[1] - rd32(m, a4 + 0x001Cu)) >> 3);
    vx = (int32_t)rd32(m, a4 + 0x0018u) + (int32_t)d0;
    vy = (int32_t)rd32(m, a4 + 0x001Cu) + (int32_t)d1;
    wr32(m, a4 + 0x0018u, (uint32_t)vx);
    wr32(m, a4 + 0x001Cu, (uint32_t)vy);
    r->d[0] = (uint32_t)vx;
    r->d[1] = (uint32_t)vy;
    wr32(m, a4 + 0x0008u, rd32(m, a4 + 0x0008u) + (uint32_t)vx);
    wr32(m, a4 + 0x000Cu, rd32(m, a4 + 0x000Cu) + (uint32_t)vy);
    return boss_epilogue(m, r, sp);
}
