/* ROM 0x014056: Update stage-3 ground/terrain scroll layer via 0x012B24 and step tilemap stream via 0x01310A */
#include "gl_auto.h"

/* ROM 0x0024A4: Clear (D0+1)x(D1+1) tilemap longs at A0 with stride 0x100 */
static int sub_0024A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint32_t d1 = r->d[1];
    uint16_t d0w = (uint16_t)r->d[0];

    push_word(m, r, (uint16_t)r->d[2]);             /* 0x0024A4 move.w d2, -(a7) */
    for (;;) {
        uint16_t cnt;

        d1 = (d1 >> 16) | (d1 << 16);               /* 0x0024A8 swap d1 */
        d1 = (d1 & 0xFFFF0000u) | d0w;              /* 0x0024AA move.w d0, d1 */
        a1 = a0;                                    /* 0x0024AC lea (a0), a1 */
        cnt = (uint16_t)d1;
        for (;;) {
            wr32(m, a1, 0u);                        /* 0x0024AE move.l d2, (a1)+ */
            a1 += 4u;
            cnt = (uint16_t)(cnt - 1u);             /* 0x0024B0 dbra d1, $24ae */
            if (cnt == 0xFFFFu) {
                break;
            }
        }
        d1 = (d1 & 0xFFFF0000u) | 0xFFFFu;
        a0 += 0x100u;                               /* 0x0024B4 lea $100(a0), a0 */
        d1 = (d1 >> 16) | (d1 << 16);               /* 0x0024B8 swap d1 */
        cnt = (uint16_t)((uint16_t)d1 - 1u);        /* 0x0024BA dbra d1, $24a8 */
        d1 = (d1 & 0xFFFF0000u) | cnt;
        if (cnt == 0xFFFFu) {
            break;
        }
    }

    r->d[1] = d1;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, r->a[7]); /* 0x0024BE move.w (a7)+, d2 */
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] = sp + 4u;                              /* 0x0024C0 rts */
    return 0;
}

/* ROM 0x01311A: Execute scroll layer tilemap stream commands from (A4+0x1C) into tilemap RAM */
static int sub_01311A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint16_t w4 = rd16(m, a4 + 4u);                 /* 0x01311A */
    uint32_t a3 = rd32(m, 0x0131D8u + (uint32_t)((int32_t)(int16_t)w4 * 4)) + 0x1000u; /* 0x01311E..0x013124 */
    uint16_t w1a = (uint16_t)(rd16(m, a4 + 0x1Au) + 0x40u); /* 0x013128..0x01312C */
    uint32_t a2;
    uint32_t d0 = (r->d[0] & 0xFFFF0000u) | w1a;

    wr16(m, a4 + 0x1Au, w1a);                       /* 0x013130 */
    w1a = (uint16_t)((w1a + 0x140u) & 0x03F0u);     /* 0x013134..0x013138 */
    w1a >>= 2;                                      /* 0x01313C */
    d0 = (d0 & 0xFFFF0000u) | w1a;
    a3 = (uint32_t)((int32_t)a3 + (int32_t)(int16_t)w1a); /* 0x01313E adda.w d0, a3 */
    a2 = rd32(m, a4 + 0x1Cu);                       /* 0x013140 */

    for (;;) {
        uint16_t cmd = rd16(m, a2);                 /* 0x013144 move.w (a2)+, d0 */
        a2 += 2u;
        d0 = (d0 & 0xFFFF0000u) | cmd;
        if ((cmd & 0x8000u) == 0u) {                /* 0x013146 bmi $13186 */
            uint32_t a0 = a3;
            int16_t dy = (int16_t)(int8_t)rd8(m, a2++); /* 0x013150..0x013152 */
            int32_t dy_l = (int32_t)dy << 8;        /* 0x013154 asl.l #8, d1 */
            int16_t dx;
            uint32_t l, d2, rot_l;
            uint16_t idx;

            d0 = (d0 & 0xFFFF0000u) | (cmd & 0x01FFu); /* 0x013148 */
            d0 = (d0 >> 16) | (d0 << 16);           /* 0x01314C swap d0 */
            a0 = (uint32_t)((int32_t)a0 + (int32_t)(int16_t)(uint16_t)dy_l); /* 0x013156 */
            dx = (int16_t)((int8_t)rd8(m, a2++) * 4); /* 0x013158..0x01315E */
            a0 = (uint32_t)((int32_t)a0 + dx);      /* 0x013160 */

            l = rd32(m, a2);                        /* 0x013162 move.l (a2)+, d1 */
            a2 += 4u;
            d2 = l & 0x0FFFFFFFu;                   /* 0x013164..0x013166 */
            rot_l = (l << 3) | (l >> 29);           /* 0x01316E rol.l #3, d1 */
            idx = (uint16_t)(rot_l & 7u);           /* 0x013170 andi.w #7, d1 */

            r->d[0] = d0;
            r->d[1] = (rot_l & 0xFFFF0000u) | idx;
            r->d[2] = d2;
            r->a[0] = a0;
            r->a[1] = d2;
            r->a[2] = a2;
            r->a[3] = a3;

            switch (idx) {                          /* 0x013174 jsr ([$230d4, pc, d1.w*4]) */
            case 0u:
                push_long(m, r, 0x01317Au);
                Gl_001F7C(m, r);
                break;
            default:
                /* 0x013174 (no capture reaches other jump-table indices yet, not counted) */
                return -1;
            }
            d0 = r->d[0];
            if ((rd8(m, a2) & 0x40u) != 0u) {       /* 0x01317A btst #6, (a2) */
                break;
            }
        } else {
            uint8_t op = (uint8_t)(cmd & 0x00FFu);  /* 0x013186 andi.w #$ff, d0 */
            d0 = (d0 & 0xFFFF0000u) | op;
            if (op == 0u) {                         /* 0x01318A beq $131a8 */
                uint32_t a0 = a3;
                int16_t dy = (int16_t)(int8_t)rd8(m, a2++); /* 0x0131AA..0x0131AC */
                int32_t dy_l = (int32_t)dy << 8;    /* 0x0131AE */
                int16_t dx;

                a0 = (uint32_t)((int32_t)a0 + (int32_t)(int16_t)(uint16_t)dy_l); /* 0x0131B0 */
                dx = (int16_t)((int8_t)rd8(m, a2++) * 4); /* 0x0131B2..0x0131B8 */
                a0 = (uint32_t)((int32_t)a0 + dx);  /* 0x0131BA */
                r->d[1] = rd8(m, a2++);             /* 0x0131BC..0x0131BE */
                r->d[0] = rd8(m, a2++);             /* 0x0131C0..0x0131C2 */
                r->a[0] = a0;
                r->a[2] = a2;
                r->a[3] = a3;
                push_long(m, r, 0x0131CAu);         /* 0x0131C4 jsr $24a4.l */
                sub_0024A4(m, r);
                d0 = r->d[0];
                if ((rd8(m, a2) & 0x40u) != 0u) {   /* 0x0131CA btst #6, (a2) */
                    break;
                }
            } else {
                /* 0x01318C..0x0131A6 (no capture reaches it yet, not counted) */
                return -1;
            }
        }
    }

    wr32(m, a4 + 0x1Cu, a2);                        /* 0x013180 / 0x0131D2 */
    r->d[0] = d0;
    r->a[2] = a2;
    r->a[3] = a3;
    r->a[7] = sp + 4u;                              /* 0x013184 / 0x0131D6 rts */
    return 0;
}

