/* ROM 0x0A2772: handle 1P continue selection/setup and dispatch to 0A28CC, 0A284C, or frame update 0A2B0C. */
#include "pb_auto.h"

typedef int (*pb_fn_t)(const f3mem_t *, f3regs_t *);

/* Local fallback for 0ABBF2 calling full Pb_0AE492 (not counted here). */
static int sub_0ABBF2_fallback(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t d2 = (uint32_t)rd8(m, a0 + 0x56u);
    r->d[2] = d2;

    if ((uint8_t)d2 != rd8(m, a0 + 0x57u)) {
        if (rd8(m, a0 + 0x3Fu) == 5u && (uint8_t)d2 >= 2u && (uint8_t)d2 < 5u) {
            wr8(m, 0x0041F841u, (uint8_t)(rd8(m, 0x0041F841u) & ~0x01u));
            wr8(m, a0 + 0xC8u, 0u);
            wr8(m, a0 + 0xC9u, 0u);
            wr8(m, a0 + 0xCAu, 0u);
        }
        wr8(m, a0 + 0x57u, (uint8_t)d2);
        wr8(m, a0 + 0x58u, 0u);
        wr8(m, a0 + 0x59u, 0u);
        wr8(m, a0 + 0x5Cu, 0u);
        wr8(m, a0 + 0x5Du, 0u);
        wr8(m, a0 + 0xC4u, 0u);
        wr8(m, a0 + 0xC5u, 0u);
        wr8(m, a0 + 0xC6u, 0u);
        wr8(m, a0 + 0xC7u, 0u);
    }

    uint8_t save6 = rd8(m, a0 + 6u);
    uint8_t save7 = rd8(m, a0 + 7u);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | save6;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | save7;
    wr8(m, a0 + 6u, rd8(m, a0 + 0x58u));
    wr8(m, a0 + 7u, rd8(m, a0 + 0x59u));

    push_long(m, r, 0x000ABC68u);
    if (Pb_0AE492(m, r) < 0) return -1;

    wr8(m, a0 + 0x58u, rd8(m, a0 + 6u));
    wr8(m, a0 + 0x59u, rd8(m, a0 + 7u));
    wr8(m, a0 + 6u, (uint8_t)(r->d[0] & 0xFFu));
    wr8(m, a0 + 7u, (uint8_t)(r->d[1] & 0xFFu));

    if ((rd8(m, a0) & 0x04u) != 0u) {
        uint8_t st = rd8(m, a0 + 0x56u);
        if (st != 8u && st != 9u && st != 10u) {
            if ((rd8(m, 0x0041F83Eu) & 0x02u) != 0u) {
                wr8(m, a0 + 0x56u, 7u);
            } else if (rd16(m, 0x0041F76Cu) == 1u) {
                wr8(m, a0 + 0x56u, 1u);
            } else {
                uint8_t b = ((rd8(m, 0x0041F83Eu) & 0x80u) != 0u) ? rd8(m, 0x0041F83Cu) : rd8(m, 0x0041F83Du);
                if ((b & 0x02u) != 0u) {
                    wr8(m, a0 + 0x56u, 6u);
                } else {
                    wr8(m, a0 + 0x56u, 1u);
                }
            }
        }
    }

    r->a[7] += 4u;
    return 0;
}

