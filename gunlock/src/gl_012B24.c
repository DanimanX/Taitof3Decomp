/* ROM 0x012B24: update lock-on target cursor (A4) interpolation, screen projection, and output pointers */
#include "gl_auto.h"

/* ROM 0x012FCC: scale lock-on reticle offset (D2.w, D5.w) into (D0.l, D1.l) */
static int sGl_012FCC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d2w = (uint16_t)r->d[2];
    uint16_t d5w = (uint16_t)r->d[5];
    int16_t tbl;
    int32_t d0, d1;

    push_long(m, r, r->d[2]);                          /* 0x012FCC movem.l d2, -(a7) */
    tbl = (int16_t)rd16(m, 0x00012FF6u + (uint32_t)(int32_t)(int16_t)d5w * 2u); /* 0x012FD0 move.w $12ff6(pc, d5.w*2), d0 */
    d0 = (int32_t)tbl * (int32_t)(int16_t)d2w;         /* 0x012FD6 muls.w d2, d0 */
    d0 = (int32_t)((uint32_t)d0 << 8);                 /* 0x012FD8 asl.l #8, d0 */

    d2w &= 0x00FEu;                                    /* 0x012FDA andi.w #$fe, d2 */
    d1 = (int32_t)0x0071 * (int32_t)(int16_t)d2w;      /* 0x012FDE..0x012FE2 move.w #$71, d1 ; muls.w d2, d1 */
    d1 = (int32_t)((uint32_t)d1 << 8);                 /* 0x012FE4 asl.l #8, d1 */

    if (rd8(m, a5 - 0x5D51u) != 0u) {                  /* 0x012FE6..0x012FEA tst.b -$5d51(a5) ; beq $12ff0 */
        d0 = -d0;                                      /* 0x012FEC neg.l d0 */
        d1 = -d1;                                      /* 0x012FEE neg.l d1 */
    }

    r->d[0] = (uint32_t)d0;
    r->d[1] = (uint32_t)d1;
    r->d[2] = rd32(m, r->a[7]);                        /* 0x012FF0 movem.l (a7)+, d2 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                     /* 0x012FF4 rts */
    return 0;
}

