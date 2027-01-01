/* ROM 0x0A26C6: update versus-mode 1P/2P object state, check round timer 0x41F7B6 < 0x78, and clear player inputs via Pb_0A2D66. */
#include "pb_auto.h"

/* partial 0x0A8FC4: P1/P2 HUD and object update (uses local P2 flip fix for Pb_0ACFDA and calls Pb_0AFA34). */
static int sub_0A9E06(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t sum = (uint32_t)rd16(m, a0 + 0x80u) + (uint32_t)rd16(m, a0 + 0x82u);
    uint16_t d0w = (sum > 0xFFFFu) ? 0xFFFFu : (uint16_t)sum;
    uint16_t c9c = rd16(m, a0 + 0x9Cu);
    uint16_t d1w = (uint16_t)r->d[1];

    if (d0w < c9c) {
        wr16(m, a0 + 0x9Cu, d0w);
        c9c = d0w;
    }
    wr16(m, a0 + 0x9Au, (uint16_t)(d0w - c9c));
    if (rd16(m, a0 + 0x9Au) != 0u) {
        wr16(m, a0 + 0x9Au, (uint16_t)(rd16(m, a0 + 0x9Au) - 1u));
        wr16(m, a0 + 0x9Cu, (uint16_t)(rd16(m, a0 + 0x9Cu) + 1u));
    }

    wr16(m, 0x0041F7CAu, 0u);
    d0w = rd16(m, a0 + 0x9Cu);

    if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {
        d1w = 0x0094u;
        if (d0w != 0u) {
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
                if (Pb_002A70(m, r) < 0) return -1;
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
                if (Pb_002A70(m, r) < 0) return -1;
                r->a[7] += 14u;
                wr16(m, 0x0041F7CAu, (uint16_t)(rd16(m, 0x0041F7CAu) + 1u));
            }
        }
    } else {
        d1w = 0x00A4u;
        if (d0w != 0u) {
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
                if (Pb_002A70(m, r) < 0) return -1;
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
                if (Pb_002A70(m, r) < 0) return -1;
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

/* partial 0x0B3CC6: raycast aim guide to find target bubble/ceiling. */
static int sub_0B3CC6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a2, a3, a4 = r->a[4];
    uint16_t d0w, d1w, d2w;
    uint16_t m6e = rd16(m, 0x0041F76Eu);

    r->a[7] -= 32u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->a[1]);
    wr32(m, r->a[7] + 20u, r->a[2]);
    wr32(m, r->a[7] + 24u, r->a[3]);
    wr32(m, r->a[7] + 28u, r->a[4]);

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

static int sub_0B4CBE(const f3mem_t *m, f3regs_t *r)
{
    int16_t col = (int16_t)(int8_t)r->d[1];
    int16_t row = (int16_t)(int8_t)r->d[2];
    uint16_t w = rd8(m, 0x0041F828u);
    uint16_t idx = (uint16_t)(((uint16_t)row * w) + (uint16_t)col);

    idx = (uint16_t)(idx << 4);
    push_long(m, r, r->d[5]);
    r->d[1] = set_word(r->d[1], (uint16_t)col);
    r->d[2] = set_word(r->d[2], idx);
    r->a[1] = r->a[4] + (uint32_t)(int32_t)(int16_t)idx;
    r->d[5] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;
    return 0;
}

static int sub_0B1494(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1], tbl;
    int16_t dir;
    int8_t c, row;

    r->a[7] -= 12u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[2]);
    wr32(m, r->a[7] + 8u, r->a[1]);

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

