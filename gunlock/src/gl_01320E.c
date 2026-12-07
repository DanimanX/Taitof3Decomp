/* ROM 0x01320E: Dispatch active background scroll layer handlers at A5-0x4724..A5-0x3F24 (stride 0x200) */
#include "gl_auto.h"

/* ROM 0x012FCC: Compute scaled shadow/sprite offsets D0 and D1 from layer index D5 and scale factor D2 */
static int sub_012FCC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    int16_t d5w = (int16_t)(uint16_t)r->d[5];
    int16_t d2w = (int16_t)(uint16_t)r->d[2];
    int16_t tbl = (int16_t)rd16(m, (uint32_t)(0x012FF6 + (int32_t)d5w * 2)); /* 0x012FD0 */
    int32_t d0, d1;

    push_long(m, r, r->d[2]);                       /* 0x012FCC movem.l d2, -(a7) */
    d0 = (int32_t)tbl * (int32_t)d2w;               /* 0x012FD6 muls.w d2, d0 */
    d0 = (int32_t)((uint32_t)d0 << 8);              /* 0x012FD8 asl.l #8, d0 */

    d2w = (int16_t)(d2w & 0x00FE);                  /* 0x012FDA andi.w #$fe, d2 */
    d1 = 0x0071 * (int32_t)d2w;                     /* 0x012FDE..0x012FE2 muls.w d2, d1 */
    d1 = (int32_t)((uint32_t)d1 << 8);              /* 0x012FE4 asl.l #8, d1 */

    if (rd8(m, a5 - 0x5D51u) != 0u) {               /* 0x012FE6..0x012FEA */
        d0 = -d0;                                   /* 0x012FEC neg.l d0 */
        d1 = -d1;                                   /* 0x012FEE neg.l d1 */
    }

    r->d[0] = (uint32_t)d0;
    r->d[1] = (uint32_t)d1;
    r->d[2] = rd32(m, r->a[7]);                     /* 0x012FF0 movem.l (a7)+, d2 */
    r->a[7] = sp + 4u;                              /* 0x012FF4 rts */
    return 0;
}

