/* ROM 0x0A2252: check VS round-end flag 0x41F860 (if clear set state 9), determine winner from 0x41F854 vs 0x41F850, send serial score/name packets, call Pb_0A69F6, and tail-branch to per-frame update 0x0A2082. */
#include "pb_auto.h"

/* 0x0B3CC6 (no capture reaches it yet, not counted) */
static int sub_0B3CC6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0, a2, a3, a4;
    uint16_t d0w, d1w, d2w;
    uint16_t m6e = rd16(m, 0x0041F76Eu);

    push_long(m, r, r->a[4]);
    push_long(m, r, r->a[3]);
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    a0 = r->a[0];
    a4 = r->a[4];
    if (m6e == 0u) {
        a2 = ((rd8(m, 0x0041F838u) & 0x02u) != 0u) ? 0x001170C0u : 0x001172BCu;
    } else if (m6e == 1u) {
        a2 = ((rd8(m, 0x0041F838u) & 0x02u) != 0u) ? 0x00180404u : 0x00180600u;
    } else {
        a2 = ((rd8(m, 0x0041F838u) & 0x02u) != 0u) ? 0x001540E4u : 0x001542E0u;
    }

    d0w = (uint16_t)((int16_t)(int8_t)rd8(m, a0 + 0x10u) << 2);
    a2 = rd32(m, a2 + (uint32_t)(int32_t)(int16_t)d0w);
    d1w = 0u;

    for (;;) {
        d2w = rd16(m, a2);
        if ((int16_t)d2w < 0) {
            if (m6e == 0u || m6e == 1u) {
                wr16(m, 0x0041F78Cu, 0x2000u);
            } else {
                wr32(m, 0x0041F680u, 0xFFFFFFFFu);
                wr16(m, 0x0041F78Cu, rd16(m, a2 + 6u));
            }
            goto done;
        }
        a3 = a4 + (uint32_t)(int32_t)(int16_t)d2w;
        if ((rd8(m, a3) & 0x80u) != 0u) {
            wr32(m, 0x0041F680u, a3);
            wr16(m, 0x0041F78Cu, rd16(m, a2 + 6u));
            break;
        }
        d1w = (uint16_t)(d1w + 1u);
        a2 += 8u;
    }

    if (m6e == 0u) {
        a2 = ((rd8(m, 0x0041F838u) & 0x02u) != 0u) ? 0x00132308u : 0x00132504u;
    } else if (m6e == 1u) {
        a2 = ((rd8(m, 0x0041F838u) & 0x02u) != 0u) ? 0x001A4DDCu : 0x001A4FD8u;
    } else {
        a2 = ((rd8(m, 0x0041F838u) & 0x02u) != 0u) ? 0x00167B9Cu : 0x00167D98u;
    }
    d0w = (uint16_t)((int16_t)(int8_t)rd8(m, a0 + 0x10u) << 2);
    a2 = rd32(m, a2 + (uint32_t)(int32_t)(int16_t)d0w);
    a2 += (uint32_t)(uint16_t)(d1w * 10u);
    wr8(m, 0x0041F855u, rd8(m, a2 + 8u));
    wr8(m, 0x0041F856u, rd8(m, a2 + 9u));
    d2w = rd16(m, a2);
    wr32(m, 0x0041F694u, a4 + (uint32_t)(int32_t)(int16_t)d2w);

done:
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[3] = rd32(m, r->a[7] + 24u);
    r->a[4] = rd32(m, r->a[7] + 28u);
    r->a[7] += 32u;
    r->a[7] += 4u;
    return 0;
}

/* 0x0B4CBE (no capture reaches it yet, not counted) */
static int sub_0B4CBE(const f3mem_t *m, f3regs_t *r)
{
    int16_t col = (int16_t)(int8_t)r->d[1];
    int16_t row = (int16_t)(int8_t)r->d[2];
    uint16_t w = rd8(m, 0x0041F828u);
    uint16_t idx;

    push_long(m, r, r->d[5]);
    idx = (uint16_t)((uint16_t)((uint16_t)row * w) + (uint16_t)col);
    idx = (uint16_t)(idx << 4);
    r->d[1] = set_word(r->d[1], (uint16_t)col);
    r->d[2] = set_word(r->d[2], idx);
    r->a[1] = r->a[4] + (uint32_t)(int32_t)(int16_t)idx;
    r->d[5] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;
    return 0;
}