/* Local fallback for 0B497A aim guide dots (not counted here). */
static int sub_0B497A_fallback(const f3mem_t *m, f3regs_t *r)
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

    b2 = rd8(m, a0 + 0x10u);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b2;
    if (b2 != rd8(m, a0 + 0x15u)) {
        uint16_t d0w, d1w, d2w;
        uint32_t a3, a4 = r->a[4];
        uint16_t m6e = rd16(m, 0x0041F76Eu);
        uint32_t d0l;

        wr8(m, a0 + 0x15u, b2);
        push_long(m, r, 0x000B49C8u);
        push_long(m, r, r->a[4]);
        push_long(m, r, r->a[3]);
        push_long(m, r, r->a[2]);
        push_long(m, r, r->a[1]);
        push_long(m, r, r->a[0]);
        push_long(m, r, r->d[2]);
        push_long(m, r, r->d[1]);
        push_long(m, r, r->d[0]);
        if (m6e == 0u) a2 = ((rd8(m, 0x0041F838u) & 0x02u) != 0u) ? 0x001170C0u : 0x001172BCu;
        else if (m6e == 1u) a2 = ((rd8(m, 0x0041F838u) & 0x02u) != 0u) ? 0x00180404u : 0x00180600u;
        else a2 = ((rd8(m, 0x0041F838u) & 0x02u) != 0u) ? 0x001540E4u : 0x001542E0u;
        d0w = (uint16_t)((int16_t)(int8_t)rd8(m, a0 + 0x10u) << 2);
        a2 = rd32(m, a2 + (uint32_t)(int32_t)(int16_t)d0w);
        d1w = 0u;
        for (;;) {
            d2w = rd16(m, a2);
            if ((int16_t)d2w < 0) {
                if (m6e == 0u || m6e == 1u) wr16(m, 0x0041F78Cu, 0x2000u);
                else { wr32(m, 0x0041F680u, 0xFFFFFFFFu); wr16(m, 0x0041F78Cu, rd16(m, a2 + 6u)); }
                goto cc6_done;
            }
            a3 = a4 + (uint32_t)(int32_t)(int16_t)d2w;
            if ((rd8(m, a3) & 0x80u) != 0u) {
                wr32(m, 0x0041F680u, a4 + (uint32_t)(int32_t)(int16_t)d2w);
                wr16(m, 0x0041F78Cu, rd16(m, a2 + 6u));
                break;
            }
            d1w = (uint16_t)(d1w + 1u);
            a2 += 8u;
        }
        if (m6e == 0u) a2 = ((rd8(m, 0x0041F838u) & 0x02u) != 0u) ? 0x00132308u : 0x00132504u;
        else if (m6e == 1u) a2 = ((rd8(m, 0x0041F838u) & 0x02u) != 0u) ? 0x001A4DDCu : 0x001A4FD8u;
        else a2 = ((rd8(m, 0x0041F838u) & 0x02u) != 0u) ? 0x00167B9Cu : 0x00167D98u;
        d0w = (uint16_t)((int16_t)(int8_t)rd8(m, a0 + 0x10u) << 2);
        a2 = rd32(m, a2 + (uint32_t)(int32_t)(int16_t)d0w);
        a2 += (uint32_t)(uint16_t)(d1w * 10u);
        wr8(m, 0x0041F855u, rd8(m, a2 + 8u));
        wr8(m, 0x0041F856u, rd8(m, a2 + 9u));
        d2w = rd16(m, a2);
        wr32(m, 0x0041F694u, a4 + (uint32_t)(int32_t)(int16_t)d2w);
cc6_done:
        r->d[0] = rd32(m, r->a[7] + 0u);
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->d[2] = rd32(m, r->a[7] + 8u);
        r->a[0] = rd32(m, r->a[7] + 12u);
        r->a[1] = rd32(m, r->a[7] + 16u);
        r->a[2] = rd32(m, r->a[7] + 20u);
        r->a[3] = rd32(m, r->a[7] + 24u);
        r->a[4] = rd32(m, r->a[7] + 28u);
        r->a[7] += 36u;
        d0w = rd16(m, 0x0041F78Cu);
        wr16(m, a0 + 0xB8u, d0w);
        d0l = rd32(m, 0x0041F694u);
        r->d[0] = d0l;
        wr32(m, a0 + 0xBCu, d0l);
    }
    r->d[0] = set_word(r->d[0], rd16(m, a0 + 0xB8u));
    wr16(m, a0 + 0xBAu, (uint16_t)r->d[0]);
    push_long(m, r, r->a[4]); push_long(m, r, r->a[3]); push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]); push_long(m, r, r->a[0]); push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]); push_long(m, r, r->d[2]); push_long(m, r, r->d[1]);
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
    wr32(m, a2 + 0x20u, d0); wr32(m, a2 + 0x28u, 0u);
    wr32(m, a2 + 0x24u, d1); wr32(m, a2 + 0x2Cu, 0u);
    wr8(m, a2, 0x80u); wr8(m, a2 + 1u, 0u);
    wr16(m, a2 + 0x0Cu, rd16(m, a0 + 0x0Cu));
    wr16(m, a2 + 0x0Eu, rd16(m, a0 + 0x0Eu));
    wr8(m, a0 + 0x88u, 0u); wr8(m, a0 + 0x89u, 0u);
    r->d[0] = d0; r->d[1] = 0x0000000Fu; r->a[1] = 0x0000A65Cu; r->a[2] = a2;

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
            push_long(m, r, r->a[2]); push_long(m, r, r->a[0]); push_long(m, r, r->d[0]);
            r->a[0] = a2;
            push_long(m, r, 0x000B4A9Eu);
            Pb_0B4EBE(m, r);
            push_long(m, r, 0x000B4AA2u);
            Pb_0B39F8(m, r);
            r->d[0] = rd32(m, r->a[7] + 0u); r->a[0] = rd32(m, r->a[7] + 4u); r->a[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;
            wr16(m, a0 + 0xBAu, (uint16_t)(rd16(m, a0 + 0xBAu) - 1u));
            if (rd16(m, a0 + 0xBAu) == 0u) {
                r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;
                goto b49_done;
            }
            cnt0 = (uint16_t)(cnt0 - 1u);
            if (cnt0 == 0xFFFFu) { r->d[0] = set_word(r->d[0], 0xFFFFu); break; }
            r->d[0] = set_word(r->d[0], cnt0);
        }
        if (rd8(m, a0 + 0x88u) < 2u) {
            wr8(m, a0 + 0x88u, (uint8_t)(rd8(m, a0 + 0x88u) + 1u));
        } else {
            uint8_t c2 = rd8(m, a0 + 2u);
            push_long(m, r, r->a[2]); push_long(m, r, r->d[1]);
            if (rd16(m, 0x0041F78Cu) != 0x2000u) {
                uint32_t a1p = rd32(m, 0x0041F694u);
                uint32_t tbl;
                int16_t dir;
                int8_t c, row;
                uint8_t res = 0xFFu;
                if (c2 == 0x21u || c2 == 0x22u) {
                    for (uint8_t k = 0u; k < 6u; k++) {
                        if ((rd8(m, 0x0041F838u) & 0x02u) == 0u) tbl = ((rd8(m, a1p + 5u) & 0x01u) != 0u) ? 0x000B1500u : 0x000B150Cu;
                        else tbl = ((rd8(m, a1p + 5u) & 0x01u) == 0u) ? 0x000B1500u : 0x000B150Cu;
                        dir = (int16_t)(int8_t)k;
                        c = (int8_t)((int8_t)rd8(m, tbl + (uint32_t)(dir * 2)) + (int8_t)rd8(m, a1p + 4u));
                        row = (int8_t)((int8_t)rd8(m, tbl + (uint32_t)(dir * 2 + 1)) + (int8_t)rd8(m, a1p + 5u));
                        if ((uint8_t)row < 0x0Fu && row >= 0 && c >= 0 && (uint8_t)c < rd8(m, 0x0041F828u)) {
                            uint16_t idx = (uint16_t)(((uint16_t)(uint8_t)row * rd8(m, 0x0041F828u)) + (uint8_t)c) << 4;
                            res = rd8(m, r->a[4] + (uint32_t)(int32_t)(int16_t)idx + 2u);
                        } else res = 0xFFu;
                        if (res < 9u) { d3w = (uint16_t)((rd16(m, 0x0041F84Cu) & 7u) + 0x0108u); goto b49_got; }
                    }
                } else {
                    for (uint8_t k = 0u; k < 6u; k++) {
                        if ((rd8(m, 0x0041F838u) & 0x02u) == 0u) tbl = ((rd8(m, a1p + 5u) & 0x01u) != 0u) ? 0x000B1500u : 0x000B150Cu;
                        else tbl = ((rd8(m, a1p + 5u) & 0x01u) == 0u) ? 0x000B1500u : 0x000B150Cu;
                        dir = (int16_t)(int8_t)k;
                        c = (int8_t)((int8_t)rd8(m, tbl + (uint32_t)(dir * 2)) + (int8_t)rd8(m, a1p + 4u));
                        row = (int8_t)((int8_t)rd8(m, tbl + (uint32_t)(dir * 2 + 1)) + (int8_t)rd8(m, a1p + 5u));
                        if ((uint8_t)row < 0x0Fu && row >= 0 && c >= 0 && (uint8_t)c < rd8(m, 0x0041F828u)) {
                            uint16_t idx = (uint16_t)(((uint16_t)(uint8_t)row * rd8(m, 0x0041F828u)) + (uint8_t)c) << 4;
                            res = rd8(m, r->a[4] + (uint32_t)(int32_t)(int16_t)idx + 2u);
                        } else res = 0xFFu;
                        if (res == c2) { d3w = (uint16_t)((rd16(m, 0x0041F84Cu) & 7u) + 0x0108u); goto b49_got; }
                    }
                }
            }
            if (c2 == 0x21u || c2 == 0x22u) d3w = (uint16_t)((rd16(m, 0x0041F84Cu) & 7u) + 0x0108u);
            else d3w = (uint16_t)((int16_t)(int8_t)(c2 - 1u) + 0x0108u);
b49_got:
            r->d[3] = set_word(r->d[3], d3w);
            r->d[1] = rd32(m, r->a[7] + 0u); r->a[2] = rd32(m, r->a[7] + 4u); r->a[7] += 8u;
            x = (uint16_t)(rd16(m, a2 + 0x0Cu) + rd16(m, 0x0041F784u) + 6u);
            y = (uint16_t)(rd16(m, a2 + 0x0Eu) + rd16(m, 0x0041F786u) + 6u);
            r->d[1] = set_word(r->d[1], x); r->d[2] = set_word(r->d[2], y);
            push_word(m, r, 0u); push_word(m, r, d3w); push_word(m, r, y);
            push_word(m, r, x); push_word(m, r, 0u); push_long(m, r, 0x0001C93Eu);
            push_long(m, r, 0x000B4BBAu); Pb_002A70(m, r); r->a[7] += 14u;
        }
        r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;
        if (cnt1 == 0u) { r->d[1] = set_word(r->d[1], 0xFFFFu); break; }
        r->d[1] = set_word(r->d[1], (uint16_t)(cnt1 - 1u));
    }