static int sub_0B497A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a2;
    uint16_t m72 = rd16(m, 0x0041F772u);
    uint32_t d0, d1;
    uint16_t cnt1, cnt0, d3w, x, y;
    uint8_t ang, b2;
    int rc;

    if ((rd8(m, 0x0041F838u) & 0x80u) == 0u ||
        (rd8(m, 0x0040AFE4u) == 0u && m72 != 1u && m72 != 2u) ||
        (rd8(m, a0) & 0x80u) == 0u || (rd8(m, a0) & 0x08u) == 0u) {
        r->a[7] += 4u;
        return 0;
    }

    b2 = rd8(m, a0 + 0x10u);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b2;
    if (b2 != rd8(m, a0 + 0x15u)) {
        wr8(m, a0 + 0x15u, b2);
        push_long(m, r, 0x000B49C8u);
        sub_0B3CC6(m, r);
        wr16(m, a0 + 0xB8u, rd16(m, 0x0041F78Cu));
        r->d[0] = rd32(m, 0x0041F694u);
        wr32(m, a0 + 0xBCu, r->d[0]);
    }
    r->d[0] = set_word(r->d[0], rd16(m, a0 + 0xB8u));
    wr16(m, a0 + 0xBAu, (uint16_t)r->d[0]);

    r->a[7] -= 40u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->a[0]);
    wr32(m, r->a[7] + 24u, r->a[1]);
    wr32(m, r->a[7] + 28u, r->a[2]);
    wr32(m, r->a[7] + 32u, r->a[3]);
    wr32(m, r->a[7] + 36u, r->a[4]);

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
            r->a[7] -= 12u;
            wr32(m, r->a[7] + 0u, r->d[0]);
            wr32(m, r->a[7] + 4u, r->a[0]);
            wr32(m, r->a[7] + 8u, r->a[2]);
            r->a[0] = a2;
            push_long(m, r, 0x000B4A9Eu);
            if ((rc = Pb_0B4EBE(m, r)) < 0) return rc;
            push_long(m, r, 0x000B4AA2u);
            if ((rc = Pb_0B39F8(m, r)) < 0) return rc;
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
            r->a[7] -= 8u;
            wr32(m, r->a[7] + 0u, r->d[1]);
            wr32(m, r->a[7] + 4u, r->a[2]);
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
            if (c2 == 0x21u || c2 == 0x22u) {
                d3w = (uint16_t)((rd16(m, 0x0041F84Cu) & 7u) + 0x0108u);
            } else {
                d3w = (uint16_t)((int16_t)(int8_t)(c2 - 1u) + 0x0108u);
            }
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
            if ((rc = Pb_002A70(m, r)) < 0) return rc;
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

/* partial 0x0ACFDA: local fix for P2 where 0x0AD22A and 0x0AD2BE call 0x0ADFE2 (flip=0). */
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

static int sub_0ACFDA_adfe2_flip(const f3mem_t *m, f3regs_t *r, uint8_t flip, uint32_t ret_addr)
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

static int sub_0ACFDA_draw_char(const f3mem_t *m, f3regs_t *r, uint32_t tbl,
                                uint16_t x_normal, uint16_t x_flip, uint16_t y,
                                uint32_t ret1, uint32_t ret2)
{
    uint32_t a2 = tbl;
    uint16_t mode = rd16(m, 0x0041F76Cu);
    uint16_t d0w, d2w;

    d0w = (mode == 2u || mode == 3u) ? rd16(m, 0x0041F77Cu) : rd16(m, 0x0041F782u);
    d0w = (uint16_t)(d0w << 1);
    a2 += (uint32_t)(int32_t)(int16_t)d0w;
    r->a[2] = a2;

    if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {
        d0w = x_normal;
        if (rd16(m, 0x0041F76Eu) == 1u) d0w = (uint16_t)(d0w + 0x0048u);
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], y);
        r->d[2] = set_word(r->d[2], rd16(m, a2));
        push_long(m, r, ret1);
        sub_0ACFDA_ae0be(m, r);
        push_long(m, r, ret2);
        if (sub_0ACFDA_adfe2_flip(m, r, 0u, 0x000ADFEAu) < 0) return -1;
    } else {
        d0w = x_flip;
        if (rd16(m, 0x0041F76Eu) == 1u) d0w = (uint16_t)(d0w + 0x0048u);
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], y);
        d2w = (uint16_t)(rd16(m, a2) + 1u);
        r->d[2] = set_word(r->d[2], d2w);
        push_long(m, r, (uint32_t)(ret1 + 0x2Au));
        sub_0ACFDA_ae0be(m, r);
        push_long(m, r, (uint32_t)(ret2 + 0x2Au));
        if (sub_0ACFDA_adfe2_flip(m, r, 0u, 0x000ADFEAu) < 0) return -1;
    }

    r->a[7] += 4u;
    return 0;
}

