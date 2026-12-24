/* ROM 0x006DC0: fighter special/command-move input checker (checks motion sequences against input buffer). */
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

int Kk_006DC0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    int16_t w60 = (int16_t)rd16(m, a2 + 0x60u);                     /* 0x006DC0 cmpi.w #$22,$60(a2) */
    if (w60 <= 0x22) {                                              /* 0x006DC6 bgt.b $6dfc */
        push_long(m, r, 0x006DCCu);                                 /* 0x006DC8 jsr $7450(pc) */
        Kk_007450(m, r);
        if ((r->d[0] & 0xFFFFu) != 0u) {                            /* 0x006DCC beq.b $6dfc */
            push_long(m, r, 0x006DD2u);                             /* 0x006DCE jsr $7722(pc) */
            Kk_007722(m, r);
            if ((int16_t)(r->d[0] & 0xFFFFu) <= 0x54) {             /* 0x006DD2 cmpi.w #$54,d0 / 0x006DD6 bgt.b $6dfc */
                push_long(m, r, 0x006DDCu);                         /* 0x006DD8 jsr $74be(pc) */
                Kk_0074BE(m, r);
                if ((r->d[0] & 0xFFFFu) != 0u) {                    /* 0x006DDC beq.b $6dfc */
                    r->a[0] = 0x006AFFu;                            /* 0x006DDE lea.l $6aff(pc),a0 */
                    r->a[1] = 0x006B04u;                            /* 0x006DE2 lea.l $6b04(pc),a1 */
                    push_long(m, r, 0x006DEAu);                     /* 0x006DE6 jsr $77f0(pc) */
                    Kk_0077F0(m, r);
                    if ((int16_t)(r->d[0] & 0xFFFFu) >= 0) {        /* 0x006DEA tst.w d0 / 0x006DEC bmi.b $6dfc */
                        wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) | 0x20u)); /* 0x006DEE bset.b #$5,$1(a2) */
                        wr16(m, a2 + 0x58u, 0x0046u);               /* 0x006DF4 move.w #$46,$58(a2) */
                        r->a[7] += 4u;                              /* 0x006DFA rts */
                        return 0;
                    }
                }
            }
        }
    }

    /* 0x006DFC */
    push_long(m, r, 0x006E00u);                                     /* 0x006DFC jsr $7408(pc) */
    kk_007408(m, r);
    if ((r->d[0] & 0xFFFFu) != 0u) {                                /* 0x006E00 beq.b $6e34 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | (r->d[0] & 0xFFFFu);    /* 0x006E02 move.w d0,d7 */
        if ((int8_t)rd8(m, rd32(m, a2 + 0x2Cu) + 1u) >= 0) {        /* 0x006E04 tst.b ([$2c,a2],$1) / 0x006E0C bmi.b $6e34 */
            r->a[0] = 0x006ACFu;                                    /* 0x006E0E lea.l $6acf(pc),a0 */
            r->a[1] = 0x006AD3u;                                    /* 0x006E12 lea.l $6ad3(pc),a1 */
            push_long(m, r, 0x006E1Au);                             /* 0x006E16 jsr $77f0(pc) */
            Kk_0077F0(m, r);
            if ((int16_t)(r->d[0] & 0xFFFFu) >= 0) {                /* 0x006E1A tst.w d0 / 0x006E1C bmi.b $6e34 */
                wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) | 0x20u)); /* 0x006E1E bset.b #$5,$1(a2) */
                wr16(m, a2 + 0x58u, 0x002Eu);                       /* 0x006E24 move.w #$2e,$58(a2) */
                push_long(m, r, 0x006E2Eu);                         /* 0x006E2A jsr $7434(pc) */
                kk_007434(m, r);
                wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)(r->d[7] & 0xFFFFu))); /* 0x006E2E add.w d7,$58(a2) */
                r->a[7] += 4u;                                      /* 0x006E32 rts */
                return 0;
            }
        }
    }

    /* 0x006E34 */
    push_long(m, r, 0x006E38u);                                     /* 0x006E34 jsr $7420(pc) */
    Kk_007420(m, r);
    if ((r->d[0] & 0xFFFFu) == 0u) {                                /* 0x006E38 beq.w $6a6e */
        r->a[7] += 4u;                                              /* 0x006A6E rts */
        return 0;
    }
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (r->d[0] & 0xFFFFu);        /* 0x006E3C move.w d0,d7 */
    r->a[0] = 0x006AD3u;                                            /* 0x006E3E lea.l $6ad3(pc),a0 */
    r->a[1] = 0x006ACFu;                                            /* 0x006E42 lea.l $6acf(pc),a1 */
    push_long(m, r, 0x006E4Au);                                     /* 0x006E46 jsr $77f0(pc) */
    Kk_0077F0(m, r);
    if ((int16_t)(r->d[0] & 0xFFFFu) < 0) {                         /* 0x006E4A tst.w d0 / 0x006E4C bmi.w $6a6e */
        r->a[7] += 4u;                                              /* 0x006A6E rts */
        return 0;
    }
    wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) | 0x20u));            /* 0x006E50 bset.b #$5,$1(a2) */
    wr16(m, a2 + 0x58u, 0x0036u);                                   /* 0x006E56 move.w #$36,$58(a2) */
    push_long(m, r, 0x006E60u);                                     /* 0x006E5C jsr $7434(pc) */
    kk_007434(m, r);
    wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)(r->d[7] & 0xFFFFu))); /* 0x006E60 add.w d7,$58(a2) */
    r->a[7] += 4u;                                                  /* 0x006E64 rts */
    return 0;
}
