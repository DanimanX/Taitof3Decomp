/* ROM 0x03F9E2: initialize match/continue screen state and wait for player start or timer expiry. */
#include "kk_auto.h"

static int yield_frame(const f3mem_t *m, f3regs_t *r, uint16_t frames, uint32_t resume)
{
    push_word(m, r, frames);
    push_long(m, r, resume);
    r->pc = 0x000A86u;
    return 0;
}

/* ROM 0x001FC6: fill D1/2 words at A0 with D0.w. */
static int sKk_001FC6(const f3mem_t *m, f3regs_t *r)
{
    uint16_t fill = (uint16_t)(r->d[0] & 0xFFFFu);
    uint32_t d1 = r->d[1] >> 1;
    uint16_t cnt = (uint16_t)((d1 & 0xFFFFu) - 1u);
    uint32_t a0 = r->a[0];

    for (;;) {
        wr16(m, a0, fill);
        a0 += 2u;
        cnt = (uint16_t)(cnt - 1u);
        if (cnt == 0xFFFFu)
            break;
    }
    r->d[1] = (d1 & 0xFFFF0000u) | 0xFFFFu;
    r->a[0] = a0;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x001FC4: clear D1 bytes (D1/2 words) at A0. */
static int sKk_001FC4(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] &= 0xFFFF0000u;
    return sKk_001FC6(m, r);
}

/* ROM 0x0025CA: mask D1/2 words at A0 with 0xFE00. */
static int sKk_0025CA(const f3mem_t *m, f3regs_t *r)
{
    uint16_t mask = 0xFE00u;
    uint32_t d1 = r->d[1] >> 1;
    uint16_t cnt = (uint16_t)((d1 & 0xFFFFu) - 1u);
    uint32_t a0 = r->a[0];

    r->d[0] = set_word(r->d[0], mask);
    for (;;) {
        wr16(m, a0, (uint16_t)(rd16(m, a0) & mask));
        a0 += 2u;
        cnt = (uint16_t)(cnt - 1u);
        if (cnt == 0xFFFFu)
            break;
    }
    r->d[1] = (d1 & 0xFFFF0000u) | 0xFFFFu;
    r->a[0] = a0;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0024D6: clear playfield 0 (0x610000) and line scroll 0 (0x62A000). */
static int sKk_0024D6(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00610000u;
    r->d[1] = 0x00001000u;
    push_long(m, r, 0x000024E8u);
    sKk_001FC4(m, r);
    r->a[0] = 0x0062A000u;
    r->d[1] = 0x00000200u;
    r->d[0] = set_word(r->d[0], 0x003Fu);
    return sKk_001FC6(m, r);
}

/* ROM 0x0024FE: clear playfield 1 (0x611000) and line scroll 1 (0x62A200). */
static int sKk_0024FE(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00611000u;
    r->d[1] = 0x00001000u;
    push_long(m, r, 0x00002510u);
    sKk_001FC4(m, r);
    r->a[0] = 0x0062A200u;
    r->d[1] = 0x00000200u;
    r->d[0] = set_word(r->d[0], 0x003Fu);
    return sKk_001FC6(m, r);
}

/* ROM 0x002526: clear playfield 2 (0x612000), line scroll 2 (0x62A400), and line RAM. */
static int sKk_002526(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00612000u;
    r->d[1] = 0x00001000u;
    push_long(m, r, 0x00002538u);
    sKk_001FC4(m, r);
    r->a[0] = 0x0062A400u;
    r->d[1] = 0x00000200u;
    r->d[0] = set_word(r->d[0], 0x003Fu);
    push_long(m, r, 0x0000254Eu);
    sKk_001FC6(m, r);
    r->a[0] = 0x00624400u;
    r->d[1] = 0x00000200u;
    push_long(m, r, 0x0000255Eu);
    sKk_0025CA(m, r);
    r->a[0] = (uint32_t)(0x00628400 + (int16_t)rd16(m, r->a[5] - 0x7EF8u));
    r->d[0] = set_word(r->d[0], 0x0080u);
    r->d[1] = 0x000001C0u;
    return sKk_001FC6(m, r);
}

/* ROM 0x002578: clear playfield 3 (0x613000), line scroll 3 (0x62A600), and line RAM. */
static int sKk_002578(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00613000u;
    r->d[1] = 0x00001000u;
    push_long(m, r, 0x0000258Au);
    sKk_001FC4(m, r);
    r->a[0] = 0x0062A600u;
    r->d[1] = 0x00000200u;
    r->d[0] = set_word(r->d[0], 0x003Fu);
    push_long(m, r, 0x000025A0u);
    sKk_001FC6(m, r);
    r->a[0] = 0x00624600u;
    r->d[1] = 0x00000200u;
    push_long(m, r, 0x000025B0u);
    sKk_0025CA(m, r);
    r->a[0] = (uint32_t)(0x00628600 + (int16_t)rd16(m, r->a[5] - 0x7EF8u));
    r->d[0] = set_word(r->d[0], 0x0080u);
    r->d[1] = 0x000001C0u;
    return sKk_001FC6(m, r);
}

/* ROM 0x00262A: clear playfields 0..3 and text layer. */
static int sKk_00262A(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0000262Eu);
    sKk_0024D6(m, r);
    push_long(m, r, 0x00002632u);
    sKk_0024FE(m, r);
    push_long(m, r, 0x00002636u);
    sKk_002526(m, r);
    push_long(m, r, 0x0000263Au);
    sKk_002578(m, r);
    push_long(m, r, 0x0000263Eu);
    if (Kk_0025DA(m, r) < 0)
        return -1;
    r->a[7] += 4u;
    return 0;
}