/* ROM 0x012B24: Update basic scroll layer state (X/Y parallax + scale) and push previous coordinates to hardware registers */
static int sub_012B24(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t d5w = rd16(m, a4 + 4u);                /* 0x012B24 move.w $4(a4), d5 */
    uint16_t d0w = (uint16_t)(d5w << 2);            /* 0x012B28..0x012B2C */
    uint32_t a1 = 0x012F78u + (uint32_t)((int32_t)(int16_t)d0w * 4); /* 0x012B2E */
    uint32_t a0;
    uint32_t d7;
    int32_t d6, d3;
    uint32_t d2;
    uint8_t b;
    int32_t diff, s1, div, q, rem, d0s;
    int64_t prod;
    uint32_t d0;

    r->d[5] = (r->d[5] & 0xFFFF0000u) | d5w;

    a0 = rd32(m, a1); a1 += 4u; wr32(m, a0, rd32(m, a4 + 0x38u));
    a0 = rd32(m, a1); a1 += 4u; wr32(m, a0, rd32(m, a4 + 0x3Cu));
    a0 = rd32(m, a1); a1 += 4u; wr8(m, a0, rd8(m, a4 + 0x36u));
    a0 = rd32(m, a1); a1 += 4u; wr8(m, a0, rd8(m, a4 + 0x37u));
    r->a[0] = a0;
    r->a[1] = a1;

    d7 = rd16(m, a4 + 0x14u);
    d6 = ((int32_t)rd32(m, a4 + 0x10u)) >> 8;
    d6 = (int32_t)(int16_t)((uint16_t)d6 + 0x100u);
    wr16(m, a4 + 0x28u, (uint16_t)d6);

    d7 = (uint32_t)(-(int32_t)d7 + 0x10000);
    d3 = (int32_t)((uint32_t)((int64_t)d6 * (int32_t)d7));
    d3 = (-d3) >> 8;
    d3 += 0x10000;
    if (d3 < 0) {
        d3 = 0;
    }

    d2 = (uint32_t)(d3 >> 8);
    d2 = (d2 & 0xFFFF0000u) | (d2 & 0x00FFu);
    wr8(m, a4 + 0x36u, (uint8_t)d2);
    b = (uint8_t)d2;
    b = (uint8_t)(-(int8_t)(b >> 1) + (int8_t)0x80);
    wr8(m, a4 + 0x37u, b);

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    r->d[2] = d2;
    r->d[3] = (uint32_t)d3;
    r->d[6] = (uint32_t)d6;
    r->d[7] = d7;

    push_long(m, r, 0x012B9Cu);
    sub_012FCC(m, r);
    wr32(m, a4 + 0x38u, r->d[0]);
    wr32(m, a4 + 0x3Cu, r->d[1]);

    diff = (int32_t)rd32(m, a5 - 0x2968u) - (int32_t)rd32(m, a4 + 8u);
    s1 = (int32_t)((uint32_t)rd8(m, a4 + 0x16u) << 8);
    prod = (int64_t)diff * (int64_t)s1;
    div = (int32_t)rd8(m, a4 + 0x17u);
    q = (int32_t)(prod / (int64_t)div);
    rem = (int32_t)(prod % (int64_t)div);
    d0 = (uint32_t)q + 0x00900000u;
    wr32(m, a4 + 0x3Cu, rd32(m, a4 + 0x3Cu) + d0);
    d0 = (d0 >> 16) | (d0 << 16);
    wr16(m, a4 + 0x32u, (uint16_t)d0);

    d0s = (int32_t)(rd32(m, a4 + 0x0Cu) + rd32(m, a5 - 0x2954u));
    wr32(m, a4 + 0x0Cu, (uint32_t)d0s);
    s1 = (int32_t)((uint32_t)rd8(m, a4 + 0x16u) << 8);
    prod = (int64_t)d0s * (int64_t)s1;
    div = (int32_t)rd8(m, a4 + 0x17u);
    q = (int32_t)(prod / (int64_t)div);
    rem = (int32_t)(prod % (int64_t)div);
    r->d[1] = (uint32_t)div;
    r->d[4] = (uint32_t)rem;

    wr32(m, a4 + 0x38u, rd32(m, a4 + 0x38u) + (uint32_t)q);
    d0 = ((uint32_t)q >> 16) | ((uint32_t)q << 16);
    r->d[0] = d0;
    wr16(m, a4 + 0x34u, (uint16_t)d0);
    wr16(m, a4 + 0x18u, (uint16_t)d0);
    r->a[7] = sp + 4u;
    return 0;
}

