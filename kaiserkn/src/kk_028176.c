/* ROM 0x028176: task segment; animates a 20-sprite zooming/rotating trail around center using 0x02820A (sin/cos via 0x02A1E0/0x02A182, draw via 0x003E3C) for 0x4C frames. */
#include "kk_auto.h"

static uint32_t kk_028176_divs_w(uint32_t num, int16_t den)
{
    int32_t n = (int32_t)num;
    int32_t d = (int32_t)den;
    int32_t q, rem;

    if (d == 0) { /* never: the caller stops below $80; the CPU would trap */
        return num;
    }
    q = n / d;
    if (q < -32768 || q > 32767) {
        return num;
    }
    rem = n % d;
    return (((uint32_t)(uint16_t)rem) << 16) | (uint32_t)(uint16_t)q;
}

/* ROM 0x02820A: project and submit 20 sprite trail entries via 0x003E3C. */
static int sKk_02820A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint32_t d0, d2, d3, d4, d6;
    uint16_t d0w, d7w;
    int32_t prod;
    int rc;

    r->d[0] = set_word(r->d[0], rd16(m, a6 - 0x20u));             /* 0x02820A move.w -$20(a6), d0 */
    push_long(m, r, 0x00028214u);                                  /* 0x02820E jsr $2a1e0.l */
    rc = Kk_02A1E0(m, r);
    if (rc < 0) {
        return rc;
    }
    d0w = (uint16_t)(0u - (uint16_t)r->d[0]);                      /* 0x028214 neg.w d0 */
    prod = (int32_t)(int16_t)d0w * (int32_t)(int16_t)rd16(m, a6 - 0x1Cu); /* 0x028216 muls.w -$1c(a6), d0 */
    d0 = (uint32_t)(prod >> 6);                                    /* 0x02821A asr.l #$6, d0 */
    r->d[0] = d0;
    wr32(m, a6 - 0x14u, d0);                                       /* 0x02821C move.l d0, -$14(a6) */

    r->d[0] = set_word(r->d[0], rd16(m, a6 - 0x20u));             /* 0x028220 move.w -$20(a6), d0 */
    push_long(m, r, 0x0002822Au);                                  /* 0x028224 jsr $2a182.l */
    rc = Kk_02A182(m, r);
    if (rc < 0) {
        return rc;
    }
    prod = (int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)rd16(m, a6 - 0x1Cu); /* 0x02822A muls.w -$1c(a6), d0 */
    d0 = (uint32_t)(prod >> 6);                                    /* 0x02822E asr.l #$6, d0 */
    r->d[0] = d0;
    wr32(m, a6 - 0x10u, d0);                                       /* 0x028230 move.l d0, -$10(a6) */

    d7w = 0x0013u;                                                 /* 0x028234 moveq #$13, d7 */
    r->d[7] = 0x00000013u;
    d6 = 0x11000000u;                                              /* 0x028236 move.l #$11000000, d6 */

    for (;;) {
        d6 -= rd32(m, a6 - 0x18u);                                 /* 0x02823C sub.l -$18(a6), d6 */
        d6 = (d6 >> 16) | (d6 << 16);                              /* 0x028240 swap d6 */
        r->d[6] = d6;
        if ((int16_t)(d6 & 0xFFFFu) < 0x0080) {                    /* 0x028242..0x028246 cmpi.w #$80, d6 ; blt.b $2828e */
            break;
        }
        d2 = kk_028176_divs_w(rd32(m, a6 - 0x14u), (int16_t)d6);   /* 0x028248..0x02824C move.l -$14(a6), d2 ; divs.w d6, d2 */
        d2 = set_word(d2, (uint16_t)(d2 + 0x00A0u));               /* 0x02824E addi.w #$a0, d2 */
        r->d[2] = d2;

        d3 = kk_028176_divs_w(rd32(m, a6 - 0x10u), (int16_t)d6);   /* 0x028252..0x028256 move.l -$10(a6), d3 ; divs.w d6, d3 */
        d3 = set_word(d3, (uint16_t)(d3 + 0x0088u));               /* 0x028258 addi.w #$88, d3 */
        r->d[3] = d3;

        d0 = kk_028176_divs_w(0x00010000u, (int16_t)d6);           /* 0x02825C..0x028262 move.l #$10000, d0 ; divs.w d6, d0 */
        d0w = (uint16_t)(0u - (uint16_t)d0);                       /* 0x028264 neg.w d0 */
        d0w = (uint16_t)(d0w + 0x0100u);                           /* 0x028266 addi.w #$100, d0 */
        if ((d0w & 0x8000u) != 0u) {                               /* 0x02826A..0x02826C bpl.b $2826e ; moveq #$0, d0 */
            d0 = 0u;
            d0w = 0u;
        } else {
            d0 = set_word(d0, d0w);
        }

        d4 = (r->d[4] & 0xFFFFFF00u) | (d0 & 0xFFu);               /* 0x02826E move.b d0, d4 */
        d4 = set_word(d4, (uint16_t)(d4 << 8));                    /* 0x028270 lsl.w #$8, d4 */
        d4 = (d4 & 0xFFFFFF00u) | (d0 & 0xFFu);                    /* 0x028272 move.b d0, d4 */
        d4 = (d4 >> 16) | (d4 << 16);                              /* 0x028274 swap d4 */
        d4 = set_word(d4, (uint16_t)(0u - d7w));                   /* 0x028276..0x028278 move.w d7, d4 ; neg.w d4 */
        r->d[4] = d4;

        r->d[5] = set_word(r->d[5], rd16(m, a6 - 0x04u));          /* 0x02827A move.w -$4(a6), d5 */
        r->d[0] = set_word(d0, 0x14C2u);                           /* 0x02827E move.w #$14c2, d0 */

        push_long(m, r, 0x00028288u);                              /* 0x028282 jsr $3e3c.l */
        rc = Kk_003E3C(m, r);
        if (rc < 0) {
            return rc;
        }
        d6 = (r->d[6] >> 16) | (r->d[6] << 16);                    /* 0x028288 swap d6 */
        r->d[6] = d6;
        d7w = (uint16_t)((uint16_t)r->d[7] - 1u);                  /* 0x02828A dbra d7, $2823c */
        r->d[7] = set_word(r->d[7], d7w);
        if (d7w == 0xFFFFu) {
            break;
        }
    }

    r->a[7] += 4u;                                                 /* 0x02828E rts */
    return 0;
}