int Kk_03F9E2(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x0003F9E2u:
        goto L_03F9E2;
    case 0x0003FBEAu:
        goto L_03FBEA;
    case 0x0003FC0Eu:
        goto L_03FC0E;
    case 0x0003FC4Cu:
        goto L_03FC4C;
    case 0x0003FC8Eu:
        goto L_03FC8E;
    case 0x0003FE78u:
        goto L_03FE78;
    default:
        return -1;
    }

L_03F9E2:
    /* 0x03F9E2..0x03FA00 */
    wr8(m, a5 + 0x45B7u, 0u);
    wr16(m, a5 + 0x45AEu, rd16(m, a5 + 0x45ACu));
    r->d[1] = set_word(r->d[1], rd16(m, a5 + 0x4554u));
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x13A6u));
    wr16(m, a5 + 0x4554u, (uint16_t)r->d[0]);
    if ((uint16_t)r->d[1] != (uint16_t)r->d[0])
        wr8(m, a5 + 0x4556u, 0xFFu);
    wr16(m, a5 + 0x13A4u, 0u);
    /* 0x03FA04..0x03FA34 */
    wr8(m, a5 + 0x455Cu, 0u);
    wr8(m, a5 + 0x455Du, 0u);
    wr8(m, a5 + 0x4560u, 0u);
    wr8(m, a5 + 0x455Eu, 0u);
    wr8(m, a5 + 0x4562u, 0u);
    wr8(m, a5 + 0x4563u, 0u);
    wr8(m, a5 + 0x4564u, 0u);
    wr8(m, a5 + 0x45B5u, 0u);
    wr8(m, a5 + 0x45B8u, 0u);
    wr8(m, a5 + 0x45B9u, 0u);
    wr8(m, a5 + 0x45BAu, 0u);
    wr16(m, a5 - 0x1E96u, 0u);
    wr16(m, a5 - 0x1E90u, 0u);
    /* 0x03FA38..0x03FA4A */
    r->d[7] = 0x10u;
    do {
        push_long(m, r, 0x0003F642u);
        push_word(m, r, 0x0015u);
        push_long(m, r, 0x0003FA48u);
        if (Kk_000C56(m, r) < 0)
            return -1;
        r->a[7] += 6u;
        r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));
    } while ((uint16_t)r->d[7] != 0xFFFFu);
    /* 0x03FA4E..0x03FA56 */
    push_word(m, r, 0x0015u);
    push_long(m, r, 0x0003FA56u);
    if (Kk_000B98(m, r) < 0)
        return -1;
    r->a[7] += 2u;
    /* 0x03FA58..0x03FA9A */
    wr8(m, a5 + 0x455Fu, 0u);
    if (rd8(m, a5 + 0x13CCu) != 0u) {
        r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x139Fu));
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a5 + 0x139Bu);
        if ((uint16_t)r->d[0] != 0u) {
            if ((uint16_t)r->d[0] <= 0x00FFu && rd8(m, a5 + 0x13A1u) != 0u) {
                wr8(m, a5 + 0x455Fu, 0xFFu);
            } else {
                r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x13A1u));
                r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a5 + 0x139Cu);
                if ((uint16_t)r->d[0] != 0u && (uint16_t)r->d[0] <= 0x00FFu && rd8(m, a5 + 0x139Fu) != 0u)
                    wr8(m, a5 + 0x455Fu, 0xFFu);
            }
        }
    }
    /* 0x03FA9C..0x03FB0D */
    wr8(m, a5 + 0x4558u, 0u);
    if (rd8(m, a5 + 0x139Fu) != 0u) {
        wr8(m, a5 + 0x455Au, 0u);
        wr16(m, a5 + 0x454Cu, 0u);
        if (rd8(m, a5 + 0x45B0u) != 0u)
            wr16(m, a5 + 0x454Cu, rd16(m, a5 + 0x4550u));
        wr8(m, a5 + 0x4558u, 1u);
    } else if (rd8(m, a5 + 0x139Bu) != 0u) {
        wr8(m, a5 + 0x4558u, 1u);
    } else {
        wr8(m, a5 + 0x455Au, 0u);
        if ((int8_t)rd8(m, a5 + 0x4557u) >= 0) {
            wr8(m, a5 + 0x4558u, 0xFFu);
            r->d[1] = set_word(r->d[1], rd16(m, a5 + 0x13A6u));
            r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x456Cu + (uint32_t)((int16_t)r->d[1] * 2)));
            wr16(m, a5 + 0x454Cu, rd16(m, 0x0003F32Cu + (uint32_t)((int16_t)r->d[0] * 2)));
            if (rd8(m, a5 + 0x4556u) != 0u && (uint16_t)r->d[1] <= 9u) {
                r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));
                if ((uint16_t)r->d[1] == 0u) {
                    wr16(m, a5 + 0x454Cu, 0u);
                } else {
                    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x456Cu + (uint32_t)((int16_t)r->d[1] * 2)));
                    wr16(m, a5 + 0x454Cu, rd16(m, 0x0003F32Cu + (uint32_t)((int16_t)r->d[0] * 2)));
                }
            }
        }
    }
    /* 0x03FB0E..0x03FB83 */
    wr8(m, a5 + 0x4559u, 0u);
    if (rd8(m, a5 + 0x13A1u) != 0u) {
        wr8(m, a5 + 0x455Bu, 0u);
        wr16(m, a5 + 0x454Eu, 1u);
        if (rd8(m, a5 + 0x45B2u) != 0u)
            wr16(m, a5 + 0x454Eu, rd16(m, a5 + 0x4552u));
        wr8(m, a5 + 0x4559u, 1u);
    } else if (rd8(m, a5 + 0x139Cu) != 0u) {
        wr8(m, a5 + 0x4559u, 1u);
    } else {
        wr8(m, a5 + 0x455Bu, 0u);
        if ((int8_t)rd8(m, a5 + 0x4557u) >= 0) {
            wr8(m, a5 + 0x4559u, 0xFFu);
            r->d[1] = set_word(r->d[1], rd16(m, a5 + 0x13A6u));
            r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x456Cu + (uint32_t)((int16_t)r->d[1] * 2)));
            wr16(m, a5 + 0x454Eu, rd16(m, 0x0003F32Cu + (uint32_t)((int16_t)r->d[0] * 2)));
            if (rd8(m, a5 + 0x4556u) != 0u && (uint16_t)r->d[1] <= 9u) {
                r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));
                if ((uint16_t)r->d[1] == 0u) {
                    wr16(m, a5 + 0x454Eu, 1u);
                } else {
                    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x456Cu + (uint32_t)((int16_t)r->d[1] * 2)));
                    wr16(m, a5 + 0x454Eu, rd16(m, 0x0003F32Cu + (uint32_t)((int16_t)r->d[0] * 2)));
                }
            }
        }
    }
    /* 0x03FB84..0x03FBCD */
    wr8(m, a5 + 0x4561u, 0u);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, a5 + 0x139Fu) | rd8(m, a5 + 0x13A1u));
    if ((uint8_t)r->d[0] == 0u) {
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a5 + 0x139Bu);
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a5 + 0x139Cu);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[1] | r->d[2]);
        if ((uint8_t)r->d[0] != 0u) {
            if ((uint8_t)r->d[1] != 0u && (uint8_t)r->d[2] != 0u) {
                wr8(m, a5 + 0x4561u, 0xFFu);
            } else if ((int8_t)rd8(m, a5 + 0x4558u) < 0 || (int8_t)rd8(m, a5 + 0x4559u) < 0) {
                if (rd8(m, a5 + 0x4556u) == 0u || rd16(m, a5 + 0x13A6u) == 0x000Cu)
                    wr8(m, a5 + 0x4561u, 0xFFu);
                else
                    wr8(m, a5 + 0x4561u, 1u);
            }
        }
    }
    /* 0x03FBCE..0x03FBE6 */
    push_long(m, r, 0x0003FBD2u);
    if (Kk_0026BA(m, r) < 0)
        return -1;
    push_long(m, r, 0x0003FBD6u);
    if (sKk_00262A(m, r) < 0)
        return -1;
    push_long(m, r, 0x0003FBDAu);
    if (Kk_00268E(m, r) < 0)
        return -1;
    push_long(m, r, 0x0003FBDEu);
    if (Kk_0003D2(m, r) < 0)
        return -1;
    wr8(m, a5 - 0x7EA0u, 0u);
    return yield_frame(m, r, 1u, 0x0003FBEAu);