/* ROM 0x012C04: Update scroll layer state (vertical parallax + scale) and push previous coordinates to hardware registers */
static int sub_012C04(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t d5w = rd16(m, a4 + 4u);
    uint16_t d0w = (uint16_t)(d5w << 2);
    uint32_t a1 = 0x012F78u + (uint32_t)((int32_t)(int16_t)d0w * 4);
    uint32_t a0;
    uint32_t d7;
    int32_t d6, d3;
    uint32_t d2;
    uint8_t b;
    int32_t diff, s1, div, q, rem;
    int64_t prod;
    uint32_t res;

    r->d[5] = (r->d[5] & 0xFFFF0000u) | d5w;

    a0 = rd32(m, a1); a1 += 4u; wr32(m, a0, rd32(m, a4 + 0x38u));
    a0 = rd32(m, a1); a1 += 4u; wr32(m, a0, rd32(m, a4 + 0x3Cu));
    a0 = rd32(m, a1); a1 += 4u; wr8(m, a0, rd8(m, a4 + 0x36u));
    a0 = rd32(m, a1); a1 += 4u; wr8(m, a0, rd8(m, a4 + 0x37u));
    r->a[0] = a0;
    r->a[1] = a1;

    d7 = rd16(m, a4 + 0x14u);
    d6 = ((int32_t)rd32(m, a4 + 0x10u)) >> 8;
    d6 = (int32_t)(int16_t)((uint16_t)d6 + 0x100u);
    wr16(m, a4 + 0x28u, (uint16_t)d6);

    d7 = (uint32_t)(-(int32_t)d7 + 0x10000);
    d3 = (int32_t)((uint32_t)((int64_t)d6 * (int32_t)d7));
    d3 = (-d3) >> 8;
    d3 += 0x10000;
    if (d3 < 0) {
        d3 = 0;
    }

    d2 = (uint32_t)(d3 >> 8);
    d2 = (d2 & 0xFFFF0000u) | (d2 & 0x00FFu);
    b = (uint8_t)d2;
    b = (uint8_t)(-(int8_t)(b >> 1) + (int8_t)0x80);
    wr8(m, a4 + 0x37u, b);

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    r->d[2] = d2;
    r->d[3] = (uint32_t)d3;
    r->d[6] = (uint32_t)d6;
    r->d[7] = d7;

    push_long(m, r, 0x012C78u);
    sub_012FCC(m, r);
    wr32(m, a4 + 0x3Cu, r->d[1]);

    diff = (int32_t)rd32(m, a5 - 0x2968u) - (int32_t)rd32(m, a4 + 8u);
    s1 = (int32_t)((uint32_t)rd8(m, a4 + 0x16u) << 8);
    prod = (int64_t)diff * (int64_t)s1;
    div = (int32_t)rd8(m, a4 + 0x17u);
    q = (int32_t)(prod / (int64_t)div);
    rem = (int32_t)(prod % (int64_t)div);
    r->d[1] = (uint32_t)div;
    r->d[4] = (uint32_t)rem;

    res = (uint32_t)q + 0x00900000u;
    wr32(m, a4 + 0x3Cu, rd32(m, a4 + 0x3Cu) + res);
    res = (res >> 16) | (res << 16);
    r->d[0] = res;
    wr16(m, a4 + 0x32u, (uint16_t)res);
    r->a[7] = sp + 4u;
    return 0;
}

