/* ROM 0x06619C: run scripted movement via 0x04B736/0x04B8B2, update heading at A4+0x62..0x66, and continue at 0x066256. */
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

/* ROM 0x04B736: advance script pointer A4+0x14C and dispatch command word. */
static int s_04B736(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = rd32(m, a4 + 0x14Cu);
    uint16_t d0;

    for (;;) {
        d0 = rd16(m, a0);
        a0 += 2u;
        r->a[0] = a0;
        r->d[0] = set_word(r->d[0], d0);
        wr16(m, a4 + 0x142u, d0);
        switch (d0) {
        case 0:
            return Gl_04B766(m, r);
        case 1:
            r->a[7] += 4u;
            return 0;
        case 2:
            r->a[0] = a4 + 0x3Cu;
            push_long(m, r, 0x0004B75Eu);
            Gl_030884(m, r);
            wr16(m, a4, 0u);
            r->a[7] += 8u;
            return 2;
        case 3:
            a0 = rd32(m, a0);
            r->a[0] = a0;
            break;
        default:
            return -1;
        }
    }
}

static int run_066256(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4], a5 = r->a[5];
    uint16_t difficulty = rd16(m, a5 - 0x5CF0u);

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
        uint16_t health = (uint16_t)(rd16(m, obj + 0x36u) - r->d[1]);
        wr16(m, obj + 0x36u, health);
        if ((int16_t)health < 0)
            return -1;
        if ((int16_t)rd16(m, obj + 0x3Au) < 0)
            wr16(m, obj + 0x3Au, 1u);
    }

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

    for (unsigned i = 0; i < 2u; ++i) {
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, obj + 0x48u);
        r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, obj + 0x4Au);
        r->d[5] = rd8(m, obj + (i == 0u ? 0x7Cu : 0x64u)) >> 4;
        r->a[0] = i == 0u ? 0x0C336Au : 0x0C330Au;
        if (call_at(m, r, i == 0u ? 0x0663FAu : 0x066414u, Gl_02A514) != 0)
            return -1;
    }

    wr16(m, obj + 0x24u, (uint16_t)r->d[0]);
    wr16(m, obj + 0x26u, (uint16_t)r->d[1]);
    if ((int16_t)rd16(m, obj + 0x26u) < -184) {
        r->a[0] = obj + 0x3Cu;
        if (call_at(m, r, 0x066428u, Gl_030884) != 0)
            return -1;
        wr16(m, obj, 0u);
        r->a[7] += 4u;
        return 0;
    }

    r->d[2] = set_word(r->d[2], 2u);
    r->d[4] = 0u;
    return Gl_03058A(m, r);
}

int Gl_06619C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t d0 = (uint16_t)(rd8(m, a4 + 0x41u) >> 4);   /* 0x06619C..0x0661A2 */
    int rc;

    r->d[0] = (uint32_t)d0;
    if (d0 == 0u || d0 > rd16(m, a5 - 0x5CF0u)) {        /* 0x0661A4..0x0661AA */
        wr16(m, a4 + 0x70u, 1u);                         /* 0x0661AC move.w #1, $70(a4) */
        for (;;) {
            push_long(m, r, 0x000661B8u);                /* 0x0661B2 jsr $4b736.l */
            rc = s_04B736(m, r);
            if (rc < 0)
                return -1;
            if (rc == 2)
                return 0;
            if (rd16(m, a4 + 0x142u) == 1u) {            /* 0x0661B8..0x0661BE beq.b $66168 */
                wr32(m, a4 + 0x04u, 0x00066256u);        /* 0x066178 */
                wr16(m, a4 + 0x70u, 1u);                 /* 0x066180 */
                return run_066256(m, r);                 /* 0x066186 */
            }
            wr32(m, a4 + 0x04u, 0x000661C8u);            /* 0x0661C0 */
            if (rd16(m, a4 + 0x140u) != 0u)              /* 0x0661C8..0x0661CC */
                break;
        }
    } else {
        wr16(m, a4 + 0x70u, 2u);                         /* 0x0661D0 move.w #2, $70(a4) */
        for (;;) {
            push_long(m, r, 0x000661DCu);                /* 0x0661D6 jsr $4b736.l */
            rc = s_04B736(m, r);
            if (rc < 0)
                return -1;
            if (rc == 2)
                return 0;
            if (rd16(m, a4 + 0x142u) == 1u) {            /* 0x0661DC..0x0661E2 beq.b $6618a */
                wr32(m, a4 + 0x04u, 0x00066256u);        /* 0x06618A */
                wr16(m, a4 + 0x70u, 2u);                 /* 0x066192 */
                return run_066256(m, r);                 /* 0x066198 */
            }
            wr32(m, a4 + 0x04u, 0x000661ECu);            /* 0x0661E4 */
            if (rd16(m, a4 + 0x140u) != 0u)              /* 0x0661EC..0x0661F0 */
                break;
        }
    }

    push_long(m, r, 0x000661F8u);                        /* 0x0661F2 jsr $4b8b2.l */
    if (Gl_04B8B2(m, r) < 0)
        return -1;
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x62u));    /* 0x0661F8 move.w $62(a4), d0 */
    r->d[1] = set_word(r->d[1], 0x0400u);                /* 0x0661FC move.w #$400, d1 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x158u); /* 0x066200 move.b $158(a4), d2 */
    push_long(m, r, 0x0006620Au);                        /* 0x066204 jsr $3a982.l */
    if (Gl_03A982(m, r) < 0)
        return -1;
    wr16(m, a4 + 0x62u, (uint16_t)r->d[0]);              /* 0x06620A move.w d0, $62(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x62u); /* 0x06620E move.b $62(a4), d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a4 + 0x66u); /* 0x066212 move.b $66(a4), d1 */
    push_long(m, r, 0x0006621Cu);                        /* 0x066216 jsr $4b69a.l */
    s_04B69A(m, r);
    wr8(m, a4 + 0x64u, (uint8_t)r->d[0]);                /* 0x06621C move.b d0, $64(a4) */
    wr8(m, a4 + 0x66u, (uint8_t)r->d[1]);                /* 0x066220 move.b d1, $66(a4) */
    return run_066256(m, r);                             /* 0x066224 bra.b $66256 */
}
