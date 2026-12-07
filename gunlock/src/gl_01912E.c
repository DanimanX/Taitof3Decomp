/* ROM 0x01912E: update layer via 0x012D4C (with perspective-corrected A4+0x20/0x22), advance *(A5-0x7F40) and A4+0x32 by 8, and run tilemap script check 0x01310A. */
#include "gl_auto.h"

/* ROM 0x012FCC: compute layer scroll delta (D0, D1) from table 0x012FF6[D5] and zoom D2, negated if *(A5-0x5D51) != 0. */
static int sGl_012FCC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d5w = (uint16_t)r->d[5];
    uint16_t d2w = (uint16_t)r->d[2];
    int16_t tbl = (int16_t)rd16(m, 0x00012FF6u + (uint32_t)(int16_t)d5w * 2u); /* 0x012FD0 */
    int32_t d0 = (int32_t)((int32_t)(int16_t)d2w * (int32_t)tbl) << 8; /* 0x012FD6..0x012FD8 */
    int32_t d1;

    push_long(m, r, r->d[2]);                                   /* 0x012FCC movem.l d2, -(a7) */
    d2w &= 0x00FEu;                                             /* 0x012FDA andi.w #$fe, d2 */
    d1 = (int32_t)((int32_t)(int16_t)d2w * 0x0071) << 8;        /* 0x012FDE..0x012FE4 */
    if (rd8(m, a5 - 0x5D51u) != 0u) {                           /* 0x012FE6..0x012FEA */
        d0 = -d0;                                               /* 0x012FEC neg.l d0 */
        d1 = -d1;                                               /* 0x012FEE neg.l d1 */
    }
    r->d[0] = (uint32_t)d0;
    r->d[1] = (uint32_t)d1;
    r->d[2] = rd32(m, r->a[7]);                                 /* 0x012FF0 movem.l (a7)+, d2 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                              /* 0x012FF4 rts */
    return 0;
}

