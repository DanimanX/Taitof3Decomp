/* ROM 0x066168: select aiming mode 1 or 2 by A4+0x41 high nibble vs difficulty, then run 0x066256. */
#include "gl_auto.h"

static int call_at(const f3mem_t *m, f3regs_t *r, uint32_t pc,
                   int (*fn)(const f3mem_t *, f3regs_t *))
{
    push_long(m, r, pc);
    return fn(m, r);
}

/* ROM 0x02A0D4: project the two coordinates with signed word division. */
static int s_02A0D4(const f3mem_t *m, f3regs_t *r)
{
    int16_t scale = (int16_t)rd16(m, r->a[5] - 0x40FCu);
    r->d[2] = set_word(r->d[2], (uint16_t)scale);
    if (scale == 0)
        return -1;
    r->d[1] -= rd32(m, r->a[5] - 0x4100u);
    for (unsigned i = 0; i < 2u; ++i) {
        int64_t numerator = (int32_t)r->d[i];
        int64_t quotient = numerator / scale;
        if (quotient >= -32768 && quotient <= 32767)
            r->d[i] = ((uint32_t)(uint16_t)(numerator % scale) << 16) | (uint16_t)quotient;
    }
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x04B69A: choose the nearest sprite heading. */
static int s_04B69A(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    uint8_t rounded = (uint8_t)(r->d[0] + 4u) & 0xF8u;
    uint8_t heading = rounded & 0xF0u;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | heading;
    if ((rounded & 8u) != 0u) {
        uint8_t difference = (uint8_t)(heading - r->d[1]);
        if ((int8_t)difference < 0)
            difference = (uint8_t)(0u - difference);
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | difference;
        if (difference <= 16u) {
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[1];
            r->a[7] += 4u;
            return 0;
        }
    }
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | heading;
    r->a[7] += 4u;
    return 0;
}

static int run_066256(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4], a5 = r->a[5];
    uint16_t difficulty = rd16(m, a5 - 0x5CF0u);

    /* 0x066256..0x06638A: update aiming and firing cooldown */
    uint16_t mode = rd16(m, obj + 0x70u);
    if (mode != 0u && rd16(m, obj + 0x34u) == 0u) {
        uint16_t aim_timer = rd16(m, obj + 0x74u);
        if ((int16_t)aim_timer >= 0) {
            --aim_timer;
            wr16(m, obj + 0x74u, aim_timer);
        }
        if ((int16_t)aim_timer < 0) {
            r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, obj + 0x24u);
            r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, obj + 0x26u);
            if (call_at(m, r, 0x066280u, Gl_04B4F6) != 0)
                return -1;
            wr8(m, obj + 0x78u, (uint8_t)r->d[0]);
            wr16(m, obj + 0x76u, (uint16_t)r->d[1]);
            r->d[0] = set_word(r->d[0], rd16(m, obj + 0x7Au));
            r->d[1] = set_word(r->d[1], 0x200u);
            r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, obj + 0x78u);
            if (call_at(m, r, 0x06629Au, Gl_03A982) != 0)
                return -1;
            wr16(m, obj + 0x7Au, (uint16_t)r->d[0]);
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, obj + 0x7Au);
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, obj + 0x7Eu);
            call_at(m, r, 0x0662ACu, s_04B69A);
            wr8(m, obj + 0x7Cu, (uint8_t)r->d[0]);
            wr8(m, obj + 0x7Eu, (uint8_t)r->d[1]);

            if (mode != 1u) {
                uint16_t shot_timer = rd16(m, obj + 0x72u);
                if ((int16_t)shot_timer >= 0) {
                    --shot_timer;
                    wr16(m, obj + 0x72u, shot_timer);
                }
                if ((int16_t)shot_timer < 0
                    && rd8(m, obj + 0x3Cu) == 0u && rd8(m, obj + 0x3Eu) == 0u) {
                    uint8_t sector = (uint8_t)(rd8(m, obj + 0x78u) - rd8(m, obj + 0x7Au) + 0x10u);
                    r->d[0] = (r->d[0] & 0xFFFFFF00u) | sector;
                    if (sector <= 0x20u) {
                        if (rd16(m, obj + 0x76u) > 0x60u) {
                            uint16_t y = (uint16_t)(rd16(m, obj + 0x26u) + 0x24u);
                            r->d[0] = set_word(r->d[0], y);
                            if (y <= 0xBCu) {
                                uint16_t x = (uint16_t)(rd16(m, obj + 0x24u) + 0x72u);
                                r->d[0] = set_word(r->d[0], x);
                                /* 0x066318..0x06637E (no capture reaches it yet, not counted) */
                                if (x <= 0xE4u)
                                    return -1;
                                r->d[0] = set_word(r->d[0], (uint16_t)(0x16u - difficulty));
                                wr16(m, obj + 0x72u, (uint16_t)r->d[0]);
                            }
                        } else {
                            r->d[0] = set_word(r->d[0], (uint16_t)(0x16u - difficulty));
                            wr16(m, obj + 0x72u, (uint16_t)r->d[0]);
                        }
                    }
                }
            }
        }
    }

    /* 0x06638E..0x0663A8: project position and count collision hits */
    r->d[0] = rd32(m, obj + 8u);
    r->d[1] = rd32(m, obj + 0x14u);
    if (call_at(m, r, 0x06639Cu, s_02A0D4) != 0)
        return -1;
    wr16(m, obj + 0x48u, (uint16_t)r->d[0]);
    wr16(m, obj + 0x4Au, (uint16_t)r->d[1]);
    if (call_at(m, r, 0x0663A8u, Gl_030798) != 0)
        return -1;
    wr16(m, obj + 0x34u, (uint16_t)r->d[1]);
    if ((uint16_t)r->d[1] != 0u) {
        /* 0x0663AE..0x0663BC (no capture reaches it yet, not counted) */
        return -1;
    }

    /* 0x0663C2..0x0663DE: update scroll-relative y and flash palette */
    r->d[0] = rd32(m, obj + 0x14u) - rd32(m, a5 - 0x2964u);
    wr32(m, obj + 0xCu, r->d[0]);
    r->d[3] = set_word(r->d[3], rd16(m, obj + 0x46u));
    uint16_t flash = rd16(m, obj + 0x3Au);
    if ((int16_t)flash >= 0) {
        --flash;
        wr16(m, obj + 0x3Au, flash);
        if ((int16_t)flash >= 0)
            r->d[3] = 2u;
    }

    /* 0x0663E0..0x06640E: submit two sprites */
    for (unsigned i = 0; i < 2u; ++i) {
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, obj + 0x48u);
        r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, obj + 0x4Au);
        r->d[5] = rd8(m, obj + (i == 0u ? 0x7Cu : 0x64u)) >> 4;
        r->a[0] = i == 0u ? 0x0C336Au : 0x0C330Au;
        if (call_at(m, r, i == 0u ? 0x0663FAu : 0x066414u, Gl_02A514) != 0)
            return -1;
    }

    /* 0x066414..0x066420: keep projected screen coordinates and check despawn */
    wr16(m, obj + 0x24u, (uint16_t)r->d[0]);
    wr16(m, obj + 0x26u, (uint16_t)r->d[1]);
    if ((int16_t)rd16(m, obj + 0x26u) < -184) {
        /* 0x066422..0x06642A (no capture reaches it yet, not counted) */
        return -1;
    }

    /* 0x06642C..0x066432: tail call to Gl_03058A */
    r->d[2] = set_word(r->d[2], 2u);
    r->d[4] = 0u;
    return Gl_03058A(m, r);
}

int Gl_066168(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t d0 = (uint16_t)(rd8(m, a4 + 0x41u) >> 4);   /* 0x066168..0x06616E moveq #0; move.b $41(a4), d0; lsr.b #4, d0 */

    r->d[0] = (uint32_t)d0;
    if (d0 == 0u || d0 > rd16(m, a5 - 0x5CF0u)) {        /* 0x066170..0x066176 beq; cmp.w -$5cf0(a5), d0; bls */
        wr32(m, a4 + 0x04u, 0x00066256u);                /* 0x066178 move.l #$66256, $4(a4) */
        wr16(m, a4 + 0x70u, 1u);                         /* 0x066180 move.w #1, $70(a4) */
    } else {
        wr32(m, a4 + 0x04u, 0x00066256u);                /* 0x06618A move.l #$66256, $4(a4) */
        wr16(m, a4 + 0x70u, 2u);                         /* 0x066192 move.w #2, $70(a4) */
    }
    return run_066256(m, r);                             /* 0x066186 / 0x066198 bra.w $66256 */
}
