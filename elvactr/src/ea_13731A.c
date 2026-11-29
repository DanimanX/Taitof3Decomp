/* ROM 0x13731A: per-frame tick of the elevator-action set piece — the 0x1381DE
 * helper posts the left/right attack sprite pair into the A5+0x1CF4 ring
 * buffer, then the shared body at 0x1372E2 (reached by its bra) advances the
 * frame counter at A4+0x26 and runs the four sub-steps 0x137F66 / 0x13807A /
 * 0x13836A / 0x138176. */
#include "ea_auto.h"

/* 0x1381DE: while the A5+0x34FE gate is clear, post at most one 18-byte sprite
 * record per bit of the lock byte at A5-0x6105 (bit 0 -> the A4+0x36 step, bit
 * 1 -> the A4+0x40 step) into the ring buffer at A5+0x1D08 while A5+0x1CF4 is
 * non-zero. Each step is a two-level pointer table walk: the word at A5-0x7F4
 * (resp. A5+0xE8) picks a sub-table of 0x138292, whose A4-relative index picks
 * the sprite function. Screen y comes from 0xFE48 - (A4+0xC). */
static int h_1381DE(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5], a4 = r->a[4];
    uint32_t a0 = r->a[0], a1 = r->a[1];
    uint32_t d0 = r->d[0];

    if (rd16(m, a5 + 0x34FEu) != 0u) {              /* 0x1381DE tst.w $34fe(a5) */
        r->a[7] += 4u;                              /* 0x1381E6 rts */
        return 0;
    }

    if ((rd8(m, a5 - 0x6105u) & 0x01u)              /* 0x1381E8 btst.b #0,-$6105(a5) */
        && (int16_t)rd16(m, a5 - 0x0842u) < 0) {    /* 0x1381F2 tst.w -$842(a5), bge */
        d0 = set_word(d0, rd16(m, a5 - 0x07F4u));   /* 0x1381FA move.w -$7f4(a5),d0 */
        a0 = 0x00138292u;                           /* 0x1381FE lea $138292(pc),a0 */
        a0 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)d0 * 4u); /* 0x138202 (a0,d0.w*4) */
        d0 = set_word(d0, rd16(m, a4 + 0x36u));     /* 0x138206 move.w $36(a4),d0 */
        a0 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)d0 * 4u); /* 0x13820A (a0,d0.w*4) */
        d0 = set_word(d0, 0xFE48u);                 /* 0x13820E move.w #$fe48,d0 */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a4 + 0x0Cu))); /* 0x138212 */
        if (rd16(m, a5 + 0x1CF4u) != 0u) {          /* 0x138216 tst.w $1cf4(a5) */
            a1 = rd32(m, a5 + 0x1D08u);             /* 0x13821C movea.l $1d08(a5),a1 */
            a1 -= 2u; wr16(m, a1, 0u);              /* 0x138220 clr.w -(a1) */
            a1 -= 2u; wr16(m, a1, 0u);              /* 0x138222 clr.w -(a1) */
            a1 -= 2u; wr16(m, a1, 0x0040u);         /* 0x138224 move.w #$40,-(a1) */
            a1 -= 2u; wr16(m, a1, (uint16_t)d0);    /* 0x138228 move.w d0,-(a1) */
            a1 -= 2u; wr16(m, a1, rd16(m, a4 + 0x32u)); /* 0x13822A move.w $32(a4),-(a1) */
            a1 -= 2u; wr16(m, a1, 0u);              /* 0x13822E clr.w -(a1) */
            a1 -= 2u; wr16(m, a1, 0u);              /* 0x138230 clr.w -(a1) */
            a1 -= 4u; wr32(m, a1, a0);              /* 0x138232 move.l a0,-(a1) */
            wr16(m, a5 + 0x1CF4u,                   /* 0x138234 subq.w #$1,$1cf4(a5) */
                 (uint16_t)(rd16(m, a5 + 0x1CF4u) - 1u));
            wr32(m, a5 + 0x1D08u, a1);              /* 0x138238 move.l a1,$1d08(a5) */
        }
    }

    if ((rd8(m, a5 - 0x6105u) & 0x02u)              /* 0x13823C btst.b #1,-$6105(a5) */
        && (int16_t)rd16(m, a5 + 0x009Au) < 0) {    /* 0x138246 tst.w $9a(a5), bge */
        d0 = set_word(d0, rd16(m, a5 + 0x00E8u));   /* 0x13824E move.w $e8(a5),d0 */
        a0 = 0x00138292u;                           /* 0x138252 lea $138292(pc),a0 */
        a0 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)d0 * 4u); /* 0x138256 */
        d0 = set_word(d0, rd16(m, a4 + 0x40u));     /* 0x13825A move.w $40(a4),d0 */
        a0 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)d0 * 4u); /* 0x13825E */
        d0 = set_word(d0, 0xFE48u);                 /* 0x138262 move.w #$fe48,d0 */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a4 + 0x0Cu))); /* 0x138266 */
        if (rd16(m, a5 + 0x1CF4u) != 0u) {          /* 0x13826A tst.w $1cf4(a5) */
            a1 = rd32(m, a5 + 0x1D08u);             /* 0x138270 movea.l $1d08(a5),a1 */
            a1 -= 2u; wr16(m, a1, 0u);              /* 0x138274 clr.w -(a1) */
            a1 -= 2u; wr16(m, a1, 0u);              /* 0x138276 clr.w -(a1) */
            a1 -= 2u; wr16(m, a1, 0x0042u);         /* 0x138278 move.w #$42,-(a1) */
            a1 -= 2u; wr16(m, a1, (uint16_t)d0);    /* 0x13827C move.w d0,-(a1) */
            a1 -= 2u; wr16(m, a1, rd16(m, a4 + 0x3Cu)); /* 0x13827E move.w $3c(a4),-(a1) */
            a1 -= 2u; wr16(m, a1, 0u);              /* 0x138282 clr.w -(a1) */
            a1 -= 2u; wr16(m, a1, 0u);              /* 0x138284 clr.w -(a1) */
            a1 -= 4u; wr32(m, a1, a0);              /* 0x138286 move.l a0,-(a1) */
            wr16(m, a5 + 0x1CF4u,                   /* 0x138288 subq.w #$1,$1cf4(a5) */
                 (uint16_t)(rd16(m, a5 + 0x1CF4u) - 1u));
            wr32(m, a5 + 0x1D08u, a1);              /* 0x13828C move.l a1,$1d08(a5) */
        }
    }

    r->d[0] = d0;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                  /* 0x138290 rts */
    return 0;
}