/* ROM 0x012D4C: commit previous layer regs via 0x012F78[A4+4], compute scale/scroll with rounding masks and perspective offsets A4+0x20/0x22. */
static int sGl_012D4C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t d5w = rd16(m, a4 + 4u);                            /* 0x012D4C move.w $4(a4), d5 */
    uint16_t idx = (uint16_t)(d5w * 4u);                        /* 0x012D50..0x012D54 */
    uint32_t a1 = 0x00012F78u + (uint32_t)(int16_t)idx * 4u;    /* 0x012D56 lea.l $220(pc, d0.w * 4), a1 */
    uint32_t a0;
    int32_t d7, d6, d3, d2;
    uint8_t d0b;
    int64_t prod, num;
    int32_t div_res, rem_res, den;
    uint32_t u0, d1_out;

    a0 = rd32(m, a1); a1 += 4u; wr32(m, a0, rd32(m, a4 + 0x38u)); /* 0x012D5C..0x012D5E */
    a0 = rd32(m, a1); a1 += 4u; wr32(m, a0, rd32(m, a4 + 0x3Cu)); /* 0x012D62..0x012D64 */
    a0 = rd32(m, a1); a1 += 4u; wr8(m, a0, rd8(m, a4 + 0x36u));   /* 0x012D68..0x012D6A */
    a0 = rd32(m, a1); a1 += 4u; wr8(m, a0, rd8(m, a4 + 0x37u));   /* 0x012D6E..0x012D70 */

    d7 = (int32_t)rd16(m, a4 + 0x14u);                          /* 0x012D74..0x012D76 */
    d6 = (int32_t)rd32(m, a4 + 0x10u) >> 8;                     /* 0x012D7A..0x012D7E */
    d6 = (int32_t)(int16_t)((uint16_t)d6 + 0x0100u);            /* 0x012D80..0x012D84 */
    wr16(m, a4 + 0x28u, (uint16_t)d6);                          /* 0x012D86 */

    d7 = -d7 + 0x00010000;                                      /* 0x012D8A..0x012D8C */
    d3 = d7 * d6;                                               /* 0x012D92..0x012D94 */
    d3 = ((-d3) >> 8) + 0x00010000;                             /* 0x012D98..0x012D9C */
    if (d3 < 0) {                                               /* 0x012DA2 bpl */
        d3 = 0;                                                 /* 0x012DA4 (no capture reaches it yet, not counted) */
    }
    d2 = (d3 >> 8) & 0x000000FF;                                /* 0x012DA6..0x012DAA */
    wr8(m, a4 + 0x36u, (uint8_t)d2);                            /* 0x012DAE */
    d0b = (uint8_t)((uint8_t)(-(int8_t)((uint8_t)d2 >> 1)) + 0x80u); /* 0x012DB2..0x012DB8 */
    wr8(m, a4 + 0x37u, d0b);                                    /* 0x012DBC */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    r->d[2] = set_word(r->d[2], (uint16_t)d2);
    r->d[3] = (uint32_t)d3;
    r->d[5] = set_word(r->d[5], d5w);
    r->d[6] = (uint32_t)d6;
    r->d[7] = (uint32_t)d7;
    r->a[0] = a0;
    r->a[1] = a1;

    push_long(m, r, 0x00012DC4u);                               /* 0x012DC0 jsr $12fcc(pc) */
    sGl_012FCC(m, r);
    wr32(m, a4 + 0x38u, r->d[0]);                               /* 0x012DC4 */
    wr32(m, a4 + 0x3Cu, r->d[1]);                               /* 0x012DC8 */

    u0 = rd32(m, a5 - 0x2968u) - rd32(m, a4 + 8u);              /* 0x012DCC..0x012DD0 */
    prod = (int64_t)(int32_t)u0 * (int64_t)((int32_t)rd8(m, a4 + 0x16u) << 8); /* 0x012DD4..0x012DDC */
    den = (int32_t)rd8(m, a4 + 0x17u);                          /* 0x012DE0..0x012DE2 */
    if (den == 0) {
        return -1;
    }
    div_res = (int32_t)(prod / den);                            /* 0x012DE6 divs.l */
    rem_res = (int32_t)(prod % den);
    u0 = (uint32_t)div_res;
    if ((uint16_t)d2 == 0u) {                                   /* 0x012DEA..0x012DEC (no capture reaches it yet, not counted) */
        u0 &= 0xFFFF0000u;
    }
    if ((uint16_t)d2 == 0x0080u) {                              /* 0x012DF4..0x012DF8 (no capture reaches it yet, not counted) */
        u0 &= 0xFFFF8000u;
    }
    u0 += 0x00900000u;                                          /* 0x012E00 */
    wr32(m, a4 + 0x3Cu, rd32(m, a4 + 0x3Cu) + u0);              /* 0x012E06 */
    u0 = (u0 >> 16) | (u0 << 16);                               /* 0x012E0A swap d0 */
    wr16(m, a4 + 0x32u, (uint16_t)u0);                          /* 0x012E0C */
    if ((uint16_t)d2 != 0u) {                                   /* 0x012E10..0x012E12 */
        int32_t sd0 = (int32_t)(((u0 >> 16) | (u0 << 16)) - 0x00900000u); /* 0x012E14..0x012E16 */
        int32_t sd1 = 0x00010000 - d3;                          /* 0x012E1E..0x012E24 */
        if (sd1 == 0) return -1;
        u0 = (uint32_t)((-sd0) / sd1);                          /* 0x012E1C, 0x012E26 divs.l d1, d0 */
        wr16(m, a4 + 0x20u, (uint16_t)u0);                      /* 0x012E2A */
    } else {                                                    /* 0x012E30 (no capture reaches it yet, not counted) */
        u0 = set_word(u0, (uint16_t)(-(int16_t)((uint16_t)u0 - 0x0090u)));
        wr16(m, a4 + 0x20u, (uint16_t)u0);
    }

    u0 = rd32(m, a4 + 0x0Cu) + rd32(m, a5 - 0x2954u);           /* 0x012E3A..0x012E3E */
    wr32(m, a4 + 0x0Cu, u0);                                    /* 0x012E42 */
    num = (int64_t)(int32_t)u0 * (int64_t)((int32_t)rd8(m, a4 + 0x16u) << 8); /* 0x012E46..0x012E4E */
    div_res = (int32_t)(num / den);                             /* 0x012E52..0x012E58 */
    rem_res = (int32_t)(num % den);
    u0 = (uint32_t)div_res;
    if ((uint16_t)d2 == 0u) {                                   /* 0x012E5C..0x012E5E (no capture reaches it yet, not counted) */
        u0 &= 0xFFFF0000u;
    }
    if ((uint16_t)d2 == 0x0080u) {                              /* 0x012E66..0x012E6A (no capture reaches it yet, not counted) */
        u0 &= 0xFFFF8000u;
    }
    wr32(m, a4 + 0x38u, rd32(m, a4 + 0x38u) + u0);              /* 0x012E72 */
    u0 = (u0 >> 16) | (u0 << 16);                               /* 0x012E76 swap d0 */
    wr16(m, a4 + 0x34u, (uint16_t)u0);                          /* 0x012E78 */
    wr16(m, a4 + 0x18u, (uint16_t)u0);                          /* 0x012E7C */
    if ((uint16_t)d2 != 0u) {                                   /* 0x012E80..0x012E82 */
        int32_t sd0 = (int32_t)((u0 >> 16) | (u0 << 16));       /* 0x012E84 swap d0 */
        int32_t sd1 = 0x00010000 - d3;                          /* 0x012E88..0x012E8E */
        if (sd1 == 0) return -1;
        u0 = (uint32_t)((-sd0) / sd1);                          /* 0x012E86, 0x012E90 divs.l d1, d0 */
        d1_out = (uint32_t)sd1;
        wr16(m, a4 + 0x22u, (uint16_t)u0);                      /* 0x012E94 */
    } else {                                                    /* 0x012E9A (no capture reaches it yet, not counted) */
        u0 = set_word(u0, (uint16_t)(-(int16_t)(uint16_t)u0));
        d1_out = (uint32_t)den;
        wr16(m, a4 + 0x22u, (uint16_t)u0);
    }

    r->d[0] = u0;
    r->d[1] = d1_out;
    r->d[4] = (uint32_t)rem_res;
    r->a[7] += 4u;                                              /* 0x012EA0 rts */
    return 0;
}