/* 0x0B1494 (no capture reaches it yet, not counted) */
static int sub_0B1494(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t tbl;
    int16_t dir;
    int8_t c, row;

    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[0]);

    if ((rd8(m, 0x0041F838u) & 0x02u) == 0u) {
        tbl = ((rd8(m, a1 + 5u) & 0x01u) != 0u) ? 0x000B1500u : 0x000B150Cu;
    } else {
        tbl = ((rd8(m, a1 + 5u) & 0x01u) == 0u) ? 0x000B1500u : 0x000B150Cu;
    }
    r->a[2] = tbl;

    dir = (int16_t)(int8_t)r->d[0];
    r->d[0] = set_word(r->d[0], (uint16_t)dir);
    c = (int8_t)((int8_t)rd8(m, tbl + (uint32_t)(dir * 2)) + (int8_t)rd8(m, a1 + 4u));
    row = (int8_t)((int8_t)rd8(m, tbl + (uint32_t)(dir * 2 + 1)) + (int8_t)rd8(m, a1 + 5u));
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)c;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)row;

    if ((uint8_t)row < 0x0Fu && row >= 0 && c >= 0 && (uint8_t)c < rd8(m, 0x0041F828u)) {
        push_long(m, r, 0x000B14EEu);
        sub_0B4CBE(m, r);
        r->a[2] = r->a[1];
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, r->a[2] + 2u);
    } else {
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;
    }

    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;
    return 0;
}

/* partial 0x0B497A: draw aim guide dots when guide power-up active (returns early when guide bit clear). */
static int sub_0B497A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a2;
    uint16_t m72 = rd16(m, 0x0041F772u);
    uint32_t d0, d1;
    uint16_t cnt1, cnt0, d3w, x, y;
    uint8_t ang, b2;

    if ((rd8(m, 0x0041F838u) & 0x80u) == 0u) {
        r->a[7] += 4u;
        return 0;
    }
    if (rd8(m, 0x0040AFE4u) == 0u && m72 != 1u && m72 != 2u) {
        r->a[7] += 4u;
        return 0;
    }
    if ((rd8(m, a0) & 0x80u) == 0u || (rd8(m, a0) & 0x08u) == 0u) {
        r->a[7] += 4u;
        return 0;
    }

    /* 0x0B49B4 (no capture reaches it yet, not counted) */
    b2 = rd8(m, a0 + 0x10u);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b2;
    if (b2 != rd8(m, a0 + 0x15u)) {
        uint16_t d0w;
        uint32_t d0l;
        wr8(m, a0 + 0x15u, b2);
        push_long(m, r, 0x000B49C8u);
        sub_0B3CC6(m, r);
        d0w = rd16(m, 0x0041F78Cu);
        wr16(m, a0 + 0xB8u, d0w);
        d0l = rd32(m, 0x0041F694u);
        r->d[0] = d0l;
        wr32(m, a0 + 0xBCu, d0l);
    }
    r->d[0] = set_word(r->d[0], rd16(m, a0 + 0xB8u));
    wr16(m, a0 + 0xBAu, (uint16_t)r->d[0]);

    push_long(m, r, r->a[4]);
    push_long(m, r, r->a[3]);
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    ang = rd8(m, a0 + 0x10u);
    if ((int8_t)ang >= 0) {
        int16_t off0 = (int16_t)(int8_t)(0x40u - ang) * 4;
        int16_t off1 = (int16_t)(off0 - 0x100);
        d1 = rd32(m, 0x0000A65Cu + (uint32_t)(int32_t)off1) | 0x80000000u;
        d0 = rd32(m, 0x0000A65Cu + (uint32_t)(int32_t)off0);
    } else {
        int16_t off0 = (int16_t)(int8_t)(ang + 0x40u) * 4;
        int16_t off1 = (int16_t)(off0 - 0x100);
        d1 = rd32(m, 0x0000A65Cu + (uint32_t)(int32_t)off1) | 0x80000000u;
        d0 = rd32(m, 0x0000A65Cu + (uint32_t)(int32_t)off0) | 0x80000000u;
    }

    a2 = 0x0041CC10u;
    wr32(m, a2 + 0x20u, d0);
    wr32(m, a2 + 0x28u, 0u);
    wr32(m, a2 + 0x24u, d1);
    wr32(m, a2 + 0x2Cu, 0u);
    wr8(m, a2, 0x80u);
    wr8(m, a2 + 1u, 0u);
    wr16(m, a2 + 0x0Cu, rd16(m, a0 + 0x0Cu));
    wr16(m, a2 + 0x0Eu, rd16(m, a0 + 0x0Eu));
    wr8(m, a0 + 0x88u, 0u);
    wr8(m, a0 + 0x89u, 0u);

    r->d[0] = d0;
    r->d[1] = 0x0000000Fu;
    r->a[1] = 0x0000A65Cu;
    r->a[2] = a2;

    for (cnt1 = 15u; ; cnt1--) {
        push_long(m, r, r->d[1]);
        if (rd8(m, a0 + 0x89u) == 0u) {
            wr8(m, a0 + 0x89u, 1u);
            cnt0 = (uint16_t)((rd16(m, 0x0041F84Cu) >> 2) & 0x0Eu);
        } else {
            cnt0 = 15u;
        }
        r->d[0] = set_word(r->d[0], cnt0);

        for (;;) {
            push_long(m, r, r->a[2]);
            push_long(m, r, r->a[0]);
            push_long(m, r, r->d[0]);
            r->a[0] = a2;
            push_long(m, r, 0x000B4A9Eu);
            Pb_0B4EBE(m, r);
            push_long(m, r, 0x000B4AA2u);
            Pb_0B39F8(m, r);
            r->d[0] = rd32(m, r->a[7] + 0u);
            r->a[0] = rd32(m, r->a[7] + 4u);
            r->a[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;

            wr16(m, a0 + 0xBAu, (uint16_t)(rd16(m, a0 + 0xBAu) - 1u));
            if (rd16(m, a0 + 0xBAu) == 0u) {
                r->d[1] = rd32(m, r->a[7]);
                r->a[7] += 4u;
                goto pop_all;
            }
            cnt0 = (uint16_t)(cnt0 - 1u);
            if (cnt0 == 0xFFFFu) {
                r->d[0] = set_word(r->d[0], 0xFFFFu);
                break;
            }
            r->d[0] = set_word(r->d[0], cnt0);
        }

        if (rd8(m, a0 + 0x88u) < 2u) {
            wr8(m, a0 + 0x88u, (uint8_t)(rd8(m, a0 + 0x88u) + 1u));
        } else {
            uint8_t c2 = rd8(m, a0 + 2u);
            push_long(m, r, r->a[2]);
            push_long(m, r, r->d[1]);
            if (rd16(m, 0x0041F78Cu) != 0x2000u) {
                if (c2 == 0x21u || c2 == 0x22u) {
                    r->a[1] = rd32(m, 0x0041F694u);
                    r->d[0] &= 0xFFFFFF00u;
                    for (;;) {
                        push_long(m, r, 0x000B4AF2u);
                        sub_0B1494(m, r);
                        if ((uint8_t)r->d[1] < 9u) {
                            d3w = (uint16_t)((rd16(m, 0x0041F84Cu) & 7u) + 0x0108u);
                            goto got_col;
                        }
                        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] + 1u);
                        if ((uint8_t)r->d[0] >= 6u) break;
                    }
                } else {
                    r->a[1] = rd32(m, 0x0041F694u);
                    r->d[0] &= 0xFFFFFF00u;
                    for (;;) {
                        push_long(m, r, 0x000B4B32u);
                        sub_0B1494(m, r);
                        if ((uint8_t)r->d[1] == c2) {
                            d3w = (uint16_t)((rd16(m, 0x0041F84Cu) & 7u) + 0x0108u);
                            goto got_col;
                        }
                        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] + 1u);
                        if ((uint8_t)r->d[0] >= 6u) break;
                    }
                }
            }
            if (c2 == 0x21u) d3w = 0x010Au;
            else if (c2 == 0x22u) d3w = 0x010Fu;
            else d3w = (uint16_t)((int16_t)(int8_t)(c2 - 1u) + 0x0108u);
