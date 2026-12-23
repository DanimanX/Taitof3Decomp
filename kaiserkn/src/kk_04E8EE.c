/* ROM 0x04E8EE: update and perspective-project up to 4 floating/falling background objects (spawns at 0x04E836/0x04E83C, draws via 0x04E9A4 -> 0x003E3C). */
#include "kk_auto.h"

static uint32_t divs_w(int32_t num, int16_t den, uint32_t orig)
{
    if (den == 0) { /* never: a particle slot in use always holds $100 or more here; the CPU would trap */
        return orig;
    }
    int32_t q = num / (int32_t)den;
    int32_t rem = num % (int32_t)den;
    if (q < -32768 || q > 32767) {
        return orig;
    }
    return ((uint32_t)(uint16_t)(int16_t)rem << 16) | (uint16_t)(int16_t)q;
}

/* ROM 0x04E9A4: project 3D particle at A4 into screen coords and draw sprite D5 via Kk_003E3C. */
static int sKk_04E9A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    uint32_t d4 = set_word(r->d[4], 0x00F0u);                      /* 0x04E9A4 move.w #$f0,d4 */
    r->d[4] = d4;

    int32_t d2 = (int32_t)rd32(m, a5 - 0x7EC4u);                   /* 0x04E9AE move.l -$7ec4(a5),d2 */
    d2 = (int32_t)((uint32_t)d2 - 0x01700000u);                    /* 0x04E9B2 subi.l #$1700000,d2 */
    d2 >>= 8;                                                      /* 0x04E9B8 asr.l #$8,d2 */
    d2 = (int32_t)(0u - (uint32_t)d2);                             /* 0x04E9BA neg.l d2 */
    d2 = (int32_t)((uint32_t)d2 - rd32(m, a4 + 4u));               /* 0x04E9BC sub.l $4(a4),d2 */
    int16_t z = (int16_t)rd16(m, a4 + 2u);
    uint32_t d2u = divs_w(d2, z, (uint32_t)d2);                    /* 0x04E9C0 divs.w $2(a4),d2 */
    uint16_t d2w = (uint16_t)((d2u & 0xFFFFu) + 0x00A0u);          /* 0x04E9C4 addi.w #$a0,d2 */
    d2u = set_word(d2u, d2w);
    r->d[2] = d2u;

    uint16_t d0w = (uint16_t)(d2w + rd16(m, a5 - 0x7EC4u) + 0x0080u); /* 0x04E9C8..0x04E9CE */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w > 0x0520u) {                                           /* 0x04E9D2 cmpi.w #$520,d0 / 0x04E9D6 bhi.b $4ea30 */
        wr16(m, a4, 0xFFFFu);                                      /* 0x04EA30 move.w #$ffff,(a4) */
        r->a[7] += 4u;                                             /* 0x04EA34 rts */
        return 0;
    }

    int32_t d3 = (int32_t)rd32(m, a5 - 0x7ECCu);                   /* 0x04E9D8 move.l -$7ecc(a5),d3 */
    d3 = (int32_t)((uint32_t)d3 - 0x00080000u);                    /* 0x04E9DC subi.l #$80000,d3 */
    d3 >>= 8;                                                      /* 0x04E9E2 asr.l #$8,d3 */
    d3 = (int32_t)(0u - (uint32_t)d3);                             /* 0x04E9E4 neg.l d3 */
    d3 = (int32_t)((uint32_t)d3 + rd32(m, a4 + 8u));               /* 0x04E9E6 add.l $8(a4),d3 */
    uint32_t d3u = divs_w(d3, z, (uint32_t)d3);                    /* 0x04E9EA divs.w $2(a4),d3 */
    uint16_t d3w = (uint16_t)((d3u & 0xFFFFu) + 0x0080u);          /* 0x04E9EE addi.w #$80,d3 */
    d3u = set_word(d3u, d3w);
    r->d[3] = d3u;

    d0w = (uint16_t)(d3w + rd16(m, a5 - 0x7ECCu) + 0x0040u);       /* 0x04E9F2..0x04E9F8 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w > 0x0190u) {                                           /* 0x04E9FC cmpi.w #$190,d0 / 0x04EA00 bhi.b $4ea30 */
        wr16(m, a4, 0xFFFFu);                                      /* 0x04EA30 move.w #$ffff,(a4) */
        r->a[7] += 4u;                                             /* 0x04EA34 rts */
        return 0;
    }

    d0w = (uint16_t)(d2w + 0x0020u);                               /* 0x04EA02..0x04EA04 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w > 0x0180u) {                                           /* 0x04EA08 cmpi.w #$180,d0 / 0x04EA0C bhi.b $4ea34 */
        r->a[7] += 4u;                                             /* 0x04EA34 rts */
        return 0;
    }

    d0w = (uint16_t)(d3w + 0x0030u);                               /* 0x04EA0E..0x04EA10 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w > 0x0160u) {                                           /* 0x04EA14 cmpi.w #$160,d0 / 0x04EA18 bhi.b $4ea34 */
        r->a[7] += 4u;                                             /* 0x04EA34 rts */
        return 0;
    }

    d4 = (d4 >> 16) | (d4 << 16);                                  /* 0x04EA1A swap d4 */
    d4 = set_word(d4, rd16(m, a4 + 0x0Cu));                        /* 0x04EA1C move.w $c(a4),d4 */
    d4 = (d4 >> 16) | (d4 << 16);                                  /* 0x04EA20 swap d4 */
    d4 = set_word(d4, (uint16_t)((d4 & 0xFFFFu) - (uint16_t)z));   /* 0x04EA22 sub.w $2(a4),d4 */
    r->d[4] = d4;
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0Eu));              /* 0x04EA26 move.w $e(a4),d0 */
    return Kk_003E3C(m, r);                                        /* 0x04EA2A jmp $3e3c.l */
}