/* ROM 0x0024A4: clear (D1.w+1) longs per row for (D1_hi.w+1) rows at A0 with stride 0x100. */
static int sGl_0024A4(const f3mem_t *m, f3regs_t *r)
{
    uint16_t saved_d2 = (uint16_t)r->d[2];
    uint32_t a0 = r->a[0];
    uint32_t d1 = (r->d[1] >> 16) | (r->d[1] << 16);            /* 0x0024A8 swap d1 */
    uint16_t row = (uint16_t)(d1 >> 16);
    uint16_t d0w = (uint16_t)r->d[0];
    uint32_t a1 = a0;

    push_word(m, r, saved_d2);                                  /* 0x0024A4 move.w d2, -(a7) */
    do {
        uint16_t col = d0w;                                     /* 0x0024AA move.w d0, d1 */
        a1 = a0;                                                /* 0x0024AC lea.l (a0), a1 */
        do {
            wr32(m, a1, 0u);                                    /* 0x0024AE move.l d2, (a1)+ */
            a1 += 4u;
        } while (col-- != 0u);                                  /* 0x0024B0 dbra d1 */
        a0 += 0x0100u;                                          /* 0x0024B4 lea.l $100(a0), a0 */
    } while (row-- != 0u);                                      /* 0x0024B8..0x0024BA swap d1 ; dbra d1 */

    r->d[1] = 0xFFFFFFFFu;
    r->d[2] = set_word(0u, rd16(m, r->a[7]));                   /* 0x0024BE move.w (a7)+, d2 */
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 2u;
    r->a[7] += 4u;                                              /* 0x0024C0 rts */
    return 0;
}

