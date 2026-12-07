/* ROM 0x012D4C: Update full scroll layer state (X/Y parallax, scale, and inverse depth coefficients) */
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

int Gl_012D4C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t d5w = rd16(m, a4 + 4u);                /* 0x012D4C move.w $4(a4), d5 */
    uint16_t d0w = (uint16_t)(d5w << 2);            /* 0x012D50..0x012D54 */
    uint32_t a1 = 0x012F78u + (uint32_t)((int32_t)(int16_t)d0w * 4); /* 0x012D56 */
    uint32_t a0;
    uint32_t d7;
    int32_t d6, d3;
    uint32_t d2;
    uint8_t b;
    int32_t diff, s1, div, q, rem, d0s, d1s;
    int64_t prod;
    uint32_t d0;

    r->d[5] = (r->d[5] & 0xFFFF0000u) | d5w;

    a0 = rd32(m, a1); a1 += 4u; wr32(m, a0, rd32(m, a4 + 0x38u)); /* 0x012D5C..0x012D5E */
    a0 = rd32(m, a1); a1 += 4u; wr32(m, a0, rd32(m, a4 + 0x3Cu)); /* 0x012D62..0x012D64 */
    a0 = rd32(m, a1); a1 += 4u; wr8(m, a0, rd8(m, a4 + 0x36u));   /* 0x012D68..0x012D6A */
    a0 = rd32(m, a1); a1 += 4u; wr8(m, a0, rd8(m, a4 + 0x37u));   /* 0x012D6E..0x012D70 */
    r->a[0] = a0;
    r->a[1] = a1;

    d7 = rd16(m, a4 + 0x14u);                       /* 0x012D74..0x012D76 */
    d6 = ((int32_t)rd32(m, a4 + 0x10u)) >> 8;       /* 0x012D7A..0x012D7E */
    d6 = (int32_t)(int16_t)((uint16_t)d6 + 0x100u); /* 0x012D80..0x012D84 */
    wr16(m, a4 + 0x28u, (uint16_t)d6);              /* 0x012D86 */

    d7 = (uint32_t)(-(int32_t)d7 + 0x10000);        /* 0x012D8A..0x012D8C */
    d3 = (int32_t)((uint32_t)((int64_t)d6 * (int32_t)d7)); /* 0x012D92..0x012D94 */
    d3 = (-d3) >> 8;                                /* 0x012D98..0x012D9A */
    d3 += 0x10000;                                  /* 0x012D9C */
    if (d3 < 0) {                                   /* 0x012DA2 bpl */
        d3 = 0;                                     /* 0x012DA4 */
    }

    d2 = (uint32_t)(d3 >> 8);                       /* 0x012DA6..0x012DA8 */
    d2 = (d2 & 0xFFFF0000u) | (d2 & 0x00FFu);       /* 0x012DAA andi.w #$ff, d2 */
    wr8(m, a4 + 0x36u, (uint8_t)d2);                /* 0x012DAE */
    b = (uint8_t)d2;
    b = (uint8_t)(-(int8_t)(b >> 1) + (int8_t)0x80); /* 0x012DB2..0x012DB8 */
    wr8(m, a4 + 0x37u, b);                          /* 0x012DBC */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    r->d[2] = d2;
    r->d[3] = (uint32_t)d3;
    r->d[6] = (uint32_t)d6;
    r->d[7] = d7;

    push_long(m, r, 0x012DC4u);                     /* 0x012DC0 jsr $12fcc */
    sub_012FCC(m, r);
    wr32(m, a4 + 0x38u, r->d[0]);                   /* 0x012DC4 */
    wr32(m, a4 + 0x3Cu, r->d[1]);                   /* 0x012DC8 */

    diff = (int32_t)rd32(m, a5 - 0x2968u) - (int32_t)rd32(m, a4 + 8u); /* 0x012DCC..0x012DD0 */
    s1 = (int32_t)((uint32_t)rd8(m, a4 + 0x16u) << 8); /* 0x012DD4..0x012DDA */
    prod = (int64_t)diff * (int64_t)s1;             /* 0x012DDC muls.l d1, d4:d0 */
    div = (int32_t)rd8(m, a4 + 0x17u);              /* 0x012DE0..0x012DE2 */
    q = (int32_t)(prod / (int64_t)div);             /* 0x012DE6 divs.l d1, d4:d0 */
    rem = (int32_t)(prod % (int64_t)div);
    r->d[1] = (uint32_t)div;
    r->d[4] = (uint32_t)rem;

    d0 = (uint32_t)q;
    if ((uint16_t)d2 == 0u) {                       /* 0x012DEA..0x012DEC */
        d0 &= 0xFFFF0000u;                          /* 0x012DEE */
    }
    if ((uint16_t)d2 == 0x80u) {                    /* 0x012DF4..0x012DF8 */
        d0 &= 0xFFFF8000u;                          /* 0x012DFA */
    }
    d0 += 0x00900000u;                              /* 0x012E00 */
    wr32(m, a4 + 0x3Cu, rd32(m, a4 + 0x3Cu) + d0);  /* 0x012E06 */
    d0 = (d0 >> 16) | (d0 << 16);                   /* 0x012E0A swap d0 */
    wr16(m, a4 + 0x32u, (uint16_t)d0);              /* 0x012E0C */

    if ((uint16_t)d2 != 0u) {                       /* 0x012E10..0x012E12 */
        d0 = (d0 >> 16) | (d0 << 16);               /* 0x012E14 swap d0 */
        d0s = -(int32_t)(d0 - 0x00900000u);         /* 0x012E16..0x012E1C */
        d1s = 0x10000 - d3;                         /* 0x012E1E..0x012E24 */
        d0 = (uint32_t)(d0s / d1s);                 /* 0x012E26 divs.l d1, d0 */
        r->d[1] = (uint32_t)d1s;
        wr16(m, a4 + 0x20u, (uint16_t)d0);          /* 0x012E2A */
    } else {
        uint16_t w = (uint16_t)(-(int16_t)((uint16_t)d0 - 0x90u)); /* 0x012E30..0x012E34 */
        d0 = (d0 & 0xFFFF0000u) | w;
        wr16(m, a4 + 0x20u, w);                     /* 0x012E36 */
    }

    d0s = (int32_t)(rd32(m, a4 + 0x0Cu) + rd32(m, a5 - 0x2954u)); /* 0x012E3A..0x012E3E */
    wr32(m, a4 + 0x0Cu, (uint32_t)d0s);             /* 0x012E42 */
    s1 = (int32_t)((uint32_t)rd8(m, a4 + 0x16u) << 8); /* 0x012E46..0x012E4C */
    prod = (int64_t)d0s * (int64_t)s1;              /* 0x012E4E muls.l d1, d4:d0 */
    div = (int32_t)rd8(m, a4 + 0x17u);              /* 0x012E52..0x012E54 */
    q = (int32_t)(prod / (int64_t)div);             /* 0x012E58 divs.l d1, d4:d0 */
    rem = (int32_t)(prod % (int64_t)div);
    r->d[1] = (uint32_t)div;
    r->d[4] = (uint32_t)rem;

    d0 = (uint32_t)q;
    if ((uint16_t)d2 == 0u) {                       /* 0x012E5C..0x012E5E */
        d0 &= 0xFFFF0000u;                          /* 0x012E60 */
    }
    if ((uint16_t)d2 == 0x80u) {                    /* 0x012E66..0x012E6A */
        d0 &= 0xFFFF8000u;                          /* 0x012E6C */
    }
    wr32(m, a4 + 0x38u, rd32(m, a4 + 0x38u) + d0);  /* 0x012E72 */
    d0 = (d0 >> 16) | (d0 << 16);                   /* 0x012E76 swap d0 */
    wr16(m, a4 + 0x34u, (uint16_t)d0);              /* 0x012E78 */
    wr16(m, a4 + 0x18u, (uint16_t)d0);              /* 0x012E7C */

    if ((uint16_t)d2 != 0u) {                       /* 0x012E80..0x012E82 */
        d0 = (d0 >> 16) | (d0 << 16);               /* 0x012E84 swap d0 */
        d0s = -(int32_t)d0;                         /* 0x012E86 neg.l d0 */
        d1s = 0x10000 - d3;                         /* 0x012E88..0x012E8E */
        d0 = (uint32_t)(d0s / d1s);                 /* 0x012E90 divs.l d1, d0 */
        r->d[1] = (uint32_t)d1s;
        wr16(m, a4 + 0x22u, (uint16_t)d0);          /* 0x012E94 */
    } else {
        uint16_t w = (uint16_t)(-(int16_t)(uint16_t)d0); /* 0x012E9A neg.w d0 */
        d0 = (d0 & 0xFFFF0000u) | w;
        wr16(m, a4 + 0x22u, w);                     /* 0x012E9C */
    }

    r->d[0] = d0;
    r->a[7] = sp + 4u;                              /* 0x012EA0 rts */
    return 0;
}