L_03FBEA:
    /* 0x03FBEA..0x03FC0A */
    r->a[7] += 2u;
    push_long(m, r, 0x0003FBF2u);
    if (Kk_00276A(m, r) < 0)
        return -1;
    push_word(m, r, 0x0009u);
    push_long(m, r, 0x0003FBFAu);
    if (Kk_000CD2(m, r) < 0)
        return -1;
    r->a[7] += 2u;
    push_word(m, r, 0x0005u);
    push_long(m, r, 0x0003FC04u);
    if (Kk_000CD2(m, r) < 0)
        return -1;
    r->a[7] += 2u;
    return yield_frame(m, r, 1u, 0x0003FC0Eu);

L_03FC0E:
    /* 0x03FC0E..0x03FC48 */
    r->a[7] += 2u;
    push_long(m, r, 0x000402C6u);
    push_word(m, r, 0x000Au);
    push_long(m, r, 0x0003FC1Eu);
    if (Kk_000CDC(m, r) < 0)
        return -1;
    r->a[7] += 6u;
    r->d[0] = 0x00F000F0u;
    r->d[1] = set_word(r->d[1], 0x006Fu);
    r->a[0] = 0x00626200u + (int16_t)rd16(m, a5 - 0x7EF8u);
    do {
        wr32(m, r->a[0], r->d[0]);
        r->a[0] += 4u;
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));
    } while ((uint16_t)r->d[1] != 0xFFFFu);
    push_word(m, r, 0x0016u);
    push_long(m, r, 0x0003FC42u);
    if (Kk_000C4C(m, r) < 0)
        return -1;
    r->a[7] += 2u;
    return yield_frame(m, r, 1u, 0x0003FC4Cu);