/* ROM 0x012D4C: Update full scroll layer state (X/Y parallax, scale, and inverse depth coefficients) */
static int sub_012D4C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t d5w = rd16(m, a4 + 4u);
    uint16_t d0w = (uint16_t)(d5w << 2);
    uint32_t a1 = 0x012F78u + (uint32_t)((int32_t)(int16_t)d0w * 4);
    uint32_t a0;
    uint32_t d7;
    int32_t d6, d3;
    uint32_t d2;
    uint8_t b;
    int32_t diff, s1, div, q, rem, d0s, d1s;
    int64_t prod;
    uint32_t d0;

    r->d[5] = (r->d[5] & 0xFFFF0000u) | d5w;

    a0 = rd32(m, a1); a1 += 4u; wr32(m, a0, rd32(m, a4 + 0x38u));
    a0 = rd32(m, a1); a1 += 4u; wr32(m, a0, rd32(m, a4 + 0x3Cu));
    a0 = rd32(m, a1); a1 += 4u; wr8(m, a0, rd8(m, a4 + 0x36u));
    a0 = rd32(m, a1); a1 += 4u; wr8(m, a0, rd8(m, a4 + 0x37u));
    r->a[0] = a0;
    r->a[1] = a1;

    d7 = rd16(m, a4 + 0x14u);
    d6 = ((int32_t)rd32(m, a4 + 0x10u)) >> 8;
    d6 = (int32_t)(int16_t)((uint16_t)d6 + 0x100u);
    wr16(m, a4 + 0x28u, (uint16_t)d6);

    d7 = (uint32_t)(-(int32_t)d7 + 0x10000);
    d3 = (int32_t)((uint32_t)((int64_t)d6 * (int32_t)d7));
    d3 = (-d3) >> 8;
    d3 += 0x10000;
    if (d3 < 0) {
        d3 = 0;
    }

    d2 = (uint32_t)(d3 >> 8);
    d2 = (d2 & 0xFFFF0000u) | (d2 & 0x00FFu);
    wr8(m, a4 + 0x36u, (uint8_t)d2);
    b = (uint8_t)d2;
    b = (uint8_t)(-(int8_t)(b >> 1) + (int8_t)0x80);
    wr8(m, a4 + 0x37u, b);

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    r->d[2] = d2;
    r->d[3] = (uint32_t)d3;
    r->d[6] = (uint32_t)d6;
    r->d[7] = d7;

    push_long(m, r, 0x012DC4u);
    sub_012FCC(m, r);
    wr32(m, a4 + 0x38u, r->d[0]);
    wr32(m, a4 + 0x3Cu, r->d[1]);

    diff = (int32_t)rd32(m, a5 - 0x2968u) - (int32_t)rd32(m, a4 + 8u);
    s1 = (int32_t)((uint32_t)rd8(m, a4 + 0x16u) << 8);
    prod = (int64_t)diff * (int64_t)s1;
    div = (int32_t)rd8(m, a4 + 0x17u);
    q = (int32_t)(prod / (int64_t)div);
    rem = (int32_t)(prod % (int64_t)div);
    r->d[1] = (uint32_t)div;
    r->d[4] = (uint32_t)rem;

    d0 = (uint32_t)q;
    if ((uint16_t)d2 == 0u) {
        d0 &= 0xFFFF0000u;
    }
    if ((uint16_t)d2 == 0x80u) {
        d0 &= 0xFFFF8000u;
    }
    d0 += 0x00900000u;
    wr32(m, a4 + 0x3Cu, rd32(m, a4 + 0x3Cu) + d0);
    d0 = (d0 >> 16) | (d0 << 16);
    wr16(m, a4 + 0x32u, (uint16_t)d0);

    if ((uint16_t)d2 != 0u) {
        d0 = (d0 >> 16) | (d0 << 16);
        d0s = -(int32_t)(d0 - 0x00900000u);
        d1s = 0x10000 - d3;
        d0 = (uint32_t)(d0s / d1s);
        r->d[1] = (uint32_t)d1s;
        wr16(m, a4 + 0x20u, (uint16_t)d0);
    } else {
        uint16_t w = (uint16_t)(-(int16_t)((uint16_t)d0 - 0x90u));
        d0 = (d0 & 0xFFFF0000u) | w;
        wr16(m, a4 + 0x20u, w);
    }

    d0s = (int32_t)(rd32(m, a4 + 0x0Cu) + rd32(m, a5 - 0x2954u));
    wr32(m, a4 + 0x0Cu, (uint32_t)d0s);
    s1 = (int32_t)((uint32_t)rd8(m, a4 + 0x16u) << 8);
    prod = (int64_t)d0s * (int64_t)s1;
    div = (int32_t)rd8(m, a4 + 0x17u);
    q = (int32_t)(prod / (int64_t)div);
    rem = (int32_t)(prod % (int64_t)div);
    r->d[1] = (uint32_t)div;
    r->d[4] = (uint32_t)rem;

    d0 = (uint32_t)q;
    if ((uint16_t)d2 == 0u) {
        d0 &= 0xFFFF0000u;
    }
    if ((uint16_t)d2 == 0x80u) {
        d0 &= 0xFFFF8000u;
    }
    wr32(m, a4 + 0x38u, rd32(m, a4 + 0x38u) + d0);
    d0 = (d0 >> 16) | (d0 << 16);
    wr16(m, a4 + 0x34u, (uint16_t)d0);
    wr16(m, a4 + 0x18u, (uint16_t)d0);

    if ((uint16_t)d2 != 0u) {
        d0 = (d0 >> 16) | (d0 << 16);
        d0s = -(int32_t)d0;
        d1s = 0x10000 - d3;
        d0 = (uint32_t)(d0s / d1s);
        r->d[1] = (uint32_t)d1s;
        wr16(m, a4 + 0x22u, (uint16_t)d0);
    } else {
        uint16_t w = (uint16_t)(-(int16_t)(uint16_t)d0);
        d0 = (d0 & 0xFFFF0000u) | w;
        wr16(m, a4 + 0x22u, w);
    }

    r->d[0] = d0;
    r->a[7] = sp + 4u;
    return 0;
}

