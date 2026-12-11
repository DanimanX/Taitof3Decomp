/* ROM 0x071502: boss phase transition: approach player, start script 0x071826, project articulated parts */
#include "gl_auto.h"

/* ROM 0x025676: bounding-box player-shot collision probe (0x0256AA + 0x025930) */
static int sub_025676(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0002567Au);                  /* 0x025676 jsr $256aa(pc) */
    if (Gl_0256AA(m, r) < 0) {
        return -1;
    }
    return Gl_025930(m, r);                        /* 0x02567A bra.w $25930 */
}

/* ROM 0x049E5C: initialize limb timer record at (A3) with period D0.b */
static void sub_049E5C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];

    wr8(m, a3, 0u);                                /* 0x049E5C sf.b (a3) */
    wr8(m, a3 + 1u, (uint8_t)r->d[0]);             /* 0x049E5E move.b d0,$1(a3) */
    wr16(m, a3 + 2u, 0u);                          /* 0x049E62 clr.w $2(a3) */
    r->a[7] += 4u;                                 /* 0x049E66 rts */
}

/* ROM 0x03A8EA: select nearest active player slot into A1 */
static void sub_03A8EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint8_t d4b;

    r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x03A8EA movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    d4b = rd8(m, a5 - 0x34EEu);                    /* 0x03A8F0 move.b -$34ee(a5),d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4b;
    if (d4b == 0u || (d4b & 2u) == 0u) {           /* 0x03A8F4..0x03A8FA */
        r->a[1] = a5 - 0x34ECu;                    /* 0x03A92A */
        r->a[7] += 4u;
        return;
    }
    if ((d4b & 1u) == 0u) {                        /* 0x03A8FC..0x03A900 */
        r->a[1] = a5 - 0x33ECu;                    /* 0x03A930 */
        r->a[7] += 4u;
        return;
    }
    push_long(m, r, r->d[1]);                      /* 0x03A902 */
    push_long(m, r, r->d[0]);
    r->d[2] = rd32(m, a5 - 0x34E4u);
    r->d[3] = rd32(m, a5 - 0x34E0u);
    push_long(m, r, 0x0003A912u);
    Gl_00B7B6(m, r);
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[1]);
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[2] = rd32(m, a5 - 0x33E4u);
    r->d[3] = rd32(m, a5 - 0x33E0u);
    push_long(m, r, 0x0003A924u);
    Gl_00B7B6(m, r);
    if ((uint16_t)r->d[1] <= (uint16_t)r->d[4]) {
        r->a[1] = a5 - 0x33ECu;
        r->a[7] += 4u;
        return;
    }
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[4]);
    r->a[1] = a5 - 0x34ECu;
    r->a[7] += 4u;
}

/* ROM 0x0B55EA: copy staging sound packet into DPRAM ring */
static void write_sound_packet(const f3mem_t *m, f3regs_t *r, uint32_t return_pc,
                               uint16_t *index, uint16_t header, const uint8_t *payload)
{
    uint32_t staging = r->a[5] + 0x7122u;
    unsigned count = header >> 8;

    wr16(m, staging, header);
    for (unsigned i = 0; i < count - 2u; ++i) {
        wr8(m, staging + 2u + i, payload[i]);
    }
    push_long(m, r, return_pc);
    for (unsigned i = 0; i < count; ++i) {
        wr8(m, 0x00C00000u + *index, rd8(m, staging + i));
        *index = (uint16_t)((*index + 1u) & 0x03FFu);
    }
    r->a[7] += 4u;
}

/* ROM 0x0B574E: queue replacement and setup packets for sound effect */
static void queue_sound_effect(const f3mem_t *m, f3regs_t *r,
                               uint16_t *index, uint32_t effect)
{
    uint8_t bank = rd8(m, effect);
    uint8_t channel = rd8(m, effect + 2u);
    uint16_t slot_offset = (uint16_t)((bank - 1u) * 8u);
    uint32_t slot;
    uint8_t current, replacement;

    slot_offset = (slot_offset & 0xFF00u) | (uint8_t)(slot_offset + channel);
    slot = r->a[5] + 0x7075u + (uint32_t)(int16_t)slot_offset;
    push_long(m, r, slot);
    current = rd8(m, slot);
    replacement = rd8(m, effect + 5u);
    if (current != 0u) {
        const uint8_t payload[] = { bank, channel, current };
        write_sound_packet(m, r, 0x000B577Eu, index, 0x058Fu, payload);
    }
    {
        const uint8_t setup[] = { bank, channel, rd8(m, effect + 3u), rd8(m, effect + 4u) };
        write_sound_packet(m, r, 0x000B5798u, index, 0x068Du, setup);
    }
    {
        const uint8_t start[] = { bank, channel, replacement, rd8(m, effect + 1u) };
        write_sound_packet(m, r, 0x000B57B2u, index, 0x068Eu, start);
    }
    wr8(m, rd32(m, r->a[7]), replacement);
    r->a[7] += 8u;
}