/* 0x137F66: while the A5+0x34FE gate is clear, draw two 8-argument text lines
 * of the 0x12C348 dispatcher: (0x138890, 0xA0, 0x40, 0x1C, 0, 0x80, 0, 1) and
 * (0x13889A, 0xA0, 0x60, 0x1C, 0, 0, 0, 1); each call's 18 argument bytes are
 * popped with "lea 0x12(a7),a7". */
static int h_137F66(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    int rc;

    if (rd16(m, a5 + 0x34FEu) != 0u) {              /* 0x137F66 tst.w $34fe(a5) */
        r->a[7] += 4u;                              /* 0x137F6E rts */
        return 0;
    }

    push_word(m, r, 0x0001u);                       /* 0x137F70 move.w #$1,-(a7) */
    push_word(m, r, 0x0000u);                       /* 0x137F74 */
    push_word(m, r, 0x0080u);                       /* 0x137F78 */
    push_word(m, r, 0x0000u);                       /* 0x137F7C */
    push_word(m, r, 0x001Cu);                       /* 0x137F80 */
    push_word(m, r, 0x0040u);                       /* 0x137F84 */
    push_word(m, r, 0x00A0u);                       /* 0x137F88 */
    push_long(m, r, 0x00138890u);                   /* 0x137F8C move.l #$138890,-(a7) */
    push_long(m, r, 0x00137F98u);                   /* 0x137F92 jsr $12c348 */
    rc = Ea_12C348(m, r);
    if (rc != 0)
        return rc;
    r->a[7] += 0x12u;                               /* 0x137F98 lea $12(a7),a7 */

    push_word(m, r, 0x0001u);                       /* 0x137F9C move.w #$1,-(a7) */
    push_word(m, r, 0x0000u);                       /* 0x137FA0 */
    push_word(m, r, 0x0000u);                       /* 0x137FA4 */
    push_word(m, r, 0x0000u);                       /* 0x137FA8 */
    push_word(m, r, 0x001Cu);                       /* 0x137FAC */
    push_word(m, r, 0x0060u);                       /* 0x137FB0 */
    push_word(m, r, 0x00A0u);                       /* 0x137FB4 */
    push_long(m, r, 0x0013889Au);                   /* 0x137FB8 move.l #$13889a,-(a7) */
    push_long(m, r, 0x00137FBEu);                   /* 0x137FBE jsr $12c348 */
    rc = Ea_12C348(m, r);
    if (rc != 0)
        return rc;
    r->a[7] += 0x12u;                               /* 0x137FC4 lea $12(a7),a7 */

    r->a[7] += 4u;                                  /* 0x137FC8 rts */
    return 0;
}

int Ea_13731A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], d0;

    push_long(m, r, 0x0013731Eu);                   /* 0x13731A bsr.w $1381de */
    if (h_1381DE(m, r) != 0)
        return -1;
    /* 0x13731E bra.b $1372e2: falls into the shared frame body. */

    d0 = set_word(r->d[0], rd16(m, a4 + 0x24u));    /* 0x1372E2 move.w $24(a4),d0 */
    wr16(m, a4 + 0x24u,                             /* 0x1372E6 addi.w #$400,$24(a4) */
         (uint16_t)(rd16(m, a4 + 0x24u) + 0x400u));
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 >> 8)); /* 0x1372EC lsr.w #$8,d0 */
    d0 = set_word(d0, (uint16_t)(int16_t)(int8_t)(uint8_t)d0); /* 0x1372EE ext.w d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d0)); /* 0x1372F0 add.w d0,d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d0)); /* 0x1372F2 add.w d0,d0 */
    r->a[0] = 0x00001B54u;                          /* 0x1372F4 lea $1b54.w,a0 */
    d0 = rd32(m, r->a[0] + (uint32_t)(int32_t)(int16_t)d0); /* 0x1372F8 move.l (a0,d0.w),d0 */
    d0 <<= 2;                                       /* 0x1372FC lsl.l #$2,d0 */
    d0 += 0xFE380000u;                              /* 0x1372FE addi.l #$fe380000,d0 */
    r->d[0] = d0;
    wr32(m, a4 + 0x18u, d0);                        /* 0x137304 move.l d0,$18(a4) */

    push_long(m, r, 0x0013730Cu);                   /* 0x137308 bsr.w $137f66 */
    if (h_137F66(m, r) != 0)
        return -1;
    push_long(m, r, 0x00137310u);                   /* 0x13730C bsr.w $13807a */
    if (Ea_13807A(m, r) != 0)
        return -1;
    push_long(m, r, 0x00137314u);                   /* 0x137310 bsr.w $13836a */
    if (Ea_13836A(m, r) != 0)
        return -1;
    push_long(m, r, 0x00137318u);                   /* 0x137314 bsr.w $138176 */
    if (Ea_138176(m, r) != 0)
        return -1;

    r->a[7] += 4u;                                  /* 0x137318 rts */
    return 0;
}