/* ROM 0x0024A4: Clear (D0+1)x(D1+1) tilemap longs at A0 with stride 0x100 */
static int sub_0024A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint32_t d1 = r->d[1];
    uint16_t d0w = (uint16_t)r->d[0];

    push_word(m, r, (uint16_t)r->d[2]);
    for (;;) {
        uint16_t cnt;

        d1 = (d1 >> 16) | (d1 << 16);
        d1 = (d1 & 0xFFFF0000u) | d0w;
        a1 = a0;
        cnt = (uint16_t)d1;
        for (;;) {
            wr32(m, a1, 0u);
            a1 += 4u;
            cnt = (uint16_t)(cnt - 1u);
            if (cnt == 0xFFFFu) {
                break;
            }
        }
        d1 = (d1 & 0xFFFF0000u) | 0xFFFFu;
        a0 += 0x100u;
        d1 = (d1 >> 16) | (d1 << 16);
        cnt = (uint16_t)((uint16_t)d1 - 1u);
        d1 = (d1 & 0xFFFF0000u) | cnt;
        if (cnt == 0xFFFFu) {
            break;
        }
    }

    r->d[1] = d1;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, r->a[7]);
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] = sp + 4u;
    return 0;
}

/* ROM 0x01311A: Execute scroll layer tilemap stream commands from (A4+0x1C) into tilemap RAM */
static int sub_01311A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint16_t w4 = rd16(m, a4 + 4u);
    uint32_t a3 = rd32(m, 0x0131D8u + (uint32_t)((int32_t)(int16_t)w4 * 4)) + 0x1000u;
    uint16_t w1a = (uint16_t)(rd16(m, a4 + 0x1Au) + 0x40u);
    uint32_t a2;
    uint32_t d0 = (r->d[0] & 0xFFFF0000u) | w1a;

    wr16(m, a4 + 0x1Au, w1a);
    w1a = (uint16_t)((w1a + 0x140u) & 0x03F0u);
    w1a >>= 2;
    d0 = (d0 & 0xFFFF0000u) | w1a;
    a3 = (uint32_t)((int32_t)a3 + (int32_t)(int16_t)w1a);
    a2 = rd32(m, a4 + 0x1Cu);

    for (;;) {
        uint16_t cmd = rd16(m, a2);
        a2 += 2u;
        d0 = (d0 & 0xFFFF0000u) | cmd;
        if ((cmd & 0x8000u) == 0u) {
            uint32_t a0 = a3;
            int16_t dy = (int16_t)(int8_t)rd8(m, a2++);
            int32_t dy_l = (int32_t)dy << 8;
            int16_t dx;
            uint32_t l, d2, rot_l;
            uint16_t idx;

            d0 = (d0 & 0xFFFF0000u) | (cmd & 0x01FFu);
            d0 = (d0 >> 16) | (d0 << 16);
            a0 = (uint32_t)((int32_t)a0 + (int32_t)(int16_t)(uint16_t)dy_l);
            dx = (int16_t)((int8_t)rd8(m, a2++) * 4);
            a0 = (uint32_t)((int32_t)a0 + dx);

            l = rd32(m, a2);
            a2 += 4u;
            d2 = l & 0x0FFFFFFFu;
            rot_l = (l << 3) | (l >> 29);
            idx = (uint16_t)(rot_l & 7u);

            r->d[0] = d0;
            r->d[1] = (rot_l & 0xFFFF0000u) | idx;
            r->d[2] = d2;
            r->a[0] = a0;
            r->a[1] = d2;
            r->a[2] = a2;
            r->a[3] = a3;

            switch (idx) {
            case 0u:
                push_long(m, r, 0x01317Au);
                Gl_001F7C(m, r);
                break;
            default:
                /* 0x013174 (no capture reaches other jump-table indices yet, not counted) */
                return -1;
            }
            d0 = r->d[0];
            if ((rd8(m, a2) & 0x40u) != 0u) {
                break;
            }
        } else {
            uint8_t op = (uint8_t)(cmd & 0x00FFu);
            d0 = (d0 & 0xFFFF0000u) | op;
            if (op == 0u) {
                uint32_t a0 = a3;
                int16_t dy = (int16_t)(int8_t)rd8(m, a2++);
                int32_t dy_l = (int32_t)dy << 8;
                int16_t dx;

                a0 = (uint32_t)((int32_t)a0 + (int32_t)(int16_t)(uint16_t)dy_l);
                dx = (int16_t)((int8_t)rd8(m, a2++) * 4);
                a0 = (uint32_t)((int32_t)a0 + dx);
                r->d[1] = rd8(m, a2++);
                r->d[0] = rd8(m, a2++);
                r->a[0] = a0;
                r->a[2] = a2;
                r->a[3] = a3;
                push_long(m, r, 0x0131CAu);
                sub_0024A4(m, r);
                d0 = r->d[0];
                if ((rd8(m, a2) & 0x40u) != 0u) {
                    break;
                }
            } else {
                /* 0x01318C..0x0131A6 (no capture reaches it yet, not counted) */
                return -1;
            }
        }
    }

    wr32(m, a4 + 0x1Cu, a2);
    r->d[0] = d0;
    r->a[2] = a2;
    r->a[3] = a3;
    r->a[7] = sp + 4u;
    return 0;
}