got_col:
            r->d[3] = set_word(r->d[3], d3w);
            r->d[1] = rd32(m, r->a[7] + 0u);
            r->a[2] = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;

            x = (uint16_t)(rd16(m, a2 + 0x0Cu) + rd16(m, 0x0041F784u) + 6u);
            y = (uint16_t)(rd16(m, a2 + 0x0Eu) + rd16(m, 0x0041F786u) + 6u);
            r->d[1] = set_word(r->d[1], x);
            r->d[2] = set_word(r->d[2], y);
            push_word(m, r, 0u);
            push_word(m, r, d3w);
            push_word(m, r, y);
            push_word(m, r, x);
            push_word(m, r, 0u);
            push_long(m, r, 0x0001C93Eu);
            push_long(m, r, 0x000B4BBAu);
            Pb_002A70(m, r);
            r->a[7] += 14u;
        }

        r->d[1] = rd32(m, r->a[7]);
        r->a[7] += 4u;
        if (cnt1 == 0u) {
            r->d[1] = set_word(r->d[1], 0xFFFFu);
            break;
        }
        r->d[1] = set_word(r->d[1], (uint16_t)(cnt1 - 1u));
    }

pop_all:
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->a[0] = rd32(m, r->a[7] + 20u);
    r->a[1] = rd32(m, r->a[7] + 24u);
    r->a[2] = rd32(m, r->a[7] + 28u);
    r->a[3] = rd32(m, r->a[7] + 32u);
    r->a[4] = rd32(m, r->a[7] + 36u);
    r->a[7] += 40u;
    r->a[7] += 4u;
    return 0;
}