static int sub_0ACFDA_fixed(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t d2w = 0x001Bu;
    uint32_t a2 = 0x000AD0BAu;
    uint16_t mode = rd16(m, 0x0041F76Cu);
    uint16_t d0w, d3w;
    uint8_t d3b;

    r->a[7] -= 20u;
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);
    wr32(m, r->a[7] + 16u, r->a[4]);

    push_long(m, r, 0x000ACFE2u);
    r->d[0] = set_word(r->d[0], 0x0008u);
    r->d[1] = set_word(r->d[1], 0x009Du);
    if (rd16(m, 0x0041F76Eu) == 1u) d2w = 0x002Bu;
    r->d[2] = set_word(r->d[2], d2w);
    push_long(m, r, 0x000AD014u);
    sub_0ACFDA_ae0be(m, r);
    push_long(m, r, 0x000AD01Au);
    if (sub_0ACFDA_adfe2_flip(m, r, 0u, 0x000ADFEAu) < 0) return -1;
    r->a[7] += 4u;

    push_long(m, r, 0x000ACFE6u);
    d0w = (mode == 2u || mode == 3u) ? rd16(m, 0x0041F77Cu) : rd16(m, 0x0041F782u);
    d0w = (uint16_t)(d0w << 3);
    a2 += (uint32_t)(int32_t)(int16_t)d0w;
    r->a[2] = a2;
    d3b = (uint8_t)(rd8(m, a0 + 0x10u) + 0x40u);
    while (d3b >= 9u) d3b = (uint8_t)(d3b - 9u);
    d3w = (uint16_t)(int16_t)(int8_t)d3b;
    r->d[3] = set_word(r->d[3], d3w);
    if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {
        r->d[2] = set_word(r->d[2], rd16(m, a2 + 6u));
        push_long(m, r, 0x000AD072u);
        sub_0ACFDA_ae092(m, r);
        d0w = rd16(m, a2);
        if (rd16(m, 0x0041F76Eu) == 1u) d0w = (uint16_t)(d0w + 0x0048u);
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], rd16(m, a2 + 4u));
        push_long(m, r, 0x000AD08Cu);
        if (sub_0ACFDA_adfe2_flip(m, r, 0u, 0x000ADFEAu) < 0) return -1;
    } else {
        r->d[2] = set_word(r->d[2], (uint16_t)(rd16(m, a2 + 6u) + 1u));
        push_long(m, r, 0x000AD09Cu);
        sub_0ACFDA_ae092(m, r);
        d0w = rd16(m, a2 + 2u);
        if (rd16(m, 0x0041F76Eu) == 1u) d0w = (uint16_t)(d0w + 0x0048u);
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], rd16(m, a2 + 4u));
        push_long(m, r, 0x000AD0B8u);
        if (sub_0ACFDA_adfe2_flip(m, r, 1u, 0x000ADFFEu) < 0) return -1;
    }
    r->a[7] += 4u;

    push_long(m, r, 0x000ACFEAu);
    if (sub_0ACFDA_draw_char(m, r, 0x000AD232u, 0x005Cu, 0x0014u, 0x00AEu,
                             0x000AD200u, 0x000AD206u) < 0) return -1;

    push_long(m, r, 0x000ACFEEu);
    if (sub_0ACFDA_draw_char(m, r, 0x000AD2C6u, 0x0058u, 0x0018u, 0x00C6u,
                             0x000AD294u, 0x000AD29Au) < 0) return -1;

    r->a[0] = rd32(m, r->a[7] + 0u);
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->a[7] += 4u;
    return 0;
}

