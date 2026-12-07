/* ROM 0x0196AC: update layer via 0x012C04, snapshot A4+0x38 to *(A5-0x7F3C), advance A4+0x38 by (*(A5-0x2954)<<16)/0x180, advance *(A5-0x7F40) by 8, run 0x01310A, and handle script branch/transition. */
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

/* ROM 0x012C04: commit previous layer regs via 0x012F78[A4+4], compute scale/scroll Y/A4+0x3C and A4+0x32 (leaving X scroll A4+0x38 to caller). */
static int sGl_012C04(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t d5w = rd16(m, a4 + 4u);                            /* 0x012C04 move.w $4(a4), d5 */
    uint16_t idx = (uint16_t)(d5w * 4u);                        /* 0x012C08..0x012C0C */
    uint32_t a1 = 0x00012F78u + (uint32_t)(int16_t)idx * 4u;    /* 0x012C0E lea.l $368(pc, d0.w * 4), a1 */
    uint32_t a0;
    int32_t d7, d6, d3, d2;
    uint8_t d0b;
    int64_t prod;
    int32_t div_res, rem_res, den;
    uint32_t u0;

    a0 = rd32(m, a1); a1 += 4u; wr32(m, a0, rd32(m, a4 + 0x38u)); /* 0x012C14..0x012C16 */
    a0 = rd32(m, a1); a1 += 4u; wr32(m, a0, rd32(m, a4 + 0x3Cu)); /* 0x012C1A..0x012C1C */
    a0 = rd32(m, a1); a1 += 4u; wr8(m, a0, rd8(m, a4 + 0x36u));   /* 0x012C20..0x012C22 */
    a0 = rd32(m, a1); a1 += 4u; wr8(m, a0, rd8(m, a4 + 0x37u));   /* 0x012C26..0x012C28 */

    d7 = (int32_t)rd16(m, a4 + 0x14u);                          /* 0x012C2C..0x012C2E */
    d6 = (int32_t)rd32(m, a4 + 0x10u) >> 8;                     /* 0x012C32..0x012C36 */
    d6 = (int32_t)(int16_t)((uint16_t)d6 + 0x0100u);            /* 0x012C38..0x012C3C */
    wr16(m, a4 + 0x28u, (uint16_t)d6);                          /* 0x012C3E */

    d7 = -d7 + 0x00010000;                                      /* 0x012C42..0x012C44 */
    d3 = d7 * d6;                                               /* 0x012C4A..0x012C4C */
    d3 = ((-d3) >> 8) + 0x00010000;                             /* 0x012C50..0x012C54 */
    if (d3 < 0) {                                               /* 0x012C5A bpl */
        d3 = 0;                                                 /* 0x012C5C (no capture reaches it yet, not counted) */
    }
    d2 = (d3 >> 8) & 0x000000FF;                                /* 0x012C5E..0x012C62 */
    d0b = (uint8_t)((uint8_t)(-(int8_t)((uint8_t)d2 >> 1)) + 0x80u); /* 0x012C66..0x012C6C */
    wr8(m, a4 + 0x37u, d0b);                                    /* 0x012C70 */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    r->d[2] = (uint32_t)d2;
    r->d[3] = (uint32_t)d3;
    r->d[5] = set_word(r->d[5], d5w);
    r->d[6] = (uint32_t)d6;
    r->d[7] = (uint32_t)d7;
    r->a[0] = a0;
    r->a[1] = a1;

    push_long(m, r, 0x00012C78u);                               /* 0x012C74 jsr $12fcc(pc) */
    sGl_012FCC(m, r);
    wr32(m, a4 + 0x3Cu, r->d[1]);                               /* 0x012C78 */

    u0 = rd32(m, a5 - 0x2968u) - rd32(m, a4 + 8u);              /* 0x012C7C..0x012C80 */
    prod = (int64_t)(int32_t)u0 * (int64_t)((int32_t)rd8(m, a4 + 0x16u) << 8); /* 0x012C84..0x012C8C */
    den = (int32_t)rd8(m, a4 + 0x17u);                          /* 0x012C90..0x012C92 */
    if (den == 0) {
        return -1;
    }
    div_res = (int32_t)(prod / den);                            /* 0x012C96 divs.l */
    rem_res = (int32_t)(prod % den);
    u0 = (uint32_t)div_res + 0x00900000u;                       /* 0x012C9A */
    wr32(m, a4 + 0x3Cu, rd32(m, a4 + 0x3Cu) + u0);              /* 0x012CA0 */
    u0 = (u0 >> 16) | (u0 << 16);                               /* 0x012CA4 swap d0 */
    wr16(m, a4 + 0x32u, (uint16_t)u0);                          /* 0x012CA6 */

    r->d[0] = u0;
    r->d[1] = (uint32_t)den;
    r->d[4] = (uint32_t)rem_res;
    r->a[7] += 4u;                                              /* 0x012CAA rts */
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
    r->d[2] = set_word(r->d[2], rd16(m, r->a[7]));                   /* 0x0024BE move.w (a7)+, d2 */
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
            } else if (sub == 1u) {                             /* 0x01318C..0x013190 */
                a2 = rd32(m, a2);                               /* 0x01319A movea.l (a2)+, a2 */
                if ((rd8(m, a2) & 0x40u) == 0u) continue;       /* 0x01319C..0x0131A0 */
                r->d[0] = set_word(r->d[0], sub);
                r->a[2] = a2; r->a[3] = a3;
                wr32(m, a4 + 0x1Cu, a2);                        /* 0x0131A2 */
                r->a[7] += 4u;                                  /* 0x0131A6 rts */
                return 0;
            } else {                                            /* 0x013192 */
                a2 -= 2u;
                r->d[0] = set_word(r->d[0], sub);
                r->a[2] = a2; r->a[3] = a3;
                wr32(m, a4 + 0x1Cu, a2);                        /* 0x013194 */
                r->a[7] += 4u;                                  /* 0x013198 rts */
                return 0;
            }
        } else {
            uint32_t a0 = a3;
            int16_t dx = (int16_t)(int8_t)rd8(m, a2++);
            int16_t dy = (int16_t)(int8_t)rd8(m, a2++);
            uint32_t d1raw, rol, d1idx;
            uint32_t target;
            r->d[0] = (uint32_t)(cmd & 0x01FFu) << 16 | (r->d[0] >> 16); /* 0x013148..0x01314C */
            a0 += (uint32_t)(int16_t)(dx << 8);                 /* 0x013150..0x013156 */
            a0 += (uint32_t)(int16_t)(dy * 4);                  /* 0x013158..0x013160 */
            d1raw = rd32(m, a2);                                /* 0x013162 move.l (a2)+, d1 */
            a2 += 4u;
            r->d[2] = d1raw & 0x0FFFFFFFu;                      /* 0x013164..0x013166 */
            r->a[1] = r->d[2];                                  /* 0x01316C movea.l d2, a1 */
            rol = (d1raw << 3) | (d1raw >> 29);                 /* 0x01316E rol.l #$3, d1 */
            d1idx = rol & 7u;                                   /* 0x013170 andi.w #$7, d1 */
            r->d[1] = set_word(rol, (uint16_t)d1idx);
            r->a[0] = a0; r->a[2] = a2; r->a[3] = a3;
            target = rd32(m, 0x000130D4u + d1idx * 4u);
            push_long(m, r, 0x0001317Au);                       /* 0x013174 jsr ([$130d4, d1.w * 4]) */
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
            if ((rd8(m, a2) & 0x40u) == 0u) continue;           /* 0x01317A..0x01317E */
            wr32(m, a4 + 0x1Cu, a2);                            /* 0x013180 move.l a2, $1c(a4) */
            r->a[7] += 4u;                                      /* 0x013184 rts */
            return 0;
        }
    }
}