int Gl_012B24(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint16_t d5 = rd16(m, a4 + 4u);                    /* 0x012B24 move.w $4(a4), d5 */
    uint16_t d0w = (uint16_t)(d5 << 2);                /* 0x012B28..0x012B2C move.w d5,d0 ; add.w d0,d0 ; add.w d0,d0 */
    uint32_t a1 = 0x00012F78u + (uint32_t)(int32_t)(int16_t)d0w * 4u; /* 0x012B2E lea $448(pc,d0.w*4), a1 */
    uint32_t a0;
    uint32_t d7, d6, d3, d2, d0, d1, d4;
    int64_t prod;

    r->d[5] = set_word(r->d[5], d5);
    a0 = rd32(m, a1); a1 += 4u;                        /* 0x012B34 movea.l (a1)+, a0 */
    wr32(m, a0, rd32(m, a4 + 0x38u));                  /* 0x012B36 move.l $38(a4), (a0) */
    a0 = rd32(m, a1); a1 += 4u;                        /* 0x012B3A movea.l (a1)+, a0 */
    wr32(m, a0, rd32(m, a4 + 0x3Cu));                  /* 0x012B3C move.l $3c(a4), (a0) */
    a0 = rd32(m, a1); a1 += 4u;                        /* 0x012B40 movea.l (a1)+, a0 */
    wr8(m, a0, rd8(m, a4 + 0x36u));                    /* 0x012B42 move.b $36(a4), (a0) */
    a0 = rd32(m, a1); a1 += 4u;                        /* 0x012B46 movea.l (a1)+, a0 */
    wr8(m, a0, rd8(m, a4 + 0x37u));                    /* 0x012B48 move.b $37(a4), (a0) */
    r->a[0] = a0;
    r->a[1] = a1;

    d7 = (uint32_t)rd16(m, a4 + 0x14u);                /* 0x012B4C..0x012B4E moveq #0,d7 ; move.w $14(a4),d7 */
    d6 = (uint32_t)((int32_t)rd32(m, a4 + 0x10u) >> 8); /* 0x012B52..0x012B56 move.l $10(a4),d6 ; asr.l #8,d6 */
    d6 = (uint32_t)(int32_t)(int16_t)((uint16_t)d6 + 0x0100u); /* 0x012B58..0x012B5C addi.w #$100,d6 ; ext.l d6 */
    wr16(m, a4 + 0x28u, (uint16_t)d6);                 /* 0x012B5E move.w d6, $28(a4) */

    d7 = (uint32_t)(-(int32_t)d7 + 0x00010000);        /* 0x012B62..0x012B64 neg.l d7 ; addi.l #$10000,d7 */
    d3 = (uint32_t)((int32_t)d7 * (int32_t)d6);        /* 0x012B6A..0x012B6C move.l d7,d3 ; muls.l d6,d3 */
    d3 = (uint32_t)((-(int32_t)d3 >> 8) + 0x00010000); /* 0x012B70..0x012B74 neg.l d3 ; asr.l #8,d3 ; addi.l #$10000,d3 */
    if ((int32_t)d3 < 0) {                             /* 0x012B7A (no capture reaches it yet, not counted) */
        d3 = 0u;                                       /* 0x012B7C (no capture reaches it yet, not counted) */
    }

    d2 = (uint32_t)((int32_t)d3 >> 8);                 /* 0x012B7E..0x012B80 move.l d3,d2 ; asr.l #8,d2 */
    d2 = set_word(d2, (uint16_t)d2 & 0x00FFu);         /* 0x012B82 andi.w #$ff, d2 */
    wr8(m, a4 + 0x36u, (uint8_t)d2);                   /* 0x012B86 move.b d2, $36(a4) */

    d0 = (r->d[0] & 0xFFFF0000u) | (uint16_t)d0w;
    {
        uint8_t b = (uint8_t)d2;                       /* 0x012B8A move.b d2, d0 */
        b = (uint8_t)(b >> 1);                         /* 0x012B8C lsr.b #1, d0 */
        b = (uint8_t)(-(int8_t)b);                     /* 0x012B8E neg.b d0 */
        b = (uint8_t)(b + 0x80u);                      /* 0x012B90 addi.b #$80, d0 */
        wr8(m, a4 + 0x37u, b);                         /* 0x012B94 move.b d0, $37(a4) */
        d0 = (d0 & 0xFFFFFF00u) | b;
    }

    r->d[0] = d0;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[6] = d6;
    r->d[7] = d7;

    push_long(m, r, 0x00012B9Cu);                      /* 0x012B98 jsr $12fcc(pc) */
    sGl_012FCC(m, r);
    d0 = r->d[0];
    d1 = r->d[1];
    wr32(m, a4 + 0x38u, d0);                           /* 0x012B9C move.l d0, $38(a4) */
    wr32(m, a4 + 0x3Cu, d1);                           /* 0x012BA0 move.l d1, $3c(a4) */

    d0 = rd32(m, a5 - 0x2968u) - rd32(m, a4 + 8u);     /* 0x012BA4..0x012BA8 move.l -$2968(a5),d0 ; sub.l $8(a4),d0 */
    d1 = (uint32_t)rd8(m, a4 + 0x16u) << 8;            /* 0x012BAC..0x012BB2 moveq #0,d1 ; move.b $16(a4),d1 ; asl.l #8,d1 */
    prod = (int64_t)(int32_t)d0 * (int64_t)(int32_t)d1; /* 0x012BB4 muls.l d1, d4:d0 */
    d4 = (uint32_t)((uint64_t)prod >> 32);
    d0 = (uint32_t)prod;
    d1 = (uint32_t)rd8(m, a4 + 0x17u);                 /* 0x012BB8..0x012BBA moveq #0,d1 ; move.b $17(a4),d1 */
    if (d1 != 0u) {                                    /* 0x012BBE divs.l d1, d4:d0 */
        int64_t num = ((int64_t)(int32_t)d4 << 32) | (uint64_t)d0;
        int64_t q = num / (int32_t)d1;
        int64_t rem = num % (int32_t)d1;
        if (q >= (int64_t)INT32_MIN && q <= (int64_t)INT32_MAX) {
            d0 = (uint32_t)(int32_t)q;
            d4 = (uint32_t)(int32_t)rem;
        }
    }
    d0 += 0x00900000u;                                 /* 0x012BC2 addi.l #$900000, d0 */
    wr32(m, a4 + 0x3Cu, rd32(m, a4 + 0x3Cu) + d0);     /* 0x012BC8 add.l d0, $3c(a4) */
    d0 = (d0 << 16) | (d0 >> 16);                      /* 0x012BCC swap d0 */
    wr16(m, a4 + 0x32u, (uint16_t)d0);                 /* 0x012BCE move.w d0, $32(a4) */

    d0 = rd32(m, a4 + 0x0Cu) + rd32(m, a5 - 0x2954u);  /* 0x012BD2..0x012BD6 move.l $c(a4),d0 ; add.l -$2954(a5),d0 */
    wr32(m, a4 + 0x0Cu, d0);                           /* 0x012BDA move.l d0, $c(a4) */
    d1 = (uint32_t)rd8(m, a4 + 0x16u) << 8;            /* 0x012BDE..0x012BE4 moveq #0,d1 ; move.b $16(a4),d1 ; asl.l #8,d1 */
    prod = (int64_t)(int32_t)d0 * (int64_t)(int32_t)d1; /* 0x012BE6 muls.l d1, d4:d0 */
    d4 = (uint32_t)((uint64_t)prod >> 32);
    d0 = (uint32_t)prod;
    d1 = (uint32_t)rd8(m, a4 + 0x17u);                 /* 0x012BEA..0x012BEC moveq #0,d1 ; move.b $17(a4),d1 */
    if (d1 != 0u) {                                    /* 0x012BF0 divs.l d1, d4:d0 */
        int64_t num = ((int64_t)(int32_t)d4 << 32) | (uint64_t)d0;
        int64_t q = num / (int32_t)d1;
        int64_t rem = num % (int32_t)d1;
        if (q >= (int64_t)INT32_MIN && q <= (int64_t)INT32_MAX) {
            d0 = (uint32_t)(int32_t)q;
            d4 = (uint32_t)(int32_t)rem;
        }
    }
    wr32(m, a4 + 0x38u, rd32(m, a4 + 0x38u) + d0);     /* 0x012BF4 add.l d0, $38(a4) */
    d0 = (d0 << 16) | (d0 >> 16);                      /* 0x012BF8 swap d0 */
    wr16(m, a4 + 0x34u, (uint16_t)d0);                 /* 0x012BFA move.w d0, $34(a4) */
    wr16(m, a4 + 0x18u, (uint16_t)d0);                 /* 0x012BFE move.w d0, $18(a4) */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[4] = d4;
    r->a[7] += 4u;                                     /* 0x012C02 rts */
    return 0;
}