int Kk_028176(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0, a6, d0, d1;
    uint16_t d0w, cnt;
    int rc;

    switch (r->pc) {
    case 0x028176u:
        goto L_028176;
    case 0x0281F6u:
        goto L_0281F6;
    default:
        return -1;
    }

L_028176:
    d0 = (uint32_t)rd8(m, r->a[7]);                                /* 0x028176..0x028178 moveq #$0, d0 ; move.b (a7), d0 */
    r->d[0] = d0;
    push_long(m, r, r->a[6]);                                      /* 0x02817A link.w a6, #$ffe0 */
    a6 = r->a[7];
    r->a[6] = a6;
    r->a[7] = a6 - 0x20u;

    wr16(m, a6 - 0x04u, 0x03F0u);                                  /* 0x02817E move.w #$3f0, -$4(a6) */
    if ((d0 & 0xFFu) != 0u) {                                      /* 0x028184..0x028186 tst.b d0 ; beq.b $2818e */
        wr16(m, a6 - 0x04u, 0x03F2u);                              /* 0x028188 move.w #$3f2, -$4(a6) */
    }
    d0w = (uint16_t)d0;
    /* DATA 0x028202-0x028209: Two angle and radius pairs read by $28196 and $2819E. */
    a0 = 0x00028202u + (uint32_t)((int32_t)(int16_t)d0w * 4);      /* 0x02818E..0x028194 lea.l $28202(pc, d0.w*4), a0 ; nop ; nop */
    wr16(m, a6 - 0x20u, rd16(m, a0));                              /* 0x028196 move.w (a0)+, -$20(a6) */
    a0 += 2u;
    wr16(m, a6 - 0x1Eu, 0u);                                       /* 0x02819A clr.w -$1e(a6) */
    wr16(m, a6 - 0x1Cu, rd16(m, a0));                              /* 0x02819E move.w (a0)+, -$1c(a6) */
    a0 += 2u;
    r->a[0] = a0;
    wr32(m, a6 - 0x0Cu, 0xFFFFF600u);                              /* 0x0281A2 move.l #$fffff600, -$c(a6) */
    wr16(m, a6 - 0x02u, 0x004Bu);                                  /* 0x0281AA move.w #$4b, -$2(a6) */
    wr32(m, a6 - 0x18u, 0x00E00000u);                              /* 0x0281B0 move.l #$e00000, -$18(a6) */
    if (rd16(m, a6 - 0x04u) != 0x03F0u) {                          /* 0x0281B8..0x0281BE cmpi.w #$3f0, -$4(a6) ; beq.b $281c8 */
        wr32(m, a6 - 0x18u, 0x00F80000u);                          /* 0x0281C0 move.l #$f80000, -$18(a6) */
    }

L_0281C8:
    push_long(m, r, 0x000281CCu);                                  /* 0x0281C8 jsr $2820a(pc) */
    rc = sKk_02820A(m, r);
    if (rc < 0) {
        return rc;
    }
    a6 = r->a[6];
    d0 = rd32(m, a6 - 0x0Cu);                                      /* 0x0281CC move.l -$c(a6), d0 */
    d1 = d0;                                                       /* 0x0281D0 move.l d0, d1 */
    d1 = (uint32_t)((int32_t)d1 >> 4);                             /* 0x0281D2 asr.l #$4, d1 */
    d0 += d1;                                                      /* 0x0281D4 add.l d1, d0 */
    wr32(m, a6 - 0x0Cu, d0);                                       /* 0x0281D6 move.l d0, -$c(a6) */
    wr32(m, a6 - 0x20u, rd32(m, a6 - 0x20u) + d0);                 /* 0x0281DA add.l d0, -$20(a6) */
    d0 = 0x01000000u - rd32(m, a6 - 0x18u);                        /* 0x0281DE..0x0281E4 move.l #$1000000, d0 ; sub.l -$18(a6), d0 */
    d0 = (uint32_t)((int32_t)d0 >> 3);                             /* 0x0281E8 asr.l #$3, d0 */
    wr32(m, a6 - 0x18u, rd32(m, a6 - 0x18u) + d0);                 /* 0x0281EA add.l d0, -$18(a6) */
    r->d[0] = d0;
    r->d[1] = d1;
    push_word(m, r, 1u);                                           /* 0x0281EE move.w #$1, -(a7) */
    push_long(m, r, 0x000281F6u);                                  /* 0x0281F2 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_0281F6:
    r->a[7] += 2u;                                                 /* 0x0281F6 addq.l #$2, a7 */
    a6 = r->a[6];
    cnt = (uint16_t)(rd16(m, a6 - 0x02u) - 1u);                    /* 0x0281F8 subq.w #$1, -$2(a6) */
    wr16(m, a6 - 0x02u, cnt);
    if ((int16_t)cnt >= 0) {                                       /* 0x0281FC bpl.b $281c8 */
        goto L_0281C8;
    }
    push_long(m, r, 0x00028202u);                    /* 0x0281FE jsr $cfe.w (task ends) */
    r->pc = 0x00000CFEu;
    return 0;
}