/* ROM 0x0B562A: conditional sound command */
static int sub_0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t entry_sp = r->a[7];
    int16_t command;

    if ((int8_t)rd8(m, a5 - 0x5D1Cu) >= 0 &&
        (rd8(m, a5 - 0x5D50u) == 0u || rd8(m, a5 - 0x5CF7u) == 0u)) {
        r->a[7] += 4u;
        return 0;
    }
    if ((int8_t)rd8(m, a5 - 0x7F5Cu) < 0) {
        r->a[7] += 4u;
        return 0;
    }

    for (int i = 2; i >= 0; --i) {
        push_long(m, r, r->a[i]);
    }
    for (int i = 2; i >= 0; --i) {
        push_long(m, r, r->d[i]);
    }

    command = (int16_t)rd16(m, entry_sp + 4u);
    if (rd8(m, a5 + 0x70A0u) == 0u && command >= 0 &&
        command <= (int16_t)rd16(m, 0x000B5EB4u)) {
        uint16_t index = rd16(m, 0x00C00480u) >> 1;
        uint32_t table = rd32(m, a5 + 0x709Cu);
        uint32_t descriptor = rd32(m, table + (uint32_t)command * 4u);
        uint8_t kind = rd8(m, descriptor);
        if (kind != 2u) {
            return -1;
        }
        push_long(m, r, 0x000B5682u);
        queue_sound_effect(m, r, &index, descriptor + 1u);
        wr16(m, 0x00C00480u, (uint16_t)(index * 2u));
    }

    r->a[7] = entry_sp + 4u;
    return 0;
}

static uint32_t flash_d3(const f3mem_t *m, f3regs_t *r, uint32_t a4, uint32_t flag_off)
{
    uint16_t d3w = rd16(m, a4 + 0x46u);
    if ((int8_t)rd8(m, a4 + 0x3Au) >= 0) {
        d3w = 2u;
        r->d[3] = 2u;
        wr8(m, a4 + flag_off, 0xFFu);
    } else {
        int8_t f = (int8_t)rd8(m, a4 + flag_off);
        if (f >= 0) {
            f = (int8_t)(f - 1);
            wr8(m, a4 + flag_off, (uint8_t)f);
            if (f >= 0) {
                d3w = 2u;
                r->d[3] = 2u;
            }
        }
    }
    if (d3w != 2u) {
        r->d[3] = set_word(r->d[3], d3w);
    }
    return d3w;
}

static uint32_t flash_d3_no_write(const f3mem_t *m, f3regs_t *r, uint32_t a4)
{
    uint16_t d3w = rd16(m, a4 + 0x46u);
    if ((int8_t)rd8(m, a4 + 0x3Au) >= 0) {
        r->d[3] = 2u;
        return 2u;
    }
    r->d[3] = set_word(r->d[3], d3w);
    return d3w;
}

static void damp_vel_and_move(const f3mem_t *m, f3regs_t *r, uint32_t a4, int shift)
{
    int32_t vx = (int32_t)rd32(m, a4 + 0x18u);
    int32_t vy = (int32_t)rd32(m, a4 + 0x1Cu);
    int32_t sx = vx >> shift;
    int32_t sy = vy >> shift;

    r->d[0] = (uint32_t)sx;
    r->d[1] = (uint32_t)sy;
    if (sx <= 1 && sx >= -1 && sy <= 1 && sy >= -1) {
        wr32(m, a4 + 0x18u, 0u);
        wr32(m, a4 + 0x1Cu, 0u);
    } else {
        vx -= sx;
        vy -= sy;
        wr32(m, a4 + 0x18u, (uint32_t)vx);
        wr32(m, a4 + 0x1Cu, (uint32_t)vy);
        r->d[0] = (uint32_t)vx;
        r->d[1] = (uint32_t)vy;
        wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + (uint32_t)vx);
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + (uint32_t)vy);
    }
}