static int sub_0A8FC4(const f3mem_t *m, f3regs_t *r)
{
    int rc;
    uint16_t mode = rd16(m, 0x0041F772u);

    if (mode == 1u || mode == 2u) {
        push_long(m, r, 0x000A9020u);
        if ((rc = sub_0A9E06(m, r)) < 0) return rc;
        push_long(m, r, 0x000A9026u);
        if ((rc = sub_0ACFDA_fixed(m, r)) < 0) return rc;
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

    push_long(m, r, 0x000A8FDEu);
    if ((rc = sub_0A9E06(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8FE4u);
    if ((rc = sub_0ACFDA_fixed(m, r)) < 0) return rc;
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

static int call_pb(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc,
                   int (*fn)(const f3mem_t *, f3regs_t *))
{
    push_long(m, r, ret_pc);
    return fn(m, r);
}

int Pb_0A26C6(const f3mem_t *m, f3regs_t *r)
{
    int rc;
    uint16_t v;

    if ((rc = call_pb(m, r, 0x000A26CCu, Pb_0A905C)) < 0) return rc; /* 0x0A26C6 jsr $a905c.l */
    if ((rc = call_pb(m, r, 0x000A26D2u, Pb_0A81E8)) < 0) return rc; /* 0x0A26CC jsr $a81e8.l */
    if ((rc = call_pb(m, r, 0x000A26D8u, Pb_0AFEA6)) < 0) return rc; /* 0x0A26D2 jsr $afea6.l */
    if ((rc = call_pb(m, r, 0x000A26DEu, Pb_0B5072)) < 0) return rc; /* 0x0A26D8 jsr $b5072.l */
    if ((rc = call_pb(m, r, 0x000A26E4u, Pb_0B2362)) < 0) return rc; /* 0x0A26DE jsr $b2362.l */
    if ((rc = call_pb(m, r, 0x000A26EAu, sub_0A8FC4)) < 0) return rc; /* 0x0A26E4 jsr $a8fc4.l */
    if ((rc = call_pb(m, r, 0x000A26F0u, Pb_0B462E)) < 0) return rc; /* 0x0A26EA jsr $b462e.l */

    v = (uint16_t)(rd16(m, 0x0041F7B6u) + 1u);     /* 0x0A26F0 addi.w #$1, $41f7b6.l */
    wr16(m, 0x0041F7B6u, v);
    if (v < 0x0078u) {                              /* 0x0A26F8..0x0A2700 cmpi.w #$78, $41f7b6.l ; bcc.b $a2710 */
        wr16(m, 0x0041F774u, 0u);                   /* 0x0A2702 clr.w $41f774.l */
        wr16(m, 0x0041F772u, 0x0008u);              /* 0x0A2708 move.w #$8, $41f772.l */
    }

    if ((rc = call_pb(m, r, 0x000A2716u, Pb_0A8436)) < 0) return rc; /* 0x0A2710 jsr $a8436.l */
    if ((rc = call_pb(m, r, 0x000A271Cu, Pb_0A829E)) < 0) return rc; /* 0x0A2716 jsr $a829e.l */
    if ((rc = call_pb(m, r, 0x000A2722u, Pb_0AFEA6)) < 0) return rc; /* 0x0A271C jsr $afea6.l */
    if ((rc = call_pb(m, r, 0x000A2728u, Pb_0B5096)) < 0) return rc; /* 0x0A2722 jsr $b5096.l */
    if ((rc = call_pb(m, r, 0x000A272Eu, Pb_0B2362)) < 0) return rc; /* 0x0A2728 jsr $b2362.l */
    if ((rc = call_pb(m, r, 0x000A2734u, sub_0A8FC4)) < 0) return rc; /* 0x0A272E jsr $a8fc4.l */
    if ((rc = call_pb(m, r, 0x000A273Au, Pb_0B462E)) < 0) return rc; /* 0x0A2734 jsr $b462e.l */

    v = (uint16_t)(rd16(m, 0x0041F7B6u) + 1u);     /* 0x0A273A addi.w #$1, $41f7b6.l */
    wr16(m, 0x0041F7B6u, v);
    if (v < 0x0078u) {                              /* 0x0A2742..0x0A274A cmpi.w #$78, $41f7b6.l ; bcc.b $a275a */
        wr16(m, 0x0041F774u, 0u);                   /* 0x0A274C clr.w $41f774.l */
        wr16(m, 0x0041F772u, 0x0008u);              /* 0x0A2752 move.w #$8, $41f772.l */
    }

    if ((rc = call_pb(m, r, 0x000A2760u, Pb_0A8474)) < 0) return rc; /* 0x0A275A jsr $a8474.l */
    if ((rc = call_pb(m, r, 0x000A2766u, Pb_0AA012)) < 0) return rc; /* 0x0A2760 jsr $aa012.l */
    if ((rc = call_pb(m, r, 0x000A276Cu, Pb_0AADEC)) < 0) return rc; /* 0x0A2766 jsr $aadec.l */
    if ((rc = call_pb(m, r, 0x000A2770u, Pb_0A2D66)) < 0) return rc; /* 0x0A276C bsr.w $a2d66 */

    r->a[7] += 4u;                                  /* 0x0A2770 rts */
    return 0;
}