/* partial 0x0A9E06: update hurry-up / danger gauge counter at A0+0x9A/0x9C and draw gauge icons. */
static int sub_0A9E06(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t sum = (uint32_t)rd16(m, a0 + 0x80u) + (uint32_t)rd16(m, a0 + 0x82u);
    uint16_t d0w = (sum > 0xFFFFu) ? 0xFFFFu : (uint16_t)sum;
    uint16_t d1w = (uint16_t)r->d[1];
    int rc;

    if (d0w < rd16(m, a0 + 0x9Cu)) {
        wr16(m, a0 + 0x9Cu, d0w);
        wr16(m, a0 + 0x9Au, 0u);
    }
    d0w = (uint16_t)(d0w - rd16(m, a0 + 0x9Cu));
    wr16(m, a0 + 0x9Au, d0w);
    if (d0w != 0u) {
        wr16(m, a0 + 0x9Au, (uint16_t)(d0w - 1u));
        wr16(m, a0 + 0x9Cu, (uint16_t)(rd16(m, a0 + 0x9Cu) + 1u));
    }
    wr16(m, 0x0041F7CAu, 0u);

    if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {
        d1w = 0x0094u;
        d0w = rd16(m, a0 + 0x9Cu);
        if (d0w != 0u) {
            /* 0x0A9E5C (no capture reaches it yet, not counted) */
            while (rd16(m, 0x0041F7CAu) < 0x10u && d0w >= 7u) {
                d0w = (uint16_t)(d0w - 7u);
                d1w = (uint16_t)(d1w - 8u);
                push_word(m, r, rd16(m, 0u));
                push_word(m, r, 0x0152u);
                push_word(m, r, 0x00A3u);
                push_word(m, r, d1w);
                push_word(m, r, rd16(m, 0u));
                push_long(m, r, 0x0000D798u);
                r->d[0] = set_word(r->d[0], d0w);
                r->d[1] = set_word(r->d[1], d1w);
                push_long(m, r, 0x000A9E94u);
                if ((rc = Pb_002A70(m, r)) < 0) return rc;
                r->a[7] += 14u;
                wr16(m, 0x0041F7CAu, (uint16_t)(rd16(m, 0x0041F7CAu) + 1u));
            }
            while (rd16(m, 0x0041F7CAu) < 0x10u && d0w != 0u) {
                d0w = (uint16_t)(d0w - 1u);
                d1w = (uint16_t)(d1w - 8u);
                push_word(m, r, rd16(m, 0u));
                push_word(m, r, 0x0154u);
                push_word(m, r, 0x00A3u);
                push_word(m, r, d1w);
                push_word(m, r, rd16(m, 0u));
                push_long(m, r, 0x0000D792u);
                r->d[0] = set_word(r->d[0], d0w);
                r->d[1] = set_word(r->d[1], d1w);
                push_long(m, r, 0x000A9EDAu);
                if ((rc = Pb_002A70(m, r)) < 0) return rc;
                r->a[7] += 14u;
                wr16(m, 0x0041F7CAu, (uint16_t)(rd16(m, 0x0041F7CAu) + 1u));
            }
        }
    } else {
        d1w = 0x00A4u;
        d0w = rd16(m, a0 + 0x9Cu);
        if (d0w != 0u) {
            /* 0x0A9EF4 (no capture reaches it yet, not counted) */
            while (rd16(m, 0x0041F7CAu) < 0x10u && d0w >= 7u) {
                d0w = (uint16_t)(d0w - 7u);
                push_word(m, r, rd16(m, 0u));
                push_word(m, r, 0x0152u);
                push_word(m, r, 0x00A3u);
                push_word(m, r, d1w);
                push_word(m, r, rd16(m, 0u));
                push_long(m, r, 0x0000D798u);
                r->d[0] = set_word(r->d[0], d0w);
                r->d[1] = set_word(r->d[1], d1w);
                push_long(m, r, 0x000A9F28u);
                if ((rc = Pb_002A70(m, r)) < 0) return rc;
                r->a[7] += 14u;
                d1w = (uint16_t)(d1w + 8u);
                wr16(m, 0x0041F7CAu, (uint16_t)(rd16(m, 0x0041F7CAu) + 1u));
            }
            while (rd16(m, 0x0041F7CAu) < 0x10u && d0w != 0u) {
                d0w = (uint16_t)(d0w - 1u);
                push_word(m, r, rd16(m, 0u));
                push_word(m, r, 0x0154u);
                push_word(m, r, 0x00A3u);
                push_word(m, r, d1w);
                push_word(m, r, rd16(m, 0u));
                push_long(m, r, 0x0000D792u);
                r->d[0] = set_word(r->d[0], d0w);
                r->d[1] = set_word(r->d[1], d1w);
                push_long(m, r, 0x000A9F6Cu);
                if ((rc = Pb_002A70(m, r)) < 0) return rc;
                r->a[7] += 14u;
                d1w = (uint16_t)(d1w + 8u);
                wr16(m, 0x0041F7CAu, (uint16_t)(rd16(m, 0x0041F7CAu) + 1u));
            }
        }
    }

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->a[7] += 4u;
    return 0;
}

/* partial 0x0ACFDA: P2 (0x41F83E bit 7 set) helper (workaround for pbobble3/src/pb_0ACFDA.c:200 passing flip=1 instead of 0 on 0x0AD22A/0x0AD2BE). */
static int sub_0ACFDA_ae008(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0, d1;

    r->a[7] -= 16u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);

    d0 = (uint16_t)(r->d[0] + rd16(m, 0x0041F784u));
    d1 = (uint16_t)(r->d[1] + rd16(m, 0x0041F786u));
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);

    push_word(m, r, (uint16_t)r->d[3]);
    push_word(m, r, (uint16_t)r->d[2]);
    push_word(m, r, d1);
    push_word(m, r, d0);
    push_word(m, r, 0u);
    push_long(m, r, r->a[1]);
    push_long(m, r, 0x000AE02Cu);
    if (Pb_002A70(m, r) < 0) return -1;
    r->a[7] += 14u;

    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[7] += 4u;
    return 0;
}