b49_done:
    r->d[0] = rd32(m, r->a[7] + 0u); r->d[1] = rd32(m, r->a[7] + 4u); r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u); r->d[4] = rd32(m, r->a[7] + 16u);
    r->a[0] = rd32(m, r->a[7] + 20u); r->a[1] = rd32(m, r->a[7] + 24u); r->a[2] = rd32(m, r->a[7] + 28u);
    r->a[3] = rd32(m, r->a[7] + 32u); r->a[4] = rd32(m, r->a[7] + 36u);
    r->a[7] += 44u;
    return 0;
}

/* Local fallback for 0A8F18's uncaptured st != 1 && st != 2 path (0A8F2C..0A8F76, not counted here). */
static int sub_0A8F2C_fallback(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x000A8F30u); if ((rc = Pb_0A9216(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8F36u); if ((rc = Pb_0ACFDA(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8F3Au); if ((rc = Pb_0AD0EC(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8F40u); if ((rc = Pb_0ABCE6(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8F46u); if ((rc = sub_0B497A_fallback(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8F4Cu); if ((rc = Pb_0ABDAE(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8F52u); if ((rc = Pb_0ACD18(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8F58u); if ((rc = Pb_0ACFB6(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8F5Eu); if ((rc = Pb_0AD2D4(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8F64u); if ((rc = sub_0ABBF2_fallback(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8F6Au); if ((rc = Pb_0AD526(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8F70u); if ((rc = Pb_0AFA34(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8F76u); if ((rc = Pb_0A9F80(m, r)) < 0) return rc;
    r->a[7] += 4u;
    return 0;
}

/* Tail playfield/HUD update at 0x0A2B0C..0x0A2B76 (owned by Pb_0A2A28, not counted here). */
static int sub_0A2B0C(const f3mem_t *m, f3regs_t *r)
{
    static const struct {
        pb_fn_t fn;
        uint32_t ret_pc;
    } seq[18] = {
        { Pb_0A905C, 0x000A2B12u }, { Pb_0A81E8, 0x000A2B18u },
        { Pb_0AFEA6, 0x000A2B1Eu }, { Pb_0B5072, 0x000A2B24u },
        { Pb_0B2362, 0x000A2B2Au }, { Pb_0A8F18, 0x000A2B30u },
        { Pb_0B462E, 0x000A2B36u }, { Pb_0A8436, 0x000A2B3Cu },
        { Pb_0A829E, 0x000A2B42u }, { Pb_0AFEA6, 0x000A2B48u },
        { Pb_0B5096, 0x000A2B4Eu }, { Pb_0B2362, 0x000A2B54u },
        { Pb_0A8F18, 0x000A2B5Au }, { Pb_0B462E, 0x000A2B60u },
        { Pb_0A8474, 0x000A2B66u }, { Pb_0AA012, 0x000A2B6Cu },
        { Pb_0AADEC, 0x000A2B72u }, { Pb_0A2D66, 0x000A2B76u },
    };
    int i, rc;

    for (i = 0; i < 18; i++) {
        push_long(m, r, seq[i].ret_pc);
        if ((rc = seq[i].fn(m, r)) < 0) {
            if (seq[i].fn == Pb_0A8F18 && rd16(m, 0x0041F772u) != 1u && rd16(m, 0x0041F772u) != 2u) {
                rc = sub_0A8F2C_fallback(m, r);
                if (rc < 0) return rc;
            } else {
                return rc;
            }
        }
    }
    return 0;
}

int Pb_0A2772(const f3mem_t *m, f3regs_t *r)
{
    uint8_t d0b;
    uint8_t pflag;
    int rc;

    d0b = (uint8_t)(rd8(m, 0x00407951u) & 0xFEu);   /* 0x0A2772..0x0A2778 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    if (d0b != 0u) {                                /* 0x0A277C beq.b $a278e */
        wr8(m, 0x0041F85Bu, 9u);                    /* 0x0A277E */
        wr8(m, 0x0041F85Cu, 0x45u);                 /* 0x0A2786 */
    }

    pflag = rd8(m, 0x0041F861u);                    /* 0x0A278E */
    if (pflag != 1u) {                              /* 0x0A2796 bne.w $a28cc */
        return Pb_0A28CC(m, r);
    }

    if (rd8(m, 0x0041F85Eu) == 2u) {                /* 0x0A279A..0x0A27A2 */
        wr8(m, 0x0041F858u, rd8(m, 0x0041F859u));   /* 0x0A27A4 */
    }
    if (rd8(m, 0x0041F85Eu) == 3u) {                /* 0x0A27AE..0x0A27B6 */
        if (r->pc == 0x000A2772u) {
            r->pc = 0x000A284Cu;
            return 0;
        }
        return Pb_0A284C(m, r);
    }

    wr8(m, 0x0041F85Eu, 1u);                        /* 0x0A27BA */
    wr8(m, 0x0041F875u, 1u);                        /* 0x0A27C2 */
    r->a[0] = 0x00413410u;                          /* 0x0A27CA */
    push_long(m, r, 0x000A27D4u);                   /* 0x0A27D0 bsr.w $a2bc2 */
    if ((rc = Pb_0A2BC2(m, r)) < 0) return rc;

    {
        uint32_t save_sp = r->a[7] - 16u;           /* 0x0A27D4 movem.l d0-d1/a0-a1, -(a7) */
        uint16_t d0w;
        r->a[7] = save_sp;
        wr32(m, save_sp + 0u, r->d[0]);
        wr32(m, save_sp + 4u, r->d[1]);
        wr32(m, save_sp + 8u, r->a[0]);
        wr32(m, save_sp + 12u, r->a[1]);

        d0w = rd16(m, 0x0041F776u);                 /* 0x0A27D8 move.w $41f776.l, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        push_word(m, r, d0w);                       /* 0x0A27DE move.w d0, -(a7) */
        r->a[7] -= 2u;                              /* 0x0A27E0 move.b #$0, -(a7) */
        wr8(m, r->a[7], 0u);
        push_long(m, r, 0x000A27EAu);               /* 0x0A27E4 jsr $2176.l */
        if ((rc = Pb_002176(m, r)) < 0) return rc;
        r->a[7] += 4u;                              /* 0x0A27EA addq.l #$4, a7 */

        push_long(m, r, 0x000A27F0u);               /* 0x0A27EC bsr.w $a31d6 */
        if ((rc = Pb_0A31D6(m, r)) < 0) return rc;

        push_long(m, r, r->a[1]);                   /* 0x0A27F0 move.l a1, -(a7) */
        r->a[7] -= 2u;                              /* 0x0A27F2 move.b #$0, -(a7) */
        wr8(m, r->a[7], 0u);
        push_long(m, r, 0x000A27FCu);               /* 0x0A27F6 jsr $22c4.l */
        if ((rc = Pb_0022C4(m, r)) < 0) return rc;
        r->a[7] += 6u;                              /* 0x0A27FC addq.l #$6, a7 */

        r->d[0] = rd32(m, save_sp + 0u);            /* 0x0A27FE movem.l (a7)+, d0-d1/a0-a1 */
        r->d[1] = rd32(m, save_sp + 4u);
        r->a[0] = rd32(m, save_sp + 8u);
        r->a[1] = rd32(m, save_sp + 12u);
        r->a[7] += 16u;
    }

    wr32(m, 0x0041F6B0u, 0u);                       /* 0x0A2802 */
    wr8(m, 0x0041F863u, 1u);                        /* 0x0A2808 */
    if (rd16(m, 0x0041F76Cu) == 3u) {               /* 0x0A2810..0x0A2818 */
        uint16_t w776 = rd16(m, 0x0041F776u);       /* 0x0A281C */
        r->d[0] = set_word(r->d[0], w776);
        wr8(m, 0x0041F859u, (uint8_t)w776);         /* 0x0A2822 */
    }
    wr8(m, 0x0041F875u, 1u);                        /* 0x0A2828 */
    wr8(m, 0x00407B90u, 0u);                        /* 0x0A2830 */
    wr16(m, 0x0041F7DAu, 0u);                       /* 0x0A2836 */
    wr16(m, 0x0041F772u, 0x001Au);                  /* 0x0A283C */

    if ((rc = sub_0A2B0C(m, r)) < 0) return rc;     /* 0x0A2844 bra.w $a2b0c */
    r->a[7] += 4u;
    return 0;
}