/* ROM 0x01310A: check scroll tilemap threshold (A4+0x18 - A4+0x1A >= 0x40); when reached, execute tilemap script commands at *(A4+0x1C). */
static int sGl_01310A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int16_t diff = (int16_t)(rd16(m, a4 + 0x18u) - rd16(m, a4 + 0x1Au)); /* 0x01310A..0x01310E */
    uint16_t d0w;
    uint32_t a3, a2;

    if (diff < 0x40) {                                          /* 0x013112..0x013116 cmpi.w #$40 ; bge */
        r->d[0] = set_word(r->d[0], (uint16_t)diff);
        r->a[7] += 4u;                                          /* 0x013118 rts */
        return 0;
    }

    d0w = rd16(m, a4 + 4u);                                     /* 0x01311A move.w $4(a4), d0 */
    a3 = rd32(m, 0x000131D8u + (uint32_t)(int16_t)d0w * 4u) + 0x1000u; /* 0x01311E..0x013124 */
    d0w = (uint16_t)(rd16(m, a4 + 0x1Au) + 0x0040u);            /* 0x013128..0x01312C */
    wr16(m, a4 + 0x1Au, d0w);                                   /* 0x013130 */
    d0w = (uint16_t)(((d0w + 0x0140u) & 0x03F0u) >> 2);         /* 0x013134..0x01313C */
    a3 += (uint32_t)(int16_t)d0w;                               /* 0x01313E adda.w d0, a3 */
    a2 = rd32(m, a4 + 0x1Cu);                                   /* 0x013140 movea.l $1c(a4), a2 */

    for (;;) {
        uint16_t cmd = rd16(m, a2);                             /* 0x013144 move.w (a2)+, d0 */
        a2 += 2u;
        if ((int16_t)cmd < 0) {                                 /* 0x013146 bmi.b $13186 */
            uint16_t sub = cmd & 0x00FFu;                       /* 0x013186 andi.w #$ff, d0 */
            if (sub == 0u) {                                    /* 0x01318A beq.b $131a8 */
                uint32_t a0 = a3;
                int16_t dx = (int16_t)(int8_t)rd8(m, a2++);
                int16_t dy = (int16_t)(int8_t)rd8(m, a2++);
                uint32_t d1v, d0v;
                a0 += (uint32_t)(int16_t)(dx << 8);             /* 0x0131AA..0x0131B0 */
                a0 += (uint32_t)(int16_t)(dy * 4);              /* 0x0131B2..0x0131BA */
                d1v = rd8(m, a2++);                             /* 0x0131BC..0x0131BE */
                d0v = rd8(m, a2++);                             /* 0x0131C0..0x0131C2 */
                r->a[0] = a0; r->a[2] = a2; r->a[3] = a3;
                r->d[0] = d0v; r->d[1] = d1v;
                push_long(m, r, 0x000131CAu);                   /* 0x0131C4 jsr $24a4.l */
                sGl_0024A4(m, r);
                a2 = r->a[2]; a3 = r->a[3];
                if ((rd8(m, a2) & 0x40u) == 0u) continue;       /* 0x0131CA..0x0131CE */
                wr32(m, a4 + 0x1Cu, a2);                        /* 0x0131D2 */
                r->a[7] += 4u;                                  /* 0x0131D6 rts */
                return 0;
            } else if (sub == 1u) {                             /* 0x01318C..0x013190 (0x01319A no capture reaches it yet, not counted) */
                a2 = rd32(m, a2);
                if ((rd8(m, a2) & 0x40u) == 0u) continue;
                r->d[0] = set_word(r->d[0], sub);
                r->a[2] = a2; r->a[3] = a3;
                wr32(m, a4 + 0x1Cu, a2);
                r->a[7] += 4u;
                return 0;
            } else {                                            /* 0x013192 (no capture reaches it yet, not counted) */
                a2 -= 2u;
                r->d[0] = set_word(r->d[0], sub);
                r->a[2] = a2; r->a[3] = a3;
                wr32(m, a4 + 0x1Cu, a2);
                r->a[7] += 4u;
                return 0;
            }
        } else {                                                /* 0x013148..0x013184 (no capture reaches it yet, not counted) */
            uint32_t a0 = a3;
            int16_t dx = (int16_t)(int8_t)rd8(m, a2++);
            int16_t dy = (int16_t)(int8_t)rd8(m, a2++);
            uint32_t d1raw, rol, d1idx;
            uint32_t target;
            r->d[0] = (uint32_t)(cmd & 0x01FFu) << 16 | (r->d[0] >> 16);
            a0 += (uint32_t)(int16_t)(dx << 8);
            a0 += (uint32_t)(int16_t)(dy * 4);
            d1raw = rd32(m, a2);
            a2 += 4u;
            r->d[2] = d1raw & 0x0FFFFFFFu;
            r->a[1] = r->d[2];
            rol = (d1raw << 3) | (d1raw >> 29);
            d1idx = rol & 7u;
            r->d[1] = set_word(rol, (uint16_t)d1idx);
            r->a[0] = a0; r->a[2] = a2; r->a[3] = a3;
            target = rd32(m, 0x000130D4u + d1idx * 4u);
            push_long(m, r, 0x0001317Au);
            if (target == 0x00001F7Cu) {
                if (Gl_001F7C(m, r) < 0) return -1;
            } else if (target == 0x0000208Cu) {
                if (Gl_00208C(m, r) < 0) return -1;
            } else if (target == 0x00002000u) {
                if (Gl_002000(m, r) < 0) return -1;
            } else if (target == 0x00002116u) {
                if (Gl_002116(m, r) < 0) return -1;
            } else {
                return -1;
            }
            a2 = r->a[2]; a3 = r->a[3];
            if ((rd8(m, a2) & 0x40u) == 0u) continue;
            wr32(m, a4 + 0x1Cu, a2);
            r->a[7] += 4u;
            return 0;
        }
    }
}

int Gl_01912E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];

    push_long(m, r, 0x00019134u);                               /* 0x01912E jsr $12d4c.l */
    if (sGl_012D4C(m, r) < 0) return -1;
    wr16(m, a5 - 0x7F40u, (uint16_t)(rd16(m, a5 - 0x7F40u) + 8u)); /* 0x019134 */
    wr16(m, a4 + 0x32u, (uint16_t)(rd16(m, a4 + 0x32u) + 8u)); /* 0x01913A */
    push_long(m, r, 0x00019146u);                               /* 0x019140 jsr $1310a.l */
    if (sGl_01310A(m, r) < 0) return -1;
    r->a[7] += 4u;                                              /* 0x019146 rts */
    return 0;
}