int Gl_0196AC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    int32_t d0;
    uint16_t d0w;
    uint32_t ptr;

    push_long(m, r, 0x000196B2u);                               /* 0x0196AC jsr $12c04.l */
    if (sGl_012C04(m, r) < 0) return -1;

    wr32(m, a5 - 0x7F3Cu, rd32(m, a4 + 0x38u));                 /* 0x0196B2 */
    d0 = (int32_t)(rd32(m, a5 - 0x2954u) << 16);                /* 0x0196B8..0x0196BE swap ; clr.w */
    d0 /= 0x0180;                                               /* 0x0196C0 divs.l #$180, d0 */
    wr32(m, a4 + 0x38u, rd32(m, a4 + 0x38u) + (uint32_t)d0);    /* 0x0196C8 */
    d0w = rd16(m, a4 + 0x38u);                                  /* 0x0196CC move.w $38(a4), d0 */
    r->d[0] = set_word((uint32_t)d0, d0w);
    wr16(m, a4 + 0x34u, d0w);                                   /* 0x0196D0 */
    wr16(m, a4 + 0x18u, d0w);                                   /* 0x0196D4 */
    wr16(m, a5 - 0x7F40u, (uint16_t)(rd16(m, a5 - 0x7F40u) + 8u)); /* 0x0196D8 */

    push_long(m, r, 0x000196E4u);                               /* 0x0196DE jsr $1310a.l */
    if (sGl_01310A(m, r) < 0) return -1;

    ptr = rd32(m, a4 + 0x1Cu);                                  /* 0x0196E4 */
    if (rd32(m, ptr + 4u) == 0x000D49A8u) {                     /* 0x0196E4..0x0196F0 (no capture reaches it yet, not counted) */
        if ((int16_t)rd16(m, a5 - 0x5CE2u) < 0) {               /* 0x0196F2..0x0196F6 */
            wr32(m, a4 + 0x1Cu, 0x000197E2u);                   /* 0x0196F8 */
        } else {
            wr32(m, a4 + 0x1Cu, 0x000197B2u);                   /* 0x019702 */
        }
    }

    if (rd32(m, a4 + 0x1Cu) == 0x000198A8u) {                   /* 0x01970A..0x019712 (no capture reaches it yet, not counted) */
        push_long(m, r, 0x00019730u);                           /* 0x019716 */
        push_word(m, r, 1u);                                    /* 0x01971C */
        push_long(m, r, 0x00019726u);                           /* 0x019720 jsr $16aa.l */
        if (Gl_0016AA(m, r) < 0) return -1;
        r->a[7] += 6u;                                          /* 0x019726 */
        wr32(m, a4, 0x0001972Eu);                               /* 0x019728 */
    }

    r->a[7] += 4u;                                              /* 0x019714 / 0x01972E rts */
    return 0;
}