int Kk_04E8EE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];

    for (;;) {
        uint16_t timer = (uint16_t)(rd16(m, a2) - 1u);             /* 0x04E8EE subq.w #$1,(a2) */
        wr16(m, a2, timer);
        if ((int16_t)timer >= 0) {                                 /* 0x04E8F0 bpl.w $4e900 */
            break;
        }
        /* 0x04E8F4 subq.b #$1,$2(a2) / 0x04E8F8 bpl.w $4e83c / 0x04E8FC bra.w $4e836 */
        uint8_t wave = (uint8_t)(rd8(m, a2 + 2u) - 1u);
        if ((int8_t)wave < 0) {
            wave = 4u;                                             /* 0x04E836 move.b #$4,$2(a2) */
        }
        wr8(m, a2 + 2u, wave);
        uint32_t a4 = a2 + 4u;                                     /* 0x04E83E lea.l $4(a2),a4 */
        uint16_t d0w = 3u;                                         /* 0x04E83C moveq #$3,d0 */
        int found = 0;
        do {
            if ((int16_t)rd16(m, a4) < 0) {                        /* 0x04E842 tst.w (a4) / 0x04E844 bmi.b $4e852 */
                found = 1;
                break;
            }
            a4 += 0x16u;                                           /* 0x04E846 lea.l $16(a4),a4 */
            d0w = (uint16_t)(d0w - 1u);                            /* 0x04E84A dbra d0,$4e842 */
        } while (d0w != 0xFFFFu);
        r->a[4] = a4;
        r->d[0] = (uint32_t)d0w;

        if (found) {
            /* 0x04E852 */
            wr16(m, a4, 0u);                                       /* 0x04E852 clr.w (a4) */
            uint16_t d2w = (uint16_t)(rd16(m, a5 + 0x5E9Au) & 0x1Fu); /* 0x04E854..0x04E858 */
            if ((rd8(m, a2 + 2u) & 1u) != 0u) {                    /* 0x04E85C..0x04E862 */
                d2w = (uint16_t)(d2w + 0x0060u);                   /* 0x04E864 */
            }
            d2w = (uint16_t)(d2w + 0x0100u);                       /* 0x04E868 */
            wr16(m, a4 + 2u, d2w);                                 /* 0x04E86C move.w d2,$2(a4) */
            int32_t d2 = (int32_t)(int16_t)d2w * (int32_t)(int16_t)0xFF50u; /* 0x04E870 muls.w #$ff50,d2 */
            d2 = (int32_t)((uint32_t)d2 - 0x00017000u);            /* 0x04E874 subi.l #$17000,d2 */
            wr32(m, a4 + 4u, (uint32_t)d2);                        /* 0x04E87A move.l d2,$4(a4) */
            r->d[2] = (uint32_t)d2;
            uint32_t d0 = (rd32(m, a5 + 0x5E9Au) & 0x1FFFu) + 0x4000u; /* 0x04E87E..0x04E888 */
            wr32(m, a4 + 8u, d0);                                  /* 0x04E88E move.l d0,$8(a4) */
            wr16(m, a4 + 0x10u, 0x0500u);                          /* 0x04E892 */
            wr16(m, a4 + 0x12u, 0xFE00u);                          /* 0x04E898 */
            uint16_t c = (uint16_t)((rd16(m, a5 + 0x5E9Au) & 0x0Fu) + 0x2Cu); /* 0x04E89E..0x04E8A6 */
            wr16(m, a4 + 0x14u, c);                                /* 0x04E8AA */
            wr16(m, a4 + 0x0Eu, 0x0F28u);                          /* 0x04E8AE */
            uint32_t sc = divs_w(0x00010000, (int16_t)d2w, 0x00010000u); /* 0x04E8B4..0x04E8BA */
            uint16_t scw = (uint16_t)(0u - (sc & 0xFFFFu) + 0x0100u); /* 0x04E8BE..0x04E8C0 */
            r->d[0] = set_word(sc, scw);                           /* the remainder of the divs.w stays in the high word */
            wr8(m, a4 + 0x0Cu, (uint8_t)scw);                      /* 0x04E8C4 */
            wr8(m, a4 + 0x0Du, (uint8_t)scw);                      /* 0x04E8C8 */
        }

        /* 0x04E8CC */
        uint16_t next_t = (uint16_t)(rd16(m, a5 + 0x5E9Bu) & 0x01FFu); /* 0x04E8CC..0x04E8D0 */
        if ((rd8(m, a2 + 2u) & 1u) != 0u) {                        /* 0x04E8D4..0x04E8DA */
            next_t &= 0x007Fu;                                     /* 0x04E8DC */
        }
        next_t = (uint16_t)(next_t + 0x000Fu);                     /* 0x04E8E0 */
        wr16(m, a2, next_t);                                       /* 0x04E8E4 */
        r->d[0] = set_word(r->d[0], next_t);
        wr32(m, a2 - 0x0Cu, 0x0004E8EEu);                          /* 0x04E8E6 move.l #$4e8ee,-$c(a2) */
    }

    /* 0x04E900 */
    uint16_t d7w = 3u;                                             /* 0x04E900 moveq #$3,d7 */
    uint32_t a4 = a2 + 4u;                                         /* 0x04E902 lea.l $4(a2),a4 */
    r->a[4] = a4;

    do {
        if ((int16_t)rd16(m, a4) >= 0) {                           /* 0x04E906 tst.w (a4) / 0x04E908 bmi.w $4e992 */
            if ((rd8(m, a5 + 0x13A9u) & 1u) == 0u) {               /* 0x04E90C btst.b #$0,$13a9(a5) / 0x04E912 bne.b $4e98a */
                int16_t life = (int16_t)rd16(m, a4 + 0x14u);       /* 0x04E914 tst.w $14(a4) */
                if (life >= 0) {                                   /* 0x04E918 bmi.b $4e940 */
                    int16_t vx = (int16_t)(rd16(m, a4 + 0x10u) - 8); /* 0x04E91A..0x04E920 */
                    wr16(m, a4 + 0x10u, (uint16_t)vx);
                    wr32(m, a4 + 4u, rd32(m, a4 + 4u) + (uint32_t)(int32_t)vx); /* 0x04E924..0x04E926 */
                    int16_t vy = (int16_t)(rd16(m, a4 + 0x12u) + 8); /* 0x04E92A..0x04E930 */
                    wr16(m, a4 + 0x12u, (uint16_t)vy);
                    wr32(m, a4 + 8u, rd32(m, a4 + 8u) + (uint32_t)(int32_t)vy); /* 0x04E934..0x04E936 */
                    r->d[1] = (uint32_t)(int32_t)vy;
                    wr16(m, a4 + 0x14u, (uint16_t)(life - 1));     /* 0x04E93A subq.w #$1,$14(a4) */
                } else {
                    int16_t vx = (int16_t)(rd16(m, a4 + 0x10u) + 8); /* 0x04E940..0x04E946 */
                    wr16(m, a4 + 0x10u, (uint16_t)vx);
                    wr32(m, a4 + 4u, rd32(m, a4 + 4u) + (uint32_t)(int32_t)vx); /* 0x04E94A..0x04E94C */
                    int16_t vy = (int16_t)(rd16(m, a4 + 0x12u) + 0x0A); /* 0x04E950..0x04E954 */
                    if (vy > 0x0180) {                             /* 0x04E958..0x04E95C */
                        vy = 0x0180;                               /* 0x04E95E */
                    }
                    wr16(m, a4 + 0x12u, (uint16_t)vy);             /* 0x04E962 */
                    wr32(m, a4 + 8u, rd32(m, a4 + 8u) + (uint32_t)(int32_t)vy); /* 0x04E966..0x04E968 */
                    r->d[1] = (uint32_t)(int32_t)vy;
                }
                if ((int16_t)rd16(m, a4 + 0x14u) < 0) {            /* 0x04E96C tst.w $14(a4) / 0x04E970 bpl.b $4e98a */
                    uint16_t ph = (uint16_t)((rd16(m, a4) + 0x0040u) & 0x03FFu); /* 0x04E972..0x04E978 */
                    wr16(m, a4, ph);                               /* 0x04E97C */
                    uint16_t idx = (uint16_t)(ph >> 8);            /* 0x04E97E lsr.w #$8,d0 */
                    r->d[0] = set_word(r->d[0], idx);
                    wr16(m, a4 + 0x0Eu, rd16(m, 0x0004E99Cu + (uint32_t)idx * 2u)); /* 0x04E980 ; 0x04E986 nop ; 0x04E988 nop */
                }
            }
            r->d[5] = set_word(r->d[5], 0x02B8u);                  /* 0x04E98A move.w #$2b8,d5 */
            push_long(m, r, 0x0004E992u);                          /* 0x04E98E jsr $4e9a4(pc) */
            sKk_04E9A4(m, r);
        }
        a4 += 0x16u;                                               /* 0x04E992 lea.l $16(a4),a4 */
        r->a[4] = a4;
        d7w = (uint16_t)(d7w - 1u);                                /* 0x04E996 dbra d7,$4e906 */
    } while (d7w != 0xFFFFu);
    r->d[7] = (uint32_t)d7w;                                       /* moveq #$3,d7 clears upper word */

    r->a[7] += 4u;                                                 /* 0x04E99A rts */
    return 0;
}
