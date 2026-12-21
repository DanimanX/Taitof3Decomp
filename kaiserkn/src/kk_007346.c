/* ROM 0x007346: fighter command/special-move input checker (checks motion tables 0x006B57, 0x006ACF, 0x006AD7 and table 0x006B6C via 0x0078C0).
 * ROM 0x007400: Ghidra's separate entry for the displacement word of the jsr $7434(pc) at 0x0073FE, mid-instruction inside this routine (covered by this translation).
 */
#include "kk_auto.h"

static int kk_007408(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t d0 = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0x66u);     /* 0x007408 move.b $66(a2),d0 */
    uint32_t d1 = (r->d[1] & 0xFFFFFF00u) | rd8(m, a2 + 0x67u);     /* 0x00740C move.b $67(a2),d1 */
    uint16_t d0w, d1w;

    d0 = (d0 & 0xFFFFFF00u) | ((uint8_t)d0 >> 4);                   /* 0x007410 lsr.b #$4,d0 */
    d1 = (d1 & 0xFFFFFF00u) | ((uint8_t)d1 >> 4);                   /* 0x007412 lsr.b #$4,d1 */
    d0w = (uint16_t)(d0 & 0x0007u);                                 /* 0x007414 andi.w #$7,d0 */
    d1w = (uint16_t)(d1 & 0x0007u);                                 /* 0x007418 andi.w #$7,d1 */
    d0w ^= d1w;                                                     /* 0x00741C eor.w d1,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
    r->a[7] += 4u;                                                  /* 0x00741E rts */
    return 0;
}

static int kk_007434(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d7w = (uint16_t)(r->d[7] & 0xFFFFu);
    d7w = (uint16_t)(d7w + d7w);                                    /* 0x007434 add.w d7,d7 */
    d7w = rd16(m, (uint32_t)(0x007440 + (int16_t)d7w));             /* 0x007436 move.w $7440(pc,d7.w),d7 */
    d7w &= 0x00FFu;                                                 /* 0x00743A andi.w #$ff,d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
    r->a[7] += 4u;                                                  /* 0x00743E rts */
    return 0;
}

static int kk_0077F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint32_t d0 = rd32(m, rd32(m, a2 + 0x6Cu) + 4u);                /* 0x0077F0 move.l ([$6c,a2],$4),d0 */
    uint32_t d1 = r->d[1];
    if (!((int32_t)d0 > (int32_t)rd32(m, a2 + 4u))) {               /* 0x0077F8 cmp.l $4(a2),d0 / 0x0077FC bgt.b $780c */
        a1 = a0;                                                    /* 0x0077FE movea.l a0,a1 */
    }
    d0 = 7u;                                                        /* 0x00780C moveq #$7,d0 */
    a0 = rd32(m, a2 + 0x70u);                                       /* 0x00780E movea.l $70(a2),a0 */
    if ((rd8(m, a2) & 0x80u) != 0u) {                               /* 0x007812 btst.b #$7,$0(a2) / 0x007818 beq.b $781e */
        d0 = (d0 & 0xFFFF0000u) | 0x000Bu;                          /* 0x00781A move.w #$b,d0 */
    }
    for (;;) {
        uint8_t b = (uint8_t)((~rd8(m, a0)) & 0x0Fu);               /* 0x00781E..0x007822 */
        d1 = (d1 & 0xFFFFFF00u) | b;
        if (b == rd8(m, a1)) {                                      /* 0x007826..0x007828 */
            break;
        }
        a0 += 1u;                                                   /* 0x00782A adda.w #$1,a0 */
        uint16_t cnt = (uint16_t)((d0 & 0xFFFFu) - 1u);             /* 0x00782E dbra d0,$781e */
        d0 = (d0 & 0xFFFF0000u) | cnt;
        if (cnt == 0xFFFFu) {
            r->d[0] = d0; r->d[1] = d1; r->a[0] = a0; r->a[1] = a1;
            r->a[7] += 4u;                                          /* 0x007832 rts */
            return 0;
        }
    }
    for (;;) {
        a0 += 1u;                                                   /* 0x007834/0x007854 adda.w #$1,a0 */
        a1 += 1u;                                                   /* 0x007838/0x007858 adda.w #$1,a1 */
        d0 = 9u;                                                    /* 0x00783C/0x00785C moveq #$9,d0 */
        if ((int8_t)rd8(m, a1) < 0) {                               /* 0x00785E..0x007860 */
            r->d[0] = d0; r->d[1] = d1; r->a[0] = a0; r->a[1] = a1;
            r->a[7] += 4u;                                          /* 0x007862 rts */
            return 0;
        }
        for (;;) {
            uint8_t b = (uint8_t)((~rd8(m, a0)) & 0x0Fu);           /* 0x00783E..0x007842 */
            d1 = (d1 & 0xFFFFFF00u) | b;
            if (b == rd8(m, a1)) {                                  /* 0x007846..0x007848 */
                break;
            }
            a0 += 1u;                                               /* 0x00784A adda.w #$1,a0 */
            uint16_t cnt = (uint16_t)((d0 & 0xFFFFu) - 1u);         /* 0x00784E dbra d0,$783e */
            d0 = (d0 & 0xFFFF0000u) | cnt;
            if (cnt == 0xFFFFu) {
                r->d[0] = d0; r->d[1] = d1; r->a[0] = a0; r->a[1] = a1;
                r->a[7] += 4u;                                      /* 0x007852 rts */
                return 0;
            }
        }
    }
}