/* ROM 0x01310A: Advance tilemap stream if X progress (A4+0x18 - A4+0x1A) >= 0x40 */
static int sub_01310A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    int16_t diff = (int16_t)(rd16(m, a4 + 0x18u) - rd16(m, a4 + 0x1Au));

    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)diff;
    if (diff >= 0x40) {
        return sub_01311A(m, r);
    }
    r->a[7] = sp + 4u;
    return 0;
}

/* ROM 0x0148D0: Fill 224 scanlines of line-scroll (A5-0x5CA8) and line-scale (A5-0x5CB8) from 64-byte table at 0x014916 */
static int sub_0148D0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = (r->d[0] & 0xFFFF0000u) | (rd16(m, a5 - 0x7F50u) & 0x003Fu);
    uint32_t d1 = r->d[1];
    uint32_t a0 = 0x014916u + (uint32_t)(int32_t)(int16_t)(uint16_t)d0;
    uint32_t a1 = 0x014956u;
    uint32_t a2 = rd32(m, a5 - 0x5CA8u);
    uint32_t a3 = rd32(m, a5 - 0x5CB8u);
    uint32_t a6 = 0x0001016Cu;
    uint32_t d2 = (r->d[2] & 0xFFFFFF00u) | rd8(m, a5 - 0x7F31u);
    uint16_t d7w = 0x00DFu;

    for (;;) {
        uint8_t b = rd8(m, a0++);
        uint16_t w = (uint16_t)(((uint16_t)b << 8) | (uint8_t)d2);
        d0 = (d0 & 0xFFFF0000u) | w;
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)b;
        wr16(m, a2, w);
        a2 += 2u;
        wr16(m, a3, rd16(m, a6 + ((uint32_t)b << 1)));
        a3 += 2u;
        if (a0 >= a1) {
            a0 = 0x014916u;
        }
        d7w = (uint16_t)(d7w - 1u);
        if (d7w == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = a3;
    r->a[6] = a6;
    r->a[7] = sp + 4u;
    return 0;
}

/* ROM 0x014630: Update scroll layer via 0x012C04 and adjust X scroll by (A5-0x2954) * 65536 / 0xA00 */
static int sub_014630(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0;

    push_long(m, r, 0x014634u);
    sub_012C04(m, r);

    d0 = rd32(m, a5 - 0x2954u);
    d0 = (d0 >> 16) | (d0 << 16);
    d0 &= 0xFFFF0000u;
    d0 = (uint32_t)((int32_t)d0 / 0x0A00);
    wr32(m, a4 + 0x38u, rd32(m, a4 + 0x38u) + d0);
    r->d[0] = d0;
    r->a[7] = sp + 4u;
    return 0;
}