L_03FC4C:
    /* 0x03FC4C..0x03FC8A */
    r->a[7] += 2u;
    wr16(m, a5 + 0x40DAu, 0x029Fu);
    wr16(m, a5 + 0x40E0u, 0x3300u);
    r->a[0] = 0x00620800u;
    r->d[0] = set_word(r->d[0], 0x000Bu);
    push_long(m, r, 0x0003FC6Au);
    if (Kk_029DA8(m, r) < 0)
        return -1;
    wr8(m, a5 + 0x40D8u, 0x0Bu);
    push_long(m, r, 0x0003FC76u);
    if (Kk_0439CC(m, r) < 0)
        return -1;
    push_long(m, r, 0x0003F4C2u);
    push_word(m, r, 0x0003u);
    push_long(m, r, 0x0003FC84u);
    if (Kk_000C56(m, r) < 0)
        return -1;
    r->a[7] += 6u;
    return yield_frame(m, r, 1u, 0x0003FC8Eu);

L_03FC8E:
    /* 0x03FC8E..0x03FCC5 */
    r->a[7] += 2u;
    push_word(m, r, 0x000Fu);
    push_long(m, r, 0x0003FC98u);
    if (Kk_000C4C(m, r) < 0)
        return -1;
    r->a[7] += 2u;
    wr8(m, a5 + 0x4565u, 0u);
    if (rd8(m, a5 + 0x139Bu) == 0u) {
        push_word(m, r, 0x0011u);
        push_long(m, r, 0x0003FCACu);
        if (Kk_000BEA(m, r) < 0)
            return -1;
        r->a[7] += 2u;
    }
    if (rd8(m, a5 + 0x139Cu) == 0u) {
        push_word(m, r, 0x0012u);
        push_long(m, r, 0x0003FCBCu);
        if (Kk_000BEA(m, r) < 0)
            return -1;
        r->a[7] += 2u;
    }
    r->a[2] = a5 + 0x31CCu;
    r->a[3] = a5 + 0x33CCu;
    goto L_03FCC6;

L_03FE78:
    /* 0x03FE78 addq.l #$2, a7; bra.w $3fcc6 */
    r->a[7] += 2u;

L_03FCC6:
    /* 0x03FCC6..0x03FD6D */
    if (rd8(m, a5 + 0x139Bu) == 0u && rd8(m, a5 + 0x139Fu) != 0u) {
        /* 0x03FCD6..0x03FD6A (no capture reaches it yet, not counted) */
        return -1;
    }
    /* 0x03FD6E..0x03FE15 */
    if (rd8(m, a5 + 0x139Cu) == 0u && rd8(m, a5 + 0x13A1u) != 0u) {
        /* 0x03FD7E..0x03FE12 (no capture reaches it yet, not counted) */
        return -1;
    }
    /* 0x03FE16..0x03FE74 */
    wr8(m, a5 + 0x455Fu, 0u);
    if (rd8(m, a5 + 0x455Eu) != 0u) {
        /* 0x03FE7E (no capture reaches it yet, not counted) */
        return -1;
    }
    if (rd8(m, a5 + 0x4564u) != 0u) {
        /* 0x03FE28..0x03FE6C (no capture reaches it yet, not counted) */
        return -1;
    }
    return yield_frame(m, r, 1u, 0x0003FE78u);
}