/* ROM 0x01310A: Advance tilemap stream if X progress (A4+0x18 - A4+0x1A) >= 0x40 */
static int sub_01310A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    int16_t diff = (int16_t)(rd16(m, a4 + 0x18u) - rd16(m, a4 + 0x1Au)); /* 0x01310A..0x01310E */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)diff;
    if (diff >= 0x40) {                             /* 0x013112..0x013116 cmpi.w #$40, d0 ; bge */
        return sub_01311A(m, r);
    }
    r->a[7] = sp + 4u;                              /* 0x013118 rts */
    return 0;
}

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

    a0 = rd32(m, a1); a1 += 4u; wr32(m, a0, rd32(m, a4 + 0x38u)); /* 0x012B34..0x012B36 */
    a0 = rd32(m, a1); a1 += 4u; wr32(m, a0, rd32(m, a4 + 0x3Cu)); /* 0x012B3A..0x012B3C */
    a0 = rd32(m, a1); a1 += 4u; wr8(m, a0, rd8(m, a4 + 0x36u));   /* 0x012B40..0x012B42 */
    a0 = rd32(m, a1); a1 += 4u; wr8(m, a0, rd8(m, a4 + 0x37u));   /* 0x012B46..0x012B48 */
    r->a[0] = a0;
    r->a[1] = a1;

    d7 = rd16(m, a4 + 0x14u);                       /* 0x012B4C..0x012B4E */
    d6 = ((int32_t)rd32(m, a4 + 0x10u)) >> 8;       /* 0x012B52..0x012B56 */
    d6 = (int32_t)(int16_t)((uint16_t)d6 + 0x100u); /* 0x012B58..0x012B5C */
    wr16(m, a4 + 0x28u, (uint16_t)d6);              /* 0x012B5E */

    d7 = (uint32_t)(-(int32_t)d7 + 0x10000);        /* 0x012B62..0x012B64 */
    d3 = (int32_t)((uint32_t)((int64_t)d6 * (int32_t)d7)); /* 0x012B6A..0x012B6C */
    d3 = (-d3) >> 8;                                /* 0x012B70..0x012B72 */
    d3 += 0x10000;                                  /* 0x012B74 */
    if (d3 < 0) {                                   /* 0x012B7A bpl */
        d3 = 0;                                     /* 0x012B7C */
    }

    d2 = (uint32_t)(d3 >> 8);                       /* 0x012B7E..0x012B80 */
    d2 = (d2 & 0xFFFF0000u) | (d2 & 0x00FFu);       /* 0x012B82 andi.w #$ff, d2 */
    wr8(m, a4 + 0x36u, (uint8_t)d2);                /* 0x012B86 */
    b = (uint8_t)d2;
    b = (uint8_t)(-(int8_t)(b >> 1) + (int8_t)0x80); /* 0x012B8A..0x012B90 */
    wr8(m, a4 + 0x37u, b);                          /* 0x012B94 */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    r->d[2] = d2;
    r->d[3] = (uint32_t)d3;
    r->d[6] = (uint32_t)d6;
    r->d[7] = d7;

    push_long(m, r, 0x012B9Cu);                     /* 0x012B98 jsr $12fcc */
    sub_012FCC(m, r);
    wr32(m, a4 + 0x38u, r->d[0]);                   /* 0x012B9C */
    wr32(m, a4 + 0x3Cu, r->d[1]);                   /* 0x012BA0 */

    diff = (int32_t)rd32(m, a5 - 0x2968u) - (int32_t)rd32(m, a4 + 8u); /* 0x012BA4..0x012BA8 */
    s1 = (int32_t)((uint32_t)rd8(m, a4 + 0x16u) << 8); /* 0x012BAC..0x012BB2 */
    prod = (int64_t)diff * (int64_t)s1;             /* 0x012BB4 muls.l d1, d4:d0 */
    div = (int32_t)rd8(m, a4 + 0x17u);              /* 0x012BB8..0x012BBA */
    q = (int32_t)(prod / (int64_t)div);             /* 0x012BBE divs.l d1, d4:d0 */
    rem = (int32_t)(prod % (int64_t)div);
    d0 = (uint32_t)q + 0x00900000u;                 /* 0x012BC2 */
    wr32(m, a4 + 0x3Cu, rd32(m, a4 + 0x3Cu) + d0);  /* 0x012BC8 */
    d0 = (d0 >> 16) | (d0 << 16);                   /* 0x012BCC swap d0 */
    wr16(m, a4 + 0x32u, (uint16_t)d0);              /* 0x012BCE */

    d0s = (int32_t)(rd32(m, a4 + 0x0Cu) + rd32(m, a5 - 0x2954u)); /* 0x012BD2..0x012BD6 */
    wr32(m, a4 + 0x0Cu, (uint32_t)d0s);             /* 0x012BDA */
    s1 = (int32_t)((uint32_t)rd8(m, a4 + 0x16u) << 8); /* 0x012BDE..0x012BE4 */
    prod = (int64_t)d0s * (int64_t)s1;              /* 0x012BE6 muls.l d1, d4:d0 */
    div = (int32_t)rd8(m, a4 + 0x17u);              /* 0x012BEA..0x012BEC */
    q = (int32_t)(prod / (int64_t)div);             /* 0x012BF0 divs.l d1, d4:d0 */
    rem = (int32_t)(prod % (int64_t)div);
    r->d[1] = (uint32_t)div;
    r->d[4] = (uint32_t)rem;

    wr32(m, a4 + 0x38u, rd32(m, a4 + 0x38u) + (uint32_t)q); /* 0x012BF4 */
    d0 = ((uint32_t)q >> 16) | ((uint32_t)q << 16); /* 0x012BF8 swap d0 */
    r->d[0] = d0;
    wr16(m, a4 + 0x34u, (uint16_t)d0);              /* 0x012BFA */
    wr16(m, a4 + 0x18u, (uint16_t)d0);              /* 0x012BFE */
    r->a[7] = sp + 4u;                              /* 0x012C02 rts */
    return 0;
}

int Gl_014056(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    int rc;

    if (rd16(m, rd32(m, a4 + 0x1Cu)) == 0x8002u) {  /* 0x014056..0x01405E */
        /* 0x0141E4 (no capture reaches it yet, not counted) */
        return -1;
    }

    push_long(m, r, 0x014066u);                     /* 0x014062 jsr $12b24 */
    sub_012B24(m, r);

    wr16(m, a5 - 0x7F48u, (uint16_t)(rd16(m, a5 - 0x7F48u) + 8u)); /* 0x014066 */

    push_long(m, r, 0x01406Eu);                     /* 0x01406A jsr $1310a */
    rc = sub_01310A(m, r);
    if (rc < 0) {
        return rc;
    }

    r->a[7] = sp + 4u;                              /* 0x01406E rts */
    return 0;
}