static int sub_0ACFDA_ae0be(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = rd32(m, 0x000C80DCu + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[2] * 4));
    uint16_t d2w = rd16(m, a1);

    r->d[2] = (d2w == 0xFFFFu)
        ? (uint32_t)(uint16_t)((uint16_t)rd8(m, a0 + 2u) - 1u + 0x0108u)
        : set_word(r->d[2], d2w);
    r->a[1] = rd32(m, a1 + 4u);
    r->a[7] += 4u;
    return 0;
}

static int sub_0ACFDA_ae092(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = rd32(m, 0x000C80DCu + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[2] * 4));
    uint16_t d2w = rd16(m, a1);

    r->d[2] = (d2w == 0xFFFFu)
        ? (uint32_t)(uint16_t)((uint16_t)rd8(m, a0 + 2u) - 1u + 0x0108u)
        : set_word(r->d[2], d2w);
    r->a[1] = rd32(m, a1 + 4u + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[3] * 4));
    r->a[7] += 4u;
    return 0;
}

static int sub_0ACFDA_flip(const f3mem_t *m, f3regs_t *r, uint8_t flip, uint32_t ret_addr)
{
    push_long(m, r, r->d[3]);
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | flip;
    push_long(m, r, ret_addr);
    if (sub_0ACFDA_ae008(m, r) < 0) return -1;
    r->d[3] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;
    return 0;
}

static int sub_0ACFDA_p2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t mode = rd16(m, 0x0041F76Cu);
    uint16_t d0w, d2w;
    uint8_t d3b;
    uint32_t a2;

    r->a[7] -= 20u;
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);
    wr32(m, r->a[7] + 16u, r->a[4]);

    /* 0x0ACFF4 */
    push_long(m, r, 0x000ACFE2u);
    r->d[0] = set_word(r->d[0], 0x0008u);
    r->d[1] = set_word(r->d[1], 0x009Du);
    r->d[2] = set_word(r->d[2], (rd16(m, 0x0041F76Eu) == 1u) ? 0x002Bu : 0x001Bu);
    push_long(m, r, 0x000AD014u);
    sub_0ACFDA_ae0be(m, r);
    push_long(m, r, 0x000AD01Au);
    if (sub_0ACFDA_flip(m, r, 0u, 0x000ADFEAu) < 0) return -1;
    r->a[7] += 4u;

    /* 0x0AD01C */
    push_long(m, r, 0x000ACFE6u);
    a2 = 0x000AD0BAu + (uint32_t)(int32_t)(int16_t)(((mode == 2u || mode == 3u) ? rd16(m, 0x0041F77Cu) : rd16(m, 0x0041F782u)) << 3);
    r->a[2] = a2;
    d3b = (uint8_t)(rd8(m, a0 + 0x10u) + 0x40u);
    while (d3b >= 9u) d3b = (uint8_t)(d3b - 9u);
    r->d[3] = set_word(r->d[3], (uint16_t)(int16_t)(int8_t)d3b);
    r->d[2] = set_word(r->d[2], (uint16_t)(rd16(m, a2 + 6u) + 1u));
    push_long(m, r, 0x000AD09Cu);
    sub_0ACFDA_ae092(m, r);
    d0w = rd16(m, a2 + 2u);
    if (rd16(m, 0x0041F76Eu) == 1u) d0w = (uint16_t)(d0w + 0x0048u);
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], rd16(m, a2 + 4u));
    push_long(m, r, 0x000AD0B8u);
    if (sub_0ACFDA_flip(m, r, 1u, 0x000ADFFEu) < 0) return -1;
    r->a[7] += 4u;

    /* 0x0AD1AC */
    push_long(m, r, 0x000ACFEAu);
    a2 = 0x000AD232u + (uint32_t)(int32_t)(int16_t)(((mode == 2u || mode == 3u) ? rd16(m, 0x0041F77Cu) : rd16(m, 0x0041F782u)) << 1);
    r->a[2] = a2;
    d0w = 0x0014u;
    if (rd16(m, 0x0041F76Eu) == 1u) d0w = (uint16_t)(d0w + 0x0048u);
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], 0x00AEu);
    d2w = (uint16_t)(rd16(m, a2) + 1u);
    r->d[2] = set_word(r->d[2], d2w);
    push_long(m, r, 0x000AD22Au);
    sub_0ACFDA_ae0be(m, r);
    push_long(m, r, 0x000AD230u);
    if (sub_0ACFDA_flip(m, r, 0u, 0x000ADFEAu) < 0) return -1;
    r->a[7] += 4u;

    /* 0x0AD240 */
    push_long(m, r, 0x000ACFEEu);
    a2 = 0x000AD2C6u + (uint32_t)(int32_t)(int16_t)(((mode == 2u || mode == 3u) ? rd16(m, 0x0041F77Cu) : rd16(m, 0x0041F782u)) << 1);
    r->a[2] = a2;
    d0w = 0x0018u;
    if (rd16(m, 0x0041F76Eu) == 1u) d0w = (uint16_t)(d0w + 0x0048u);
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], 0x00C6u);
    d2w = (uint16_t)(rd16(m, a2) + 1u);
    r->d[2] = set_word(r->d[2], d2w);
    push_long(m, r, 0x000AD2BEu);
    sub_0ACFDA_ae0be(m, r);
    push_long(m, r, 0x000AD2C4u);
    if (sub_0ACFDA_flip(m, r, 0u, 0x000ADFEAu) < 0) return -1;
    r->a[7] += 4u;

    r->a[0] = rd32(m, r->a[7] + 0u);
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->a[7] += 4u;
    return 0;
}