int Kk_007346(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if ((int16_t)rd16(m, a2 + 0x60u) <= 0x22) {                     /* 0x007346 cmpi.w #$22,$60(a2) / 0x00734C bgt.b $7372 */
        push_long(m, r, 0x007352u);                                 /* 0x00734E jsr $747e(pc) */
        Kk_00747E(m, r);
        if ((r->d[0] & 0xFFFFu) != 0u) {                            /* 0x007352 beq.b $7372 */
            r->a[0] = 0x006B57u;                                    /* 0x007354 lea.l $6b57(pc),a0 */
            r->a[1] = 0x006B61u;                                    /* 0x007358 lea.l $6b61(pc),a1 */
            push_long(m, r, 0x007360u);                             /* 0x00735C jsr $77f0(pc) */
            kk_0077F0(m, r);
            if ((int16_t)(r->d[0] & 0xFFFFu) >= 0) {                /* 0x007360 tst.w d0 / 0x007362 bmi.b $7372 */
                wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) | 0x20u)); /* 0x007364 bset.b #$5,$1(a2) */
                wr16(m, a2 + 0x58u, 0x003Au);                       /* 0x00736A move.w #$3a,$58(a2) */
                r->a[7] += 4u;                                      /* 0x007370 rts */
                return 0;
            }
        }
    }

    /* 0x007372 */
    push_long(m, r, 0x007376u);                                     /* 0x007372 jsr $7408(pc) */
    kk_007408(m, r);
    if ((r->d[0] & 0xFFFFu) == 0u) {                                /* 0x007376 beq.w $6a6e */
        r->a[7] += 4u;                                              /* 0x006A6E rts */
        return 0;
    }

    uint16_t d7w = (uint16_t)(r->d[0] & 0xFFFFu);
    r->d[7] = set_word(r->d[7], d7w);                               /* 0x00737A move.w d0,d7 */
    if ((int8_t)rd8(m, rd32(m, a2 + 0x2Cu) + 1u) >= 0) {            /* 0x00737C tst.b ([$2c,a2],$1) / 0x007384 bmi.b $73ac */
        r->a[0] = 0x006ACFu;                                        /* 0x007386 lea.l $6acf(pc),a0 */
        r->a[1] = 0x006AD3u;                                        /* 0x00738A lea.l $6ad3(pc),a1 */
        push_long(m, r, 0x007392u);                                 /* 0x00738E jsr $77f0(pc) */
        kk_0077F0(m, r);
        if ((int16_t)(r->d[0] & 0xFFFFu) >= 0) {                    /* 0x007392 tst.w d0 / 0x007394 bmi.b $73ac */
            wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) | 0x20u));    /* 0x007396 bset.b #$5,$1(a2) */
            wr16(m, a2 + 0x58u, 0x002Eu);                           /* 0x00739C move.w #$2e,$58(a2) */
            push_long(m, r, 0x0073A6u);                             /* 0x0073A2 jsr $7434(pc) */
            kk_007434(m, r);
            wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)(r->d[7] & 0xFFFFu))); /* 0x0073A6 add.w d7,$58(a2) */
            r->a[7] += 4u;                                          /* 0x0073AA rts */
            return 0;
        }
    }

    /* 0x0073AC */
    r->a[0] = 0x006AD7u;                                            /* 0x0073AC lea.l $6ad7(pc),a0 */
    r->a[1] = 0x006ADEu;                                            /* 0x0073B0 lea.l $6ade(pc),a1 */
    push_long(m, r, 0x0073B8u);                                     /* 0x0073B4 jsr $77f0(pc) */
    kk_0077F0(m, r);
    if ((int16_t)(r->d[0] & 0xFFFFu) >= 0) {                        /* 0x0073B8 tst.w d0 / 0x0073BA bmi.b $73d8 */
        wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) | 0x20u));        /* 0x0073BC bset.b #$5,$1(a2) */
        wr16(m, a2 + 0x58u, 0x0038u);                               /* 0x0073C2 move.w #$38,$58(a2) */
        push_long(m, r, 0x0073CCu);                                 /* 0x0073C8 jsr $7434(pc) */
        kk_007434(m, r);
        if ((int16_t)(r->d[7] & 0xFFFFu) >= 3) {                    /* 0x0073CC cmpi.w #$3,d7 / 0x0073D0 blt.b $73d6 */
            wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + 1u)); /* 0x0073D2 addq.w #$1,$58(a2) */
        }
        r->a[7] += 4u;                                              /* 0x0073D6 rts */
        return 0;
    }

    /* 0x0073D8 */
    uint16_t w = (uint16_t)(rd16(m, (uint32_t)(0x006B6C + (int16_t)d7w * 2)) & 0x00FFu); /* 0x0073D8..0x0073DE */
    r->d[0] = set_word(r->d[0], w);
    if (w == 0u) {                                                  /* 0x0073E2 beq.w $6a6e */
        r->a[7] += 4u;                                              /* 0x006A6E rts */
        return 0;
    }
    r->d[1] = set_word(r->d[1], d7w);                               /* 0x0073E6 move.w d7,d1 */
    push_long(m, r, 0x0073ECu);                                     /* 0x0073E8 jsr $78c0(pc) */
    Kk_0078C0(m, r);
    if ((int16_t)(r->d[0] & 0xFFFFu) < 0) {                         /* 0x0073EC tst.w d0 / 0x0073EE bmi.w $6a6e */
        r->a[7] += 4u;                                              /* 0x006A6E rts */
        return 0;
    }
    wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) | 0x20u));            /* 0x0073F2 bset.b #$5,$1(a2) */
    wr16(m, a2 + 0x58u, 0x0033u);                                   /* 0x0073F8 move.w #$33,$58(a2) */
    push_long(m, r, 0x007402u);                                     /* 0x0073FE jsr $7434(pc) */
    kk_007434(m, r);
    wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)(r->d[7] & 0xFFFFu))); /* 0x007402 add.w d7,$58(a2) */
    r->a[7] += 4u;                                                  /* 0x007406 rts */
    return 0;
}