/* ROM 0x014868: Update stage-4 cloud/haze scroll layer via 0x012B24 and line-scroll/scale RAM via 0x0148D0 */
static int sub_014868(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t ptr = rd32(m, a5 - 0x4108u);

    if (rd32(m, ptr + 4u) == 0x000D2B86u) {
        /* 0x014884 (no capture reaches it yet, not counted) */
        return -1;
    }

    push_long(m, r, 0x01487Au);
    sub_012B24(m, r);
    wr16(m, a5 - 0x7F4Eu, 0u);
    push_long(m, r, 0x014882u);
    sub_0148D0(m, r);
    r->a[7] = sp + 4u;
    return 0;
}

/* ROM 0x014056: Update stage-3 ground/terrain scroll layer via 0x012B24 and step tilemap stream via 0x01310A */
static int sub_014056(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    int rc;

    if (rd16(m, rd32(m, a4 + 0x1Cu)) == 0x8002u) {
        /* 0x0141E4 (no capture reaches it yet, not counted) */
        return -1;
    }

    push_long(m, r, 0x014066u);
    sub_012B24(m, r);
    wr16(m, a5 - 0x7F48u, (uint16_t)(rd16(m, a5 - 0x7F48u) + 8u));
    push_long(m, r, 0x01406Eu);
    rc = sub_01310A(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] = sp + 4u;
    return 0;
}

/* ROM 0x013E46: Update stage-3 foreground layer via 0x012D4C, offset X by -0x20, and step tilemap stream */
static int sub_013E46(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    int rc;

    push_long(m, r, 0x013E4Au);                     /* 0x013E46 jsr $12d4c */
    sub_012D4C(m, r);
    wr16(m, a5 - 0x7F3Cu, (uint16_t)(rd16(m, a5 - 0x7F3Cu) - 0x20u)); /* 0x013E4A */
    wr16(m, a4 + 0x34u, (uint16_t)(rd16(m, a4 + 0x34u) - 0x20u));     /* 0x013E50 */
    push_long(m, r, 0x013E5Au);                     /* 0x013E56 jsr $1310a */
    rc = sub_01310A(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] = sp + 4u;                              /* 0x013E5A rts */
    return 0;
}

static int dispatch_layer(const f3mem_t *m, f3regs_t *r, uint32_t fn, uint32_t ret_pc)
{
    push_long(m, r, ret_pc);
    switch (fn) {
    case 0x013E46u: return sub_013E46(m, r);
    case 0x014056u: return sub_014056(m, r);
    case 0x014630u: return sub_014630(m, r);
    case 0x014868u: return sub_014868(m, r);
    default:
        /* unreached layer handler (not counted) */
        return -1;
    }
}

int Gl_01320E(const f3mem_t *m, f3regs_t *r)
{
    static const int32_t slot_offs[5] = { -0x4724, -0x4524, -0x4324, -0x4124, -0x3F24 };
    static const uint32_t ret_pcs[5] = { 0x01321Cu, 0x013228u, 0x013234u, 0x013240u, 0x01324Cu };
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    int i;

    push_long(m, r, r->a[6]);                       /* 0x01320E move.l a6, -(a7) */
    for (i = 0; i < 5; i++) {                       /* 0x013210..0x013248 */
        uint32_t slot = (uint32_t)((int32_t)a5 + slot_offs[i]);
        uint32_t fn;
        r->a[4] = slot;
        fn = rd32(m, slot);
        if (fn != 0u) {
            int rc = dispatch_layer(m, r, fn, ret_pcs[i]);
            if (rc < 0) {
                return rc;
            }
        }
    }

    r->a[6] = rd32(m, r->a[7]);                     /* 0x01324C movea.l (a7)+, a6 */
    r->a[7] = sp + 4u;                              /* 0x01324E rts */
    return 0;
}