static int probe_arm_hitbox(const f3mem_t *m, f3regs_t *r, uint32_t a4, uint32_t a5,
                            uint32_t pos_off, uint32_t hp_off, uint32_t frame_off, uint32_t flash_off,
                            uint32_t tbl_pos, uint32_t tbl_neg,
                            uint32_t part_id, uint32_t d4_val, uint32_t next_state,
                            uint32_t ret1, uint32_t ret2, uint32_t ret3, uint32_t ret4)
{
    int16_t hp = (int16_t)rd16(m, a4 + hp_off);
    uint16_t idx = rd16(m, a4 + frame_off);
    uint32_t tbl, box;

    if (hp >= 0) {
        uint16_t cidx = (idx <= 6u) ? idx : 3u;
        r->d[0] = set_word(r->d[0], (uint16_t)(cidx << 2));
        box = tbl_pos + (uint32_t)((int32_t)(int16_t)r->d[0] * 4);
        r->a[0] = box + 12u;
        r->d[2] = rd32(m, a4 + pos_off) + rd32(m, box);
        r->d[3] = rd32(m, a4 + pos_off) + rd32(m, box + 4u);
        r->d[4] = rd32(m, a4 + pos_off + 4u) + rd32(m, box + 8u);
        r->d[5] = rd32(m, a4 + pos_off + 4u) + rd32(m, box + 12u);
        push_long(m, r, ret1);
        if (sub_025676(m, r) < 0) return -1;
        r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);
        if ((uint16_t)r->d[0] != 0u) {
            uint16_t dmg = (uint16_t)(r->d[0] & 0x3FFFu);
            if (rd16(m, a4 + frame_off) >= 0x000Eu) {
                dmg <<= 1;
            }
            r->d[0] = set_word(r->d[0], dmg);
            if (rd16(m, a4 + 0x74u) == 0u) {
                hp = (int16_t)(hp - (int16_t)dmg);
                if (hp < 0x0437) {
                    hp = 0x0437;
                }
                wr16(m, a4 + hp_off, (uint16_t)hp);
            } else {
                hp = (int16_t)(hp - (int16_t)dmg);
                wr16(m, a4 + hp_off, (uint16_t)hp);
                if (hp < 0) {
                    r->d[0] = 0x00010000u;
                    push_long(m, r, ret2);
                    Gl_001F24(m, r);
                    wr16(m, a5 - 0x4732u, (uint16_t)(rd16(m, a5 - 0x4732u) + 5u));
                    r->a[0] = a4 + pos_off;
                    r->d[0] = part_id;
                    r->d[4] = d4_val;
                    push_long(m, r, ret3);
                    if (Gl_0732E0(m, r) < 0) return -1;
                    wr32(m, a4 + 0x04u, next_state);
                    return 0;
                }
            }
            if ((int8_t)rd8(m, a4 + 0x3Au) < 0 && (int8_t)rd8(m, a4 + flash_off) < 0) {
                wr8(m, a4 + flash_off, 1u);
            }
        }
    } else {
        int16_t sidx = (int16_t)(idx - 7u);
        if (sidx < 0) {
            sidx = 3;
        }
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)sidx << 2));
        tbl = tbl_neg;
        box = tbl + (uint32_t)((int32_t)(int16_t)r->d[0] * 4);
        r->a[0] = box + 12u;
        r->d[2] = rd32(m, a4 + pos_off) + rd32(m, box);
        r->d[3] = rd32(m, a4 + pos_off) + rd32(m, box + 4u);
        r->d[4] = rd32(m, a4 + pos_off + 4u) + rd32(m, box + 8u);
        r->d[5] = rd32(m, a4 + pos_off + 4u) + rd32(m, box + 12u);
        push_long(m, r, ret4);
        if (sub_025676(m, r) < 0) return -1;
        r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);
        if ((uint16_t)r->d[0] != 0u) {
            uint16_t dmg = (uint16_t)(r->d[0] & 0x3FFFu);
            int16_t bhp = (int16_t)(rd16(m, a4 + 0x36u) - dmg);
            r->d[0] = set_word(r->d[0], dmg);
            wr16(m, a4 + 0x36u, (uint16_t)bhp);
            if (bhp < 0) {
                return -1;                         /* 0x072E30 (no capture reaches it yet, not counted) */
            }
            if ((int8_t)rd8(m, a4 + 0x3Au) < 0) {
                wr8(m, a4 + 0x3Au, 1u);
            }
        }
    }
    return 0;
}

