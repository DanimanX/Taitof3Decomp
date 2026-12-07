/* ROM 0x014630: Update scroll layer via 0x012C04 and adjust X scroll by (A5-0x2954) * 65536 / 0xA00 */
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

/* ROM 0x012C04: Update scroll layer state (vertical parallax + scale) and push previous coordinates to hardware registers */
static int sub_012C04(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t d5w = rd16(m, a4 + 4u);                /* 0x012C04 move.w $4(a4), d5 */
    uint16_t d0w = (uint16_t)(d5w << 2);            /* 0x012C08..0x012C0C */
    uint32_t a1 = 0x012F78u + (uint32_t)((int32_t)(int16_t)d0w * 4); /* 0x012C0E */
    uint32_t a0;
    uint32_t d7;
    int32_t d6, d3;
    uint32_t d2;
    uint8_t b;
    int32_t diff, s1, div, q, rem;
    int64_t prod;
    uint32_t res;

    r->d[5] = (r->d[5] & 0xFFFF0000u) | d5w;

    a0 = rd32(m, a1); a1 += 4u; wr32(m, a0, rd32(m, a4 + 0x38u)); /* 0x012C14..0x012C16 */
    a0 = rd32(m, a1); a1 += 4u; wr32(m, a0, rd32(m, a4 + 0x3Cu)); /* 0x012C1A..0x012C1C */
    a0 = rd32(m, a1); a1 += 4u; wr8(m, a0, rd8(m, a4 + 0x36u));   /* 0x012C20..0x012C22 */
    a0 = rd32(m, a1); a1 += 4u; wr8(m, a0, rd8(m, a4 + 0x37u));   /* 0x012C26..0x012C28 */
    r->a[0] = a0;
    r->a[1] = a1;

    d7 = rd16(m, a4 + 0x14u);                       /* 0x012C2C..0x012C2E */
    d6 = ((int32_t)rd32(m, a4 + 0x10u)) >> 8;       /* 0x012C32..0x012C36 asr.l #8, d6 */
    d6 = (int32_t)(int16_t)((uint16_t)d6 + 0x100u); /* 0x012C38..0x012C3C addi.w #$100 ; ext.l */
    wr16(m, a4 + 0x28u, (uint16_t)d6);              /* 0x012C3E */

    d7 = (uint32_t)(-(int32_t)d7 + 0x10000);        /* 0x012C42..0x012C44 */
    d3 = (int32_t)((uint32_t)((int64_t)d6 * (int32_t)d7)); /* 0x012C4A..0x012C4C muls.l d6, d3 */
    d3 = (-d3) >> 8;                                /* 0x012C50..0x012C52 */
    d3 += 0x10000;                                  /* 0x012C54 */
    if (d3 < 0) {                                   /* 0x012C5A bpl */
        d3 = 0;                                     /* 0x012C5C */
    }

    d2 = (uint32_t)(d3 >> 8);                       /* 0x012C5E..0x012C60 */
    d2 = (d2 & 0xFFFF0000u) | (d2 & 0x00FFu);       /* 0x012C62 andi.w #$ff, d2 */
    b = (uint8_t)d2;
    b = (uint8_t)(-(int8_t)(b >> 1) + (int8_t)0x80); /* 0x012C66..0x012C6C */
    wr8(m, a4 + 0x37u, b);                          /* 0x012C70 */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    r->d[2] = d2;
    r->d[3] = (uint32_t)d3;
    r->d[6] = (uint32_t)d6;
    r->d[7] = d7;

    push_long(m, r, 0x012C78u);                     /* 0x012C74 jsr $12fcc */
    sub_012FCC(m, r);
    wr32(m, a4 + 0x3Cu, r->d[1]);                   /* 0x012C78 */

    diff = (int32_t)rd32(m, a5 - 0x2968u) - (int32_t)rd32(m, a4 + 8u); /* 0x012C7C..0x012C80 */
    s1 = (int32_t)((uint32_t)rd8(m, a4 + 0x16u) << 8); /* 0x012C84..0x012C8A */
    prod = (int64_t)diff * (int64_t)s1;             /* 0x012C8C muls.l d1, d4:d0 */
    div = (int32_t)rd8(m, a4 + 0x17u);              /* 0x012C90..0x012C92 */
    q = (int32_t)(prod / (int64_t)div);             /* 0x012C96 divs.l d1, d4:d0 */
    rem = (int32_t)(prod % (int64_t)div);
    r->d[1] = (uint32_t)div;
    r->d[4] = (uint32_t)rem;

    res = (uint32_t)q + 0x00900000u;                /* 0x012C9A */
    wr32(m, a4 + 0x3Cu, rd32(m, a4 + 0x3Cu) + res); /* 0x012CA0 */
    res = (res >> 16) | (res << 16);                /* 0x012CA4 swap d0 */
    r->d[0] = res;
    wr16(m, a4 + 0x32u, (uint16_t)res);             /* 0x012CA6 */
    r->a[7] = sp + 4u;                              /* 0x012CAA rts */
    return 0;
}

int Gl_014630(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0;

    push_long(m, r, 0x014634u);                     /* 0x014630 jsr $12c04 */
    sub_012C04(m, r);

    d0 = rd32(m, a5 - 0x2954u);                     /* 0x014634 */
    d0 = (d0 >> 16) | (d0 << 16);                   /* 0x014638 swap d0 */
    d0 &= 0xFFFF0000u;                              /* 0x01463A clr.w d0 */
    d0 = (uint32_t)((int32_t)d0 / 0x0A00);          /* 0x01463C divs.l #$a00, d0 */
    wr32(m, a4 + 0x38u, rd32(m, a4 + 0x38u) + d0);  /* 0x014644 */
    r->d[0] = d0;
    r->a[7] = sp + 4u;                              /* 0x014648 rts */
    return 0;
}
