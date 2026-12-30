/* ROM 0x0B21A2: in 2P mode (0x41F772==2, 0x41F76C!=1), spawn homing projectile slot 0x3A at *0x41F768 from A1. */
#include "pb_auto.h"

/* ROM 0x0B4F60: compute signed 7-bit step velocities (D1.b=vx, D2.b=vy) from (D1,D2) toward (D3,D4) over D0.w steps. */
static int sub_0B4F60(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t d3 = r->d[3];
    uint16_t d4w = (uint16_t)r->d[4];
    uint16_t d1w = (uint16_t)d1;
    uint16_t d2w = (uint16_t)d2;
    uint16_t d3w = (uint16_t)d3;
    uint16_t dx;
    uint16_t dy;

    if (d3w < d1w) {                                /* 0x0B4F60..0x0B4F62 cmp.w d1, d3 ; bcc.b $b4f76 */
        d1w = (uint16_t)(d1w - d3w);                /* 0x0B4F64 sub.w d3, d1 */
        wr16(m, 0x0041F880u, d1w);                  /* 0x0B4F66 move.w d1, $41f880.l */
        wr8(m, 0x0041F888u, 1u);                    /* 0x0B4F6C move.b #$1, $41f888.l */
    } else {
        d3w = (uint16_t)(d3w - d1w);                /* 0x0B4F76 sub.w d1, d3 */
        wr16(m, 0x0041F880u, d3w);                  /* 0x0B4F78 move.w d3, $41f880.l */
        wr8(m, 0x0041F888u, 0u);                    /* 0x0B4F7E move.b #$0, $41f888.l */
    }

    if (d4w < d2w) {                                /* 0x0B4F86..0x0B4F88 cmp.w d2, d4 ; bcc.b $b4f9c */
        d2w = (uint16_t)(d2w - d4w);                /* 0x0B4F8A sub.w d4, d2 */
        wr16(m, 0x0041F882u, d2w);                  /* 0x0B4F8C move.w d2, $41f882.l */
        wr8(m, 0x0041F889u, 1u);                    /* 0x0B4F92 move.b #$1, $41f889.l */
    } else {
        d4w = (uint16_t)(d4w - d2w);                /* 0x0B4F9C sub.w d2, d4 */
        wr16(m, 0x0041F882u, d4w);                  /* 0x0B4F9E move.w d4, $41f882.l */
        wr8(m, 0x0041F889u, 0u);                    /* 0x0B4FA4 move.b #$0, $41f889.l */
    }

    wr16(m, 0x0041F884u, 0u);                       /* 0x0B4FAC clr.w $41f884.l */
    wr16(m, 0x0041F886u, 0u);                       /* 0x0B4FB2 clr.w $41f886.l */
    dx = rd16(m, 0x0041F880u);                      /* 0x0B4FB8 move.w $41f880.l, d1 */
    dy = rd16(m, 0x0041F882u);                      /* 0x0B4FBE move.w $41f882.l, d2 */
    d1w = dx;
    d2w = dy;

    if (d2w < d1w) {                                /* 0x0B4FC4..0x0B4FC6 cmp.w d1, d2 ; bcc.b $b4ffa */
        for (;;) {
            uint16_t cnt = (uint16_t)d0;            /* 0x0B4FC8 subi.w #$1, d0 */
            d0 = set_word(d0, (uint16_t)(cnt - 1u));
            if (cnt == 0u) {                        /* 0x0B4FCC bcs.b $b502c */
                break;
            }
            wr16(m, 0x0041F884u, (uint16_t)(rd16(m, 0x0041F884u) + 1u)); /* 0x0B4FCE */
            d1w = (uint16_t)(d1w - dy);             /* 0x0B4FD6 sub.w $41f882.l, d1 */
            d1w = (uint16_t)(d1w - dy);             /* 0x0B4FDC sub.w $41f882.l, d1 */
            if ((int16_t)d1w < 0) {                 /* 0x0B4FE2 bpl.b $b4fc8 */
                wr16(m, 0x0041F886u, (uint16_t)(rd16(m, 0x0041F886u) + 1u)); /* 0x0B4FE4 */
                d1w = (uint16_t)(d1w + dx);         /* 0x0B4FEC add.w $41f880.l, d1 */
                d1w = (uint16_t)(d1w + dx);         /* 0x0B4FF2 add.w $41f880.l, d1 */
            }
        }
    } else {
        for (;;) {
            uint16_t cnt = (uint16_t)d0;            /* 0x0B4FFA subi.w #$1, d0 */
            d0 = set_word(d0, (uint16_t)(cnt - 1u));
            if (cnt == 0u) {                        /* 0x0B4FFE bcs.b $b502c */
                break;
            }
            wr16(m, 0x0041F886u, (uint16_t)(rd16(m, 0x0041F886u) + 1u)); /* 0x0B5000 */
            d2w = (uint16_t)(d2w - dx);             /* 0x0B5008 sub.w $41f880.l, d2 */
            d2w = (uint16_t)(d2w - dx);             /* 0x0B500E sub.w $41f880.l, d2 */
            if ((int16_t)d2w < 0) {                 /* 0x0B5014 bpl.b $b4ffa */
                wr16(m, 0x0041F884u, (uint16_t)(rd16(m, 0x0041F884u) + 1u)); /* 0x0B5016 */
                d2w = (uint16_t)(d2w + dy);         /* 0x0B501E add.w $41f882.l, d2 */
                d2w = (uint16_t)(d2w + dy);         /* 0x0B5024 add.w $41f882.l, d2 */
            }
        }
    }

    {
        uint8_t vx = rd8(m, 0x0041F885u);           /* 0x0B5034 / 0x0B5040 */
        uint8_t vy = rd8(m, 0x0041F887u);           /* 0x0B504E / 0x0B505A */
        if (rd8(m, 0x0041F888u) != 0u) {            /* 0x0B502C..0x0B5032 */
            vx |= 0x80u;                            /* 0x0B503A ori.b #$80, d1 */
        }
        if (rd8(m, 0x0041F889u) != 0u) {            /* 0x0B5046..0x0B504C */
            vy |= 0x80u;                            /* 0x0B5054 ori.b #$80, d2 */
        }
        d1 = (set_word(d1, d1w) & 0xFFFFFF00u) | vx;
        d2 = (set_word(d2, d2w) & 0xFFFFFF00u) | vy;
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = set_word(d3, d3w);
    r->a[7] += 4u;                                  /* 0x0B5060 rts */
    return 0;
}

int Pb_0B21A2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a2;
    uint32_t sp;

    if (rd16(m, 0x0041F76Cu) == 1u || rd16(m, 0x0041F772u) != 2u) { /* 0x0B21A2..0x0B21B6 */
        r->a[7] += 4u;                              /* 0x0B2232 rts */
        return 0;
    }

    a2 = rd32(m, 0x0041F768u);                      /* 0x0B21BA movea.l $41f768.l, a2 */
    wr8(m, a2 + 0u, 0x80u);                         /* 0x0B21C0 move.b #$80, (a2) */
    wr8(m, a2 + 1u, 0u);                            /* 0x0B21C4 clr.b $1(a2) */
    wr8(m, a2 + 2u, 0x3Au);                         /* 0x0B21C8 move.b #$3a, $2(a2) */
    wr8(m, a2 + 3u, 0u);                            /* 0x0B21CE clr.b $3(a2) */
    wr32(m, a2 + 4u, 0u);                           /* 0x0B21D2 clr.l $4(a2) */
    wr32(m, a2 + 8u, 0u);                           /* 0x0B21D6 clr.l $8(a2) */
    wr16(m, a2 + 12u, rd16(m, a1 + 12u));           /* 0x0B21DA move.w $c(a1), $c(a2) */
    wr16(m, a2 + 14u, rd16(m, a1 + 14u));           /* 0x0B21E0 move.w $e(a1), $e(a2) */
    wr8(m, a2 + 4u, 0u);                            /* 0x0B21E6 clr.b $4(a2) */
    wr8(m, a2 + 5u, 0u);                            /* 0x0B21EA clr.b $5(a2) */
    wr8(m, a2 + 4u, 0x89u);                         /* 0x0B21EE move.b #$89, $4(a2) */

    sp = r->a[7];
    r->a[7] = sp - 20u;                             /* 0x0B21F4 movem.l d0-d4, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);

    if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {      /* 0x0B21F8..0x0B2200 */
        r->d[3] = set_word(r->d[3], 0x0080u);       /* 0x0B2202 move.w #$80, d3 */
    } else {
        r->d[3] = set_word(r->d[3], 0x0000u);       /* 0x0B2208 move.w #$0, d3 */
    }
    r->d[4] = set_word(r->d[4], 0x0098u);           /* 0x0B220C move.w #$98, d4 */
    r->d[1] = set_word(r->d[1], rd16(m, a2 + 12u)); /* 0x0B2210 move.w $c(a2), d1 */
    r->d[2] = set_word(r->d[2], rd16(m, a2 + 14u)); /* 0x0B2214 move.w $e(a2), d2 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0x70u;      /* 0x0B2218 move.b #$70, d0 */

    push_long(m, r, 0x000B2222u);                   /* 0x0B221C jsr $b4f60.l */
    sub_0B4F60(m, r);

    wr8(m, a2 + 8u, (uint8_t)r->d[1]);              /* 0x0B2222 move.b d1, $8(a2) */
    wr8(m, a2 + 10u, (uint8_t)r->d[2]);             /* 0x0B2226 move.b d2, $a(a2) */

    r->d[0] = rd32(m, sp - 20u);                    /* 0x0B222A movem.l (a7)+, d0-d4 */
    r->d[1] = rd32(m, sp - 16u);
    r->d[2] = rd32(m, sp - 12u);
    r->d[3] = rd32(m, sp - 8u);
    r->d[4] = rd32(m, sp - 4u);
    r->a[7] = sp;

    /* 0x0B222E bra.w $b2152 (tail into ROM 0x0B2152) */
    wr16(m, 0x0041F7B2u, (uint16_t)(rd16(m, 0x0041F7B2u) + 1u)); /* 0x0B2152 addi.w #$1, $41f7b2.l */
    wr32(m, 0x0041F768u, rd32(m, 0x0041F768u) + 0x10u);          /* 0x0B215A addi.l #$10, $41f768.l */

    r->a[2] = a2;
    r->a[7] += 4u;                                  /* 0x0B2164 rts */
    return 0;
}