static int probe_shoulder_hitbox(const f3mem_t *m, f3regs_t *r, uint32_t a4, uint32_t a5,
                                 uint32_t pos_off, uint32_t hp_off, uint32_t frame_off, uint32_t flash_off,
                                 uint32_t tbl1, uint32_t tbl2,
                                 uint32_t part_id, uint32_t d4_val, uint32_t next_state,
                                 uint32_t ret1, uint32_t ret2, uint32_t ret3, uint32_t ret4)
{
    int16_t hp = (int16_t)rd16(m, a4 + hp_off);
    uint16_t idx;
    uint32_t box;

    if (hp < 0) {
        return 0;
    }
    idx = rd16(m, a4 + frame_off);
    r->d[0] = set_word(r->d[0], (uint16_t)(idx << 2));
    box = tbl1 + (uint32_t)((int32_t)(int16_t)r->d[0] * 4);
    r->a[0] = box + 12u;
    r->d[2] = rd32(m, a4 + pos_off) + rd32(m, box);
    r->d[3] = rd32(m, a4 + pos_off) + rd32(m, box + 4u);
    r->d[4] = rd32(m, a4 + pos_off + 4u) + rd32(m, box + 8u);
    r->d[5] = rd32(m, a4 + pos_off + 4u) + rd32(m, box + 12u);
    push_long(m, r, ret1);
    if (sub_025676(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);
    if ((uint16_t)r->d[0] != 0u) {
        uint16_t dmg = (uint16_t)(r->d[0] & 0x3FFFu);
        r->d[0] = set_word(r->d[0], dmg);
        hp = (int16_t)(hp - (int16_t)dmg);
        wr16(m, a4 + hp_off, (uint16_t)hp);
        if (hp < 0) {
            if (rd8(m, a4 + 0x76u) == 0u) {
                goto broken;
            }
            hp = 1;
            wr16(m, a4 + hp_off, 1u);
        }
        if ((int8_t)rd8(m, a4 + 0x3Au) < 0 && (int8_t)rd8(m, a4 + flash_off) < 0) {
            wr8(m, a4 + flash_off, 1u);
        }
    }

    idx = rd16(m, a4 + frame_off);
    r->d[0] = set_word(r->d[0], (uint16_t)(idx << 2));
    box = tbl2 + (uint32_t)((int32_t)(int16_t)r->d[0] * 4);
    r->a[0] = box + 12u;
    r->d[2] = rd32(m, a4 + pos_off) + rd32(m, box);
    r->d[3] = rd32(m, a4 + pos_off) + rd32(m, box + 4u);
    r->d[4] = rd32(m, a4 + pos_off + 4u) + rd32(m, box + 8u);
    r->d[5] = rd32(m, a4 + pos_off + 4u) + rd32(m, box + 12u);
    push_long(m, r, ret2);
    if (sub_025676(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);
    if ((uint16_t)r->d[0] != 0u) {
        uint16_t dmg = (uint16_t)(r->d[0] & 0x3FFFu);
        r->d[0] = set_word(r->d[0], dmg);
        hp = (int16_t)(rd16(m, a4 + hp_off) - (int16_t)dmg);
        wr16(m, a4 + hp_off, (uint16_t)hp);
        if (hp < 0) {
            goto broken;
        }
        if ((int8_t)rd8(m, a4 + 0x3Au) < 0 && (int8_t)rd8(m, a4 + flash_off) < 0) {
            wr8(m, a4 + flash_off, 1u);
        }
    }
    return 0;

broken:
    r->d[0] = 0x00010000u;
    push_long(m, r, ret3);
    Gl_001F24(m, r);
    wr16(m, a5 - 0x4732u, (uint16_t)(rd16(m, a5 - 0x4732u) + 8u));
    r->a[0] = a4 + pos_off;
    r->d[0] = part_id;
    r->d[4] = d4_val;
    push_long(m, r, ret4);
    if (Gl_0732E0(m, r) < 0) return -1;
    wr32(m, a4 + 0x04u, next_state);
    return 0;
}

int Gl_071502(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t tgt;
    int32_t d0s, d2s, d3s;

    wr32(m, a4 + 0x04u, 0x0007153Cu);              /* 0x071502 move.l #$7153c,$4(a4) */
    wr8(m, a4 + 0x71u, 0u);                        /* 0x07150A sf.b $71(a4) */
    wr16(m, a4 + 0x66u, rd16(m, a4 + 0x64u));      /* 0x07150E move.w $64(a4),$66(a4) */
    wr16(m, a4 + 0x64u, 9u);                       /* 0x071514 move.w #$9,$64(a4) */
    wr16(m, a4 + 0x60u, 0x0028u);                  /* 0x07151A move.w #$28,$60(a4) */

    tgt = rd32(m, a4 + 0x6Cu);                     /* 0x071520 move.l ([$6c,a4],$8),d0 */
    d0s = (int32_t)rd32(m, tgt + 0x08u) >> 2;      /* 0x071528 asr.l #$2,d0 */
    wr8(m, a4 + 0x80u, 0u);                        /* 0x07152A move.b #$0,$80(a4) */
    d0s -= (int32_t)rd32(m, a4 + 0x08u);           /* 0x071530 sub.l $8(a4),d0 */
    r->d[0] = (uint32_t)d0s;
    if (d0s < 0) {                                 /* 0x071534 bpl $7153c */
        wr8(m, a4 + 0x80u, 0x80u);                 /* 0x071536 move.b #$80,$80(a4) */
    }

    /* 0x07153C: $60(a4) == 0x28, so subq #1 -> 0x27 >= 0 */
    wr16(m, a4 + 0x60u, 0x0027u);                  /* 0x07153C subq.w #$1,$60(a4) */
    r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x071542 movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    tgt = rd32(m, a4 + 0x6Cu);                     /* 0x071548 movem.l ([$6c,a4],$8),d2-d3 */
    d2s = (int32_t)rd32(m, tgt + 0x08u) >> 2;      /* 0x071552 asr.l #$2,d2 */
    d3s = (int32_t)rd32(m, tgt + 0x0Cu) + 0x8000;  /* 0x071554 addi.l #$8000,d3 */
    if (d3s < 0x4000) {
        d3s = 0x4000;
    } else if (d3s > 0x8000) {
        d3s = 0x8000;
    }
    r->d[2] = (uint32_t)d2s;
    r->d[3] = (uint32_t)d3s;
    push_long(m, r, 0x0007157Eu);                  /* 0x071578 jsr $a6c2.l */
    Gl_00A6C2(m, r);

    if ((uint16_t)r->d[1] > 0x0010u) {             /* 0x07157E cmpi.w #$10,d1 ; bls $715be */
        uint8_t diff;
        wr16(m, a4 + 0x82u, 0x0200u);              /* 0x071584 */
        r->d[1] = set_word(r->d[1], 0x0140u);      /* 0x07158A */
        diff = (uint8_t)(rd8(m, a4 + 0x80u) - (uint8_t)r->d[0] + 0x18u); /* 0x07158E..0x071594 */
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | diff;
        if (diff > 0x30u) {                        /* 0x071598 cmpi.b #$30,d2 ; bls $715aa */
            wr16(m, a4 + 0x82u, 0x00E0u);          /* 0x0715A0 */
            r->d[1] = set_word(r->d[1], 0x0500u);  /* 0x0715A6 */
        }
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | (r->d[0] & 0xFFu); /* 0x0715AA */
        r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x80u)); /* 0x0715AC */
        push_long(m, r, 0x000715B6u);              /* 0x0715B0 jsr $3a982.l */
        Gl_03A982(m, r);
        wr16(m, a4 + 0x80u, (uint16_t)r->d[0]);    /* 0x0715B6 */

        /* 0x071D2C */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x80u); /* 0x071D2C */
        r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x82u)); /* 0x071D30 */
        push_long(m, r, 0x00071D3Au);              /* 0x071D34 jsr $4b638.l */
        Gl_04B638(m, r);
        {
            int32_t ax = ((int32_t)(r->d[0] - rd32(m, a4 + 0x18u))) >> 3;
            int32_t ay = ((int32_t)(r->d[1] - rd32(m, a4 + 0x1Cu))) >> 3;
            uint32_t vx = rd32(m, a4 + 0x18u) + (uint32_t)ax;
            uint32_t vy = rd32(m, a4 + 0x1Cu) + (uint32_t)ay;
            wr32(m, a4 + 0x18u, vx);
            wr32(m, a4 + 0x1Cu, vy);
            r->d[0] = vx;
            r->d[1] = vy;
            wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + vx);
            wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + vy);
        }
    } else if (rd8(m, a5 - 0x34EFu) == 0u) {       /* 0x0715BE tst.b -$34ef(a5) ; beq $71d94 */
        /* 0x071D94 */
        damp_vel_and_move(m, r, a4, 3);
    } else {
        /* 0x0715C6 */
        uint16_t d0w;
        wr32(m, a4 + 0x04u, 0x0007160Cu);          /* 0x0715C6 */
        wr16(m, a4 + 0x7Au, 0u);                   /* 0x0715CE */
        wr32(m, a4 + 0x7Cu, 0x00071826u);          /* 0x0715D2 */
        d0w = (uint16_t)(-(int16_t)(rd16(m, a5 - 0x5CF0u) >> 1) + 7); /* 0x0715DA..0x0715E2 */
        wr16(m, a4 + 0x60u, d0w);                  /* 0x0715E4 */
        d0w = (uint16_t)(d0w + 0x0034u);           /* 0x0715E8 */
        r->d[0] = set_word(r->d[0], d0w);
        r->a[3] = a4 + 0x2B0u;                     /* 0x0715EC */
        push_long(m, r, 0x000715F6u);              /* 0x0715F0 jsr $49e5c.l */
        sub_049E5C(m, r);
        r->a[3] = a4 + 0x2BCu;                     /* 0x0715F6 */
        push_long(m, r, 0x00071600u);              /* 0x0715FA jsr $49e5c.l */
        sub_049E5C(m, r);
        push_word(m, r, 0x004Fu);                  /* 0x071600 */
        push_long(m, r, 0x0007160Au);              /* 0x071604 jsr $b562a.l */
        if (sub_0B562A(m, r) < 0) return -1;
        r->a[7] += 2u;                             /* 0x07160A */

        /* 0x07160C */
        push_long(m, r, 0x00071610u);              /* 0x07160C jsr $7388a(pc) */
        if (Gl_07388A(m, r) < 0) return -1;
        push_long(m, r, 0x00071614u);              /* 0x071610 jsr $73542(pc) */
        if (Gl_073542(m, r) < 0) return -1;
        if ((int16_t)r->d[0] < 0) {                /* 0x071614 bpl $71de0 */
            return -1;                             /* 0x071618 (no capture reaches it yet, not counted) */
        }
        /* 0x071DE0 */
        damp_vel_and_move(m, r, a4, 4);
    }

    /* 0x071E2A */
    push_long(m, r, 0x00071E2Eu);                  /* 0x071E2A jsr $73656(pc) */
    Gl_073656(m, r);
    if (rd32(m, a4 + 0x10u) == 0u) {               /* 0x071E2E tst.l $10(a4) ; bne $72968 */
        push_long(m, r, 0x00071E3Cu);              /* 0x071E36 jsr $25632.l */
        Gl_025632(m, r);
        r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]); /* 0x071E3C move.w d1,d0 */
        if ((uint16_t)r->d[0] != 0u) {             /* 0x071E3E beq $71ed4 */
            uint16_t dmg = (uint16_t)(r->d[0] & 0x3FFFu); /* 0x071E42 */
            r->d[0] = set_word(r->d[0], dmg);
            if ((int16_t)rd16(m, a4 + 0xB6u) < 0) { /* 0x071E46 tst.w $b6(a4) ; bmi $71ec0 */
                int16_t bhp = (int16_t)(rd16(m, a4 + 0x36u) - dmg);
                wr16(m, a4 + 0x36u, (uint16_t)bhp);
                if (bhp < 0) {
                    return -1;                     /* 0x072E30 (no capture reaches it yet, not counted) */
                }
                if ((int8_t)rd8(m, a4 + 0x3Au) < 0) {
                    wr8(m, a4 + 0x3Au, 1u);
                }
            } else {
                int16_t hp;
                if (rd16(m, a4 + 0xBCu) >= 0x0007u) { /* 0x071E4C cmpi.w #$7,$bc(a4) ; bcs $71e56 */
                    dmg <<= 1;                     /* 0x071E54 add.w d0,d0 */
                    r->d[0] = set_word(r->d[0], dmg);
                }
                hp = (int16_t)(rd16(m, a4 + 0xB6u) - dmg);
                if (rd16(m, a4 + 0x74u) == 0u) {   /* 0x071E56 tst.w $74(a4) ; bne $71e70 */
                    if (hp < 0x0437) {
                        hp = 0x0437;
                    }
                    wr16(m, a4 + 0xB6u, (uint16_t)hp);
                    if ((int8_t)rd8(m, a4 + 0xB4u) < 0) {
                        wr8(m, a4 + 0xB4u, 1u);
                    }
                } else {
                    wr16(m, a4 + 0xB6u, (uint16_t)hp);
                    if (hp < 0) {
                        r->d[0] = 0x00010000u;
                        push_long(m, r, 0x00071E82u); /* 0x071E7C jsr $1f24.l */
                        Gl_001F24(m, r);
                        wr16(m, a5 - 0x4732u, (uint16_t)(rd16(m, a5 - 0x4732u) + 5u));
                        r->a[0] = a4 + 0xA0u;
                        r->d[0] = 0u;
                        r->d[4] = 0u;
                        push_long(m, r, 0x00071E92u); /* 0x071E8E jsr $732e0(pc) */
                        if (Gl_0732E0(m, r) < 0) return -1;
                        wr32(m, a4 + 0x28u, 0x00001500u);
                        wr32(m, a4 + 0x2Cu, 0x00000F00u);
                        wr16(m, a4 + 0xBCu, 7u);
                        wr32(m, a4 + 0x04u, 0x0007197Au);
                    } else if ((int8_t)rd8(m, a4 + 0xB4u) < 0) {
                        wr8(m, a4 + 0xB4u, 1u);
                    }
                }
            }
        }

        /* 0x071ED4 */
        if (probe_arm_hitbox(m, r, a4, a5, 0xC0u, 0xD6u, 0xDCu, 0xD4u,
                             0x00071FD0u, 0x00072040u, 1u, 0u, 0x000719C2u,
                             0x00071F0Au, 0x00071F4Au, 0x00071F5Au, 0x00071FACu) < 0) {
            return -1;
        }
        /* 0x0720B0 */
        if (probe_arm_hitbox(m, r, a4, a5, 0xE0u, 0xF6u, 0xFCu, 0xF4u,
                             0x000721ACu, 0x0007221Cu, 2u, 1u, 0x00071A42u,
                             0x000720E6u, 0x00072126u, 0x00072136u, 0x00072188u) < 0) {
            return -1;
        }
        /* 0x07228C */
        if (probe_shoulder_hitbox(m, r, a4, a5, 0x100u, 0x116u, 0x11Cu, 0x114u,
                                  0x0007235Eu, 0x0007244Eu, 3u, 0u, 0x00071AC2u,
                                  0x000722BAu, 0x0007230Cu, 0x00072342u, 0x00072352u) < 0) {
            return -1;
        }
        /* 0x07253E */
        if (probe_shoulder_hitbox(m, r, a4, a5, 0x120u, 0x136u, 0x13Cu, 0x134u,
                                  0x00072610u, 0x00072700u, 4u, 1u, 0x00071B42u,
                                  0x0007256Cu, 0x000725BEu, 0x000725F4u, 0x00072604u) < 0) {
            return -1;
        }
        /* 0x0727F0 / 0x0728AC: skipped while $64(a4) == 9 (!= 3 and != 4) */
        goto L_0729CE;
    }

    /* 0x072968 */
    r->a[0] = a4 + 0x3Cu;                      /* 0x072968 jsr $307f4.l (lea $3c(a4),a0 + Gl_0307F8) */
    push_long(m, r, 0x0007296Eu);
    Gl_0307F8(m, r);
    if ((uint16_t)r->d[1] != 0u) {             /* 0x07296E beq $729ce */
        uint16_t dmg = (uint16_t)((uint16_t)(r->d[1] & 0x3FFFu) >> 4);
        r->d[0] = set_word(r->d[0], dmg);
        if ((int16_t)rd16(m, a4 + 0xB6u) >= 0) {
            int16_t hp = (int16_t)rd16(m, a4 + 0xB6u);
            if (hp > 0x3C) {
                hp = (int16_t)(hp - dmg);
                if (hp < 0x3C) {
                    hp = 0x3C;
                }
                wr16(m, a4 + 0xB6u, (uint16_t)hp);
            }
            if ((int8_t)rd8(m, a4 + 0xB4u) < 0) {
                wr8(m, a4 + 0xB4u, 1u);
            }
        } else {
            int16_t hp = (int16_t)rd16(m, a4 + 0x36u);
            if (hp > 0x3C) {
                hp = (int16_t)(hp - dmg);
                if (hp < 0x3C) {
                    hp = 0x3C;
                }
                wr16(m, a4 + 0x36u, (uint16_t)hp);
            }
            if ((int8_t)rd8(m, a4 + 0x3Au) < 0) {
                wr8(m, a4 + 0x3Au, 1u);
            }
        }
    }