/* partial 0x0A8FC4: dispatch to Pb_0ACFDA for P1 and sub_0ACFDA_p2 for P2. */
static int sub_0A8FC4(const f3mem_t *m, f3regs_t *r)
{
    uint16_t st = rd16(m, 0x0041F772u);
    int rc;

    if (st == 1u || st == 2u) {                     /* 0x0A8FC4..0x0A8FD6 */
        push_long(m, r, 0x000A9020u);
        if ((rc = sub_0A9E06(m, r)) < 0) return rc;
        push_long(m, r, 0x000A9026u);
        if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {
            if ((rc = Pb_0ACFDA(m, r)) < 0) return rc;
        } else {
            if ((rc = sub_0ACFDA_p2(m, r)) < 0) return rc;
        }
        push_long(m, r, 0x000A902Cu);
        if ((rc = Pb_0ABBF2(m, r)) < 0) return rc;
        push_long(m, r, 0x000A9030u);
        if ((rc = Pb_0AD0EC(m, r)) < 0) return rc;
        push_long(m, r, 0x000A9036u);
        if ((rc = Pb_0ABCE6(m, r)) < 0) return rc;
        push_long(m, r, 0x000A903Cu);
        if ((rc = sub_0B497A(m, r)) < 0) return rc;
        push_long(m, r, 0x000A9042u);
        if ((rc = Pb_0ABDAE(m, r)) < 0) return rc;
        push_long(m, r, 0x000A9048u);
        if ((rc = Pb_0ACD18(m, r)) < 0) return rc;
        push_long(m, r, 0x000A904Eu);
        if ((rc = Pb_0ACFB6(m, r)) < 0) return rc;
        push_long(m, r, 0x000A9054u);
        if ((rc = Pb_0AFA34(m, r)) < 0) return rc;
        push_long(m, r, 0x000A905Au);
        if ((rc = Pb_0A9F80(m, r)) < 0) return rc;
        r->a[7] += 4u;
        return 0;
    }

    /* 0x0A8FD8 (no capture reaches it yet, not counted) */
    push_long(m, r, 0x000A8FDEu);
    if ((rc = sub_0A9E06(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8FE4u);
    if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {
        if ((rc = Pb_0ACFDA(m, r)) < 0) return rc;
    } else {
        if ((rc = sub_0ACFDA_p2(m, r)) < 0) return rc;
    }
    push_long(m, r, 0x000A8FE8u);
    if ((rc = Pb_0AD0EC(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8FEEu);
    if ((rc = Pb_0ABCE6(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8FF4u);
    if ((rc = sub_0B497A(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8FFAu);
    if ((rc = Pb_0ABDAE(m, r)) < 0) return rc;
    push_long(m, r, 0x000A9000u);
    if ((rc = Pb_0ACD18(m, r)) < 0) return rc;
    push_long(m, r, 0x000A9006u);
    if ((rc = Pb_0ACFB6(m, r)) < 0) return rc;
    push_long(m, r, 0x000A900Cu);
    if ((rc = Pb_0ABBF2(m, r)) < 0) return rc;
    push_long(m, r, 0x000A9012u);
    if ((rc = Pb_0AFA34(m, r)) < 0) return rc;
    push_long(m, r, 0x000A9018u);
    if ((rc = Pb_0A9F80(m, r)) < 0) return rc;
    r->a[7] += 4u;
    return 0;
}

static int run_0A2082(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x000A2088u);                   /* 0x0A2082 jsr $a905c.l */
    if ((rc = Pb_0A905C(m, r)) < 0) return rc;
    push_long(m, r, 0x000A208Eu);                   /* 0x0A2088 jsr $a81e8.l */
    if ((rc = Pb_0A81E8(m, r)) < 0) return rc;
    push_long(m, r, 0x000A2094u);                   /* 0x0A208E jsr $afea6.l */
    if ((rc = Pb_0AFEA6(m, r)) < 0) return rc;
    push_long(m, r, 0x000A209Au);                   /* 0x0A2094 jsr $b5072.l */
    if ((rc = Pb_0B5072(m, r)) < 0) return rc;
    push_long(m, r, 0x000A20A0u);                   /* 0x0A209A jsr $b2362.l */
    if ((rc = Pb_0B2362(m, r)) < 0) return rc;
    push_long(m, r, 0x000A20A6u);                   /* 0x0A20A0 jsr $a8fc4.l */
    if ((rc = sub_0A8FC4(m, r)) < 0) return rc;
    push_long(m, r, 0x000A20ACu);                   /* 0x0A20A6 jsr $b462e.l */
    if ((rc = Pb_0B462E(m, r)) < 0) return rc;
    push_long(m, r, 0x000A20B2u);                   /* 0x0A20AC jsr $a8436.l */
    if ((rc = Pb_0A8436(m, r)) < 0) return rc;
    push_long(m, r, 0x000A20B8u);                   /* 0x0A20B2 jsr $a829e.l */
    if ((rc = Pb_0A829E(m, r)) < 0) return rc;
    push_long(m, r, 0x000A20BEu);                   /* 0x0A20B8 jsr $afea6.l */
    if ((rc = Pb_0AFEA6(m, r)) < 0) return rc;
    push_long(m, r, 0x000A20C4u);                   /* 0x0A20BE jsr $b5096.l */
    if ((rc = Pb_0B5096(m, r)) < 0) return rc;
    push_long(m, r, 0x000A20CAu);                   /* 0x0A20C4 jsr $b2362.l */
    if ((rc = Pb_0B2362(m, r)) < 0) return rc;
    push_long(m, r, 0x000A20D0u);                   /* 0x0A20CA jsr $a8fc4.l */
    if ((rc = sub_0A8FC4(m, r)) < 0) return rc;
    push_long(m, r, 0x000A20D6u);                   /* 0x0A20D0 jsr $b462e.l */
    if ((rc = Pb_0B462E(m, r)) < 0) return rc;
    push_long(m, r, 0x000A20DCu);                   /* 0x0A20D6 jsr $a8474.l */
    if ((rc = Pb_0A8474(m, r)) < 0) return rc;
    push_long(m, r, 0x000A20E2u);                   /* 0x0A20DC jsr $aa012.l */
    if ((rc = Pb_0AA012(m, r)) < 0) return rc;
    push_long(m, r, 0x000A20E8u);                   /* 0x0A20E2 jsr $aadec.l */
    if ((rc = Pb_0AADEC(m, r)) < 0) return rc;
    push_long(m, r, 0x000A20ECu);                   /* 0x0A20E8 bsr.w $a2d66 */
    if ((rc = Pb_0A2D66(m, r)) < 0) return rc;

    r->a[7] += 4u;                                  /* 0x0A20EC rts */
    return 0;
}

int Pb_0A2252(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0, d1, a0;
    uint32_t save_sp;
    uint8_t c0;
    int rc;

    if (rd8(m, 0x0041F860u) == 0u) {                /* 0x0A2252..0x0A2258 tst.b $41f860 ; beq.w $a2326 */
        /* 0x0A2326 (no capture reaches it yet, not counted) */
        wr16(m, 0x0041F772u, 0x0009u);              /* 0x0A2326 move.w #$9, $41f772.l */
        return run_0A2082(m, r);                    /* 0x0A232E bra.w $a2082 */
    }

    c0 = rd8(m, 0x0041F854u);                       /* 0x0A225C move.b $41f854.l, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | c0;

    if (c0 == rd8(m, 0x0041F850u)) {                /* 0x0A2262..0x0A2268 cmp.b $41f850.l, d0 ; bne.b $a22c4 */
        wr8(m, 0x0041F85Eu, 1u);                    /* 0x0A226A move.b #$1, $41f85e.l */
        wr8(m, 0x0041F876u, 1u);                    /* 0x0A2272 move.b #$1, $41f876.l */

        save_sp = r->a[7] - 16u;                    /* 0x0A227A movem.l d0-d1/a0-a1, -(a7) */
        r->a[7] = save_sp;
        wr32(m, save_sp + 0u, r->d[0]);
        wr32(m, save_sp + 4u, r->d[1]);
        wr32(m, save_sp + 8u, r->a[0]);
        wr32(m, save_sp + 12u, r->a[1]);

        a0 = 0x00413510u;                           /* 0x0A227E lea.l $413510.l, a0 */
        d0 = set_word(r->d[0], rd16(m, 0x0041F776u)); /* 0x0A2284 move.w $41f776.l, d0 */
        d1 = rd32(m, a0 + 0x78u);                   /* 0x0A228A move.l $78(a0), d1 */
        r->a[0] = a0;
        r->d[0] = d0;
        r->d[1] = d1;

        push_long(m, r, a0);                        /* 0x0A228E movem.l a0, -(a7) */
        push_word(m, r, (uint16_t)d0);              /* 0x0A2292 move.w d0, -(a7) */
        push_long(m, r, d1);                        /* 0x0A2294 move.l d1, -(a7) */
        r->a[7] -= 2u;                              /* 0x0A2296 move.b #$1, -(a7) */
        wr8(m, r->a[7], 1u);
        push_long(m, r, 0x000A22A0u);               /* 0x0A229A jsr $21de.l */
        if ((rc = Pb_0021DE(m, r)) < 0) return rc;
        r->a[7] += 8u;                              /* 0x0A22A0 addq.l #$8, a7 */

        a0 = rd32(m, r->a[7]);                      /* 0x0A22A2 movem.l (a7)+, a0 */
        r->a[7] += 4u;
        r->a[0] = a0;

        r->d[0] = (uint32_t)rd8(m, a0 + 0x3Fu);     /* 0x0A22A6..0x0A22A8 moveq #0, d0 ; move.b $3f(a0), d0 */
        push_long(m, r, 0x000A22B0u);               /* 0x0A22AC bsr.w $a313e */
        if ((rc = Pb_0A313E(m, r)) < 0) return rc;

        push_long(m, r, r->a[1]);                   /* 0x0A22B0 move.l a1, -(a7) */
        r->a[7] -= 2u;                              /* 0x0A22B2 move.b #$1, -(a7) */
        wr8(m, r->a[7], 1u);
        push_long(m, r, 0x000A22BCu);               /* 0x0A22B6 jsr $22c4.l */
        if ((rc = Pb_0022C4(m, r)) < 0) return rc;
        r->a[7] += 6u;                              /* 0x0A22BC addq.l #$6, a7 */

        r->d[0] = rd32(m, save_sp + 0u);            /* 0x0A22BE movem.l (a7)+, d0-d1/a0-a1 */
        r->d[1] = rd32(m, save_sp + 4u);
        r->a[0] = rd32(m, save_sp + 8u);
        r->a[1] = rd32(m, save_sp + 12u);
        r->a[7] = save_sp + 16u;
    } else {
        wr8(m, 0x0041F85Eu, 2u);                    /* 0x0A22C4 move.b #$2, $41f85e.l */
        wr8(m, 0x0041F876u, 2u);                    /* 0x0A22CC move.b #$2, $41f876.l */

        save_sp = r->a[7] - 16u;                    /* 0x0A22D4 movem.l d0-d1/a0-a1, -(a7) */
        r->a[7] = save_sp;
        wr32(m, save_sp + 0u, r->d[0]);
        wr32(m, save_sp + 4u, r->d[1]);
        wr32(m, save_sp + 8u, r->a[0]);
        wr32(m, save_sp + 12u, r->a[1]);

        a0 = 0x00413410u;                           /* 0x0A22D8 lea.l $413410.l, a0 */
        d0 = set_word(r->d[0], rd16(m, 0x0041F776u)); /* 0x0A22DE move.w $41f776.l, d0 */
        d1 = rd32(m, a0 + 0x78u);                   /* 0x0A22E4 move.l $78(a0), d1 */
        r->a[0] = a0;
        r->d[0] = d0;
        r->d[1] = d1;

        push_long(m, r, a0);                        /* 0x0A22E8 movem.l a0, -(a7) */
        push_word(m, r, (uint16_t)d0);              /* 0x0A22EC move.w d0, -(a7) */
        push_long(m, r, d1);                        /* 0x0A22EE move.l d1, -(a7) */
        r->a[7] -= 2u;                              /* 0x0A22F0 move.b #$0, -(a7) */
        wr8(m, r->a[7], 0u);
        push_long(m, r, 0x000A22FAu);               /* 0x0A22F4 jsr $21de.l */
        if ((rc = Pb_0021DE(m, r)) < 0) return rc;
        r->a[7] += 8u;                              /* 0x0A22FA addq.l #$8, a7 */

        a0 = rd32(m, r->a[7]);                      /* 0x0A22FC movem.l (a7)+, a0 */
        r->a[7] += 4u;
        r->a[0] = a0;

        r->d[0] = (uint32_t)rd8(m, a0 + 0x3Fu);     /* 0x0A2300..0x0A2302 moveq #0, d0 ; move.b $3f(a0), d0 */
        push_long(m, r, 0x000A230Au);               /* 0x0A2306 bsr.w $a313e */
        if ((rc = Pb_0A313E(m, r)) < 0) return rc;

        push_long(m, r, r->a[1]);                   /* 0x0A230A move.l a1, -(a7) */
        r->a[7] -= 2u;                              /* 0x0A230C move.b #$0, -(a7) */
        wr8(m, r->a[7], 0u);
        push_long(m, r, 0x000A2316u);               /* 0x0A2310 jsr $22c4.l */
        if ((rc = Pb_0022C4(m, r)) < 0) return rc;
        r->a[7] += 6u;                              /* 0x0A2316 addq.l #$6, a7 */

        r->d[0] = rd32(m, save_sp + 0u);            /* 0x0A2318 movem.l (a7)+, d0-d1/a0-a1 */
        r->d[1] = rd32(m, save_sp + 4u);
        r->a[0] = rd32(m, save_sp + 8u);
        r->a[1] = rd32(m, save_sp + 12u);
        r->a[7] = save_sp + 16u;
    }

    push_long(m, r, 0x000A2322u);                   /* 0x0A231C jsr $a69f6.l */
    if ((rc = Pb_0A69F6(m, r)) < 0) return rc;
    return run_0A2082(m, r);                        /* 0x0A2322 bra.w $a2082 */
}