L_0729CE:
    /* 0x0729CE */
    if (rd16(m, a4 + 0x6Au) < 0x7FFFu) {       /* 0x0729CE..0x0729DA */
        wr16(m, a4 + 0x6Au, (uint16_t)(rd16(m, a4 + 0x6Au) + 1u));
    }
    wr16(m, a4 + 0x72u, (uint16_t)(rd16(m, a4 + 0x72u) + 1u)); /* 0x0729E0 */
    push_long(m, r, 0x000729EAu);              /* 0x0729E4 jsr $3a8ea.l */
    sub_03A8EA(m, r);
    wr32(m, a4 + 0x6Cu, r->a[1]);              /* 0x0729EA move.l a1,$6c(a4) */
    if ((int8_t)rd8(m, a4 + 0x3Au) >= 0) {     /* 0x0729EE..0x0729F4 */
        wr8(m, a4 + 0x3Au, (uint8_t)(rd8(m, a4 + 0x3Au) - 1u));
    }

    if (rd16(m, a4 + 0x11Cu) == 0x000Eu) {     /* 0x0729F8 cmpi.w #$e,$11c(a4) ; bne $72abe */
        if ((int16_t)rd16(m, a4 + 0x116u) >= 0) { /* 0x072A02 */
            flash_d3(m, r, a4, 0x114u);
            r->a[0] = 0x000C3804u;
            r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x11Cu));
            r->d[0] = rd32(m, a4 + 0x100u);
            r->d[1] = rd32(m, a4 + 0x104u);
            r->d[2] = rd32(m, a4 + 0x10u) - 0x100u;
            if ((int32_t)r->d[2] < 0) {
                push_long(m, r, 0x00072A4Cu);
                Gl_02DB44(m, r);
            } else {
                push_long(m, r, 0x00072A5Au);
                Gl_029BD8(m, r);
            }
            wr16(m, a4 + 0x110u, (uint16_t)r->d[0]);
            wr16(m, a4 + 0x112u, (uint16_t)r->d[1]);
        }
        if ((int16_t)rd16(m, a4 + 0x136u) >= 0) { /* 0x072A60 */
            flash_d3(m, r, a4, 0x134u);
            r->a[0] = 0x000C37AAu;
            r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x13Cu));
            r->d[0] = rd32(m, a4 + 0x120u);
            r->d[1] = rd32(m, a4 + 0x124u);
            r->d[2] = rd32(m, a4 + 0x10u) - 0x100u;
            if ((int32_t)r->d[2] < 0) {
                push_long(m, r, 0x00072AAAu);
                Gl_02DB44(m, r);
            } else {
                push_long(m, r, 0x00072AB8u);
                Gl_029BD8(m, r);
            }
            wr16(m, a4 + 0x130u, (uint16_t)r->d[0]);
            wr16(m, a4 + 0x132u, (uint16_t)r->d[1]);
        }
    }

    /* 0x072ABE */
    if (rd8(m, a4 + 0xB5u) != 0u) {
        flash_d3(m, r, a4, 0xB4u);
        r->a[0] = 0x000C385Eu;
        r->d[5] = set_word(r->d[5], rd16(m, a4 + 0xBCu));
        r->d[0] = rd32(m, a4 + 0xA0u);
        r->d[1] = rd32(m, a4 + 0xA4u);
        r->d[2] = rd32(m, a4 + 0x10u);
        if (r->d[2] == 0u) {
            push_long(m, r, 0x00072B02u);
            Gl_02DB44(m, r);
        } else {
            push_long(m, r, 0x00072B0Au);
            Gl_029BD8(m, r);
        }
    }
    if (rd8(m, a4 + 0xD5u) != 0u) {            /* 0x072B0A */
        flash_d3(m, r, a4, 0xD4u);
        r->a[0] = 0x000C390Cu;
        r->d[5] = set_word(r->d[5], rd16(m, a4 + 0xDCu));
        r->d[0] = rd32(m, a4 + 0xC0u);
        r->d[1] = rd32(m, a4 + 0xC4u);
        r->d[2] = rd32(m, a4 + 0x10u);
        if (r->d[2] == 0u) {
            push_long(m, r, 0x00072B4Eu);
            Gl_02DB44(m, r);
        } else {
            push_long(m, r, 0x00072B5Cu);
            Gl_029BD8(m, r);
        }
        wr16(m, a4 + 0xD0u, (uint16_t)r->d[0]);
        wr16(m, a4 + 0xD2u, (uint16_t)r->d[1]);
    }
    if (rd8(m, a4 + 0xF5u) != 0u) {            /* 0x072B62 */
        flash_d3(m, r, a4, 0xF4u);
        r->a[0] = 0x000C38A6u;
        r->d[5] = set_word(r->d[5], rd16(m, a4 + 0xFCu));
        r->d[0] = rd32(m, a4 + 0xE0u);
        r->d[1] = rd32(m, a4 + 0xE4u);
        r->d[2] = rd32(m, a4 + 0x10u);
        if (r->d[2] == 0u) {
            push_long(m, r, 0x00072BA6u);
            Gl_02DB44(m, r);
        } else {
            push_long(m, r, 0x00072BB4u);
            Gl_029BD8(m, r);
        }
        wr16(m, a4 + 0xF0u, (uint16_t)r->d[0]);
        wr16(m, a4 + 0xF2u, (uint16_t)r->d[1]);
    }
    if (rd16(m, a4 + 0x11Cu) != 0x000Eu) {     /* 0x072BBA */
        if ((int16_t)rd16(m, a4 + 0x116u) >= 0) {
            flash_d3(m, r, a4, 0x114u);
            r->a[0] = 0x000C3804u;
            r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x11Cu));
            r->d[0] = rd32(m, a4 + 0x100u);
            r->d[1] = rd32(m, a4 + 0x104u);
            r->d[2] = rd32(m, a4 + 0x10u) - 0x100u;
            if ((int32_t)r->d[2] < 0) {
                push_long(m, r, 0x00072C0Eu);
                Gl_02DB44(m, r);
            } else {
                push_long(m, r, 0x00072C1Cu);
                Gl_029BD8(m, r);
            }
            wr16(m, a4 + 0x110u, (uint16_t)r->d[0]);
            wr16(m, a4 + 0x112u, (uint16_t)r->d[1]);
        }
        if ((int16_t)rd16(m, a4 + 0x136u) >= 0) {
            flash_d3(m, r, a4, 0x134u);
            r->a[0] = 0x000C37AAu;
            r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x13Cu));
            r->d[0] = rd32(m, a4 + 0x120u);
            r->d[1] = rd32(m, a4 + 0x124u);
            r->d[2] = rd32(m, a4 + 0x10u) - 0x100u;
            if ((int32_t)r->d[2] < 0) {
                push_long(m, r, 0x00072C6Cu);
                Gl_02DB44(m, r);
            } else {
                push_long(m, r, 0x00072C7Au);
                Gl_029BD8(m, r);
            }
            wr16(m, a4 + 0x130u, (uint16_t)r->d[0]);
            wr16(m, a4 + 0x132u, (uint16_t)r->d[1]);
        }
    }

    if (rd8(m, a4 + 0x14Cu) != 0u) {           /* 0x072C80 */
        flash_d3_no_write(m, r, a4);
        r->a[0] = 0x000C39DEu;
        r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x14Eu));
        r->d[0] = rd32(m, a4 + 0x140u);
        r->d[1] = rd32(m, a4 + 0x144u);
        r->d[2] = rd32(m, a4 + 0x10u);
        if (r->d[2] == 0u) {
            push_long(m, r, 0x00072CAEu);
            Gl_02DB44(m, r);
        } else {
            r->d[2] += 0x100u;
            push_long(m, r, 0x00072CBCu);
            Gl_029BD8(m, r);
        }
    }
    if (rd8(m, a4 + 0x15Cu) != 0u) {           /* 0x072CBC */
        flash_d3_no_write(m, r, a4);
        r->a[0] = 0x000C3972u;
        r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x15Eu));
        r->d[0] = rd32(m, a4 + 0x150u);
        r->d[1] = rd32(m, a4 + 0x154u);
        r->d[2] = rd32(m, a4 + 0x10u);
        if (r->d[2] == 0u) {
            push_long(m, r, 0x00072CEAu);
            Gl_02DB44(m, r);
        } else {
            r->d[2] += 0x100u;
            push_long(m, r, 0x00072CF8u);
            Gl_029BD8(m, r);
        }
    }
    if (rd8(m, a4 + 0x16Cu) != 0u) {           /* 0x072CF8 */
        flash_d3_no_write(m, r, a4);
        r->a[0] = 0x000C3A4Au;
        r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x16Eu));
        r->d[0] = rd32(m, a4 + 0x08u);
        r->d[1] = rd32(m, a4 + 0x0Cu);
        r->d[2] = rd32(m, a4 + 0x10u);
        if (r->d[2] == 0u) {
            push_long(m, r, 0x00072D26u);
            Gl_02DB44(m, r);
            wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);
            wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
            wr8(m, a4 + 0x44u, 0u);
        } else {
            r->d[2] += 0x200u;
            push_long(m, r, 0x00072D40u);
            Gl_029BD8(m, r);
            wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);
            wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
            wr8(m, a4 + 0x44u, (uint8_t)r->d[4]);
        }
    }
    if (rd8(m, a4 + 0x17Cu) != 0u) {           /* 0x072D4A */
        flash_d3_no_write(m, r, a4);
        r->a[0] = 0x000C3A80u;
        r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x17Eu));
        r->d[0] = rd32(m, a4 + 0x170u);
        r->d[1] = rd32(m, a4 + 0x174u);
        r->d[2] = rd32(m, a4 + 0x10u);
        if (r->d[2] == 0u) {
            push_long(m, r, 0x00072D78u);
            Gl_02DB44(m, r);
        } else {
            r->d[2] += 0x300u;
            push_long(m, r, 0x00072D86u);
            Gl_029BD8(m, r);
        }
    }
    if (rd8(m, a4 + 0x18Cu) != 0u) {           /* 0x072D86 */
        flash_d3_no_write(m, r, a4);
        r->a[0] = 0x000C3A86u;
        r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x18Eu));
        r->d[0] = rd32(m, a4 + 0x180u);
        r->d[1] = rd32(m, a4 + 0x184u);
        r->d[2] = rd32(m, a4 + 0x10u);
        if (r->d[2] == 0u) {
            push_long(m, r, 0x00072DB4u);
            Gl_02D904(m, r);
        } else {
            r->d[2] += 0x400u;
            push_long(m, r, 0x00072DC2u);
            Gl_029AB2(m, r);
        }
    }
    if (rd8(m, a4 + 0x19Cu) != 0u) {           /* 0x072DC2 */
        flash_d3_no_write(m, r, a4);
        r->a[0] = 0x000C3A8Cu;
        r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x19Eu));
        r->d[0] = rd32(m, a4 + 0x190u);
        r->d[1] = rd32(m, a4 + 0x194u);
        r->d[2] = rd32(m, a4 + 0x10u);
        if (r->d[2] == 0u) {
            push_long(m, r, 0x00072DF0u);
            Gl_02D904(m, r);
        } else {
            r->d[2] += 0x400u;
            push_long(m, r, 0x00072DFEu);
            Gl_029AB2(m, r);
        }
    }

    push_long(m, r, 0x00072E02u);              /* 0x072DFE jsr $737d0(pc) */
    if (Gl_0737D0(m, r) < 0) return -1;
    push_long(m, r, 0x00072E06u);              /* 0x072E02 jsr $73968(pc) */
    r->d[7] = 7u;                              /* 0x07396C moveq #$7,d7 clears upper D7 (Gl_073968 bug) */
    if (Gl_073968(m, r) < 0) return -1;

    if (rd16(m, a4 + 0x64u) != 0u && (int16_t)rd16(m, a4 + 0x36u) >= 0) {
        if (rd32(m, a4 + 0x10u) == 0u) {
            push_long(m, r, 0x00072E20u);      /* 0x072E1A jsr $30738.l */
            Gl_030738(m, r);
        } else {
            r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x44u);
            r->d[2] = 5u;
            push_long(m, r, 0x00072E2Eu);      /* 0x072E28 jsr $3058a.l */
            Gl_03058A(m, r);
        }
    }
    r->a[7] += 4u;                             /* 0x072E2E rts */
    return 0;
}
