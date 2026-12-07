/* ROM 0x137368: integrate the two 16.16 velocities at A4+0x1C/A4+0x20 into the
 * positions at +0x14/+0x18, decay both velocities by 0x1800 (0xFFFFF800), then
 * run the sprite/scene chain 0x137F66 (two backdrop records), 0x13807A,
 * 0x13836A, 0x138176 and 0x1381DE (the two scrolling layers).
 *
 *   137368  d0 = long[+0x1C] ; long[+0x14] += d0 ; long[+0x1C] += 0xFFFFF800
 *   137378  d0 = long[+0x20] ; long[+0x18] += d0 ; long[+0x20] += 0xFFFFF800
 *   137388  bsr $137f66 ; bsr $13807a ; bsr $13836a ; bsr $138176 ; bsr $1381de
 *   13739C  rts
 */
#include "ea_auto.h"

/* Set when a callee reached from a helper could not finish: the entry then reports the bail. */
static int ea_callee_bailed;

/* ROM 0x137F66: queue the two full-screen backdrop records (glyphs 0x138890
 * and 0x13889A) unless A5+0x34FE is set. */
static int s_137f66(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd16(m, a5 + 0x34FEu) != 0u) {             /* 0x137F66 tst.w ; 0x137F6A beq */
        r->a[7] += 4u;                             /* 0x137F6E rts */
        return 0;
    }

    /* 0x137F70 move.w #$1,-(a7) ... 0x137F8C move.l #$138890,-(a7) */
    push_word(m, r, 0x0001u);
    push_word(m, r, 0x0000u);
    push_word(m, r, 0x0080u);
    push_word(m, r, 0x0000u);
    push_word(m, r, 0x001Cu);
    push_word(m, r, 0x0040u);
    push_word(m, r, 0x00A0u);
    push_long(m, r, 0x00138890u);
    push_long(m, r, 0x137F98u);                    /* 0x137F92 jsr $12c348 */
    if (Ea_12C348(m, r) != 0) ea_callee_bailed = 1;
    r->a[7] += 0x12u;                              /* 0x137F98 lea $12(a7),a7 */

    /* 0x137F9C move.w #$1,-(a7) ... 0x137FB8 move.l #$13889a,-(a7) */
    push_word(m, r, 0x0001u);
    push_word(m, r, 0x0000u);
    push_word(m, r, 0x0000u);
    push_word(m, r, 0x0000u);
    push_word(m, r, 0x001Cu);
    push_word(m, r, 0x0060u);
    push_word(m, r, 0x00A0u);
    push_long(m, r, 0x0013889Au);
    push_long(m, r, 0x137FC4u);                    /* 0x137FBE jsr $12c348 */
    if (Ea_12C348(m, r) != 0) ea_callee_bailed = 1;
    r->a[7] += 0x12u;                              /* 0x137FC4 lea $12(a7),a7 */

    r->a[7] += 4u;                                 /* 0x137FC8 rts */
    return 0;
}

/* ROM 0x1381DE: push the backdrop scroll records for player 1 (bit 0 of
 * A5-0x6105, gated by A5-0x842 < 0) and player 2 (bit 1, gated by A5+0x9A < 0)
 * onto the sprite ring at A5+0x1D08, one 8-word record each. */
static int s_1381de(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a0, a1, tab;
    uint16_t d0;

    if (rd16(m, a5 + 0x34FEu) != 0u) {             /* 0x1381DE tst.w ; 0x1381E2 beq */
        r->a[7] += 4u;                             /* 0x1381E6 rts */
        return 0;
    }

    /* 0x1381E8 btst.b #0,-$6105(a5) ; 0x1381EE beq.b $13823c */
    if ((rd8(m, a5 - 0x6105u) & 0x01u) != 0u) {
        /* 0x1381F2 tst.w -$842(a5) ; 0x1381F6 bge.b $13823c */
        if ((int16_t)rd16(m, a5 - 0x0842u) < 0) {
            tab = 0x00138292u;                     /* 0x1381FE lea $138292(pc),a0 */
            d0 = rd16(m, a5 - 0x07F4u);            /* 0x1381FA move.w -$7f4(a5),d0 */
            a0 = rd32(m, tab + 4u * (uint32_t)(int32_t)(int16_t)d0); /* 0x138202 */
            d0 = rd16(m, a4 + 0x36u);              /* 0x138206 move.w $36(a4),d0 */
            a0 = rd32(m, a0 + 4u * (uint32_t)(int32_t)(int16_t)d0); /* 0x13820A */
            r->a[0] = a0;
            d0 = (uint16_t)(0xFE48u - rd16(m, a4 + 0x000Cu)); /* 0x13820E/0x138212 */
            r->d[0] = set_word(r->d[0], d0);
            if (rd16(m, a5 + 0x1CF4u) != 0u) {     /* 0x138216 tst.w ; 0x13821A beq */
                a1 = rd32(m, a5 + 0x1D08u);        /* 0x13821C */
                a1 -= 2u; wr16(m, a1, 0u);         /* 0x138220 clr.w -(a1) */
                a1 -= 2u; wr16(m, a1, 0u);         /* 0x138222 */
                a1 -= 2u; wr16(m, a1, 0x0040u);    /* 0x138224 move.w #$40,-(a1) */
                a1 -= 2u; wr16(m, a1, d0);         /* 0x138228 move.w d0,-(a1) */
                a1 -= 2u; wr16(m, a1, rd16(m, a4 + 0x32u)); /* 0x13822A */
                a1 -= 2u; wr16(m, a1, 0u);         /* 0x13822E clr.w -(a1) */
                a1 -= 2u; wr16(m, a1, 0u);         /* 0x138230 */
                a1 -= 4u; wr32(m, a1, a0);         /* 0x138232 move.l a0,-(a1) */
                wr16(m, a5 + 0x1CF4u,             /* 0x138234 subq.w #$1,$1cf4 */
                     (uint16_t)(rd16(m, a5 + 0x1CF4u) - 1u));
                wr32(m, a5 + 0x1D08u, a1);         /* 0x138238 move.l a1,$1d08 */
                r->a[1] = a1;
            }
        }
    }

    /* 0x13823C btst.b #1,-$6105(a5) ; 0x138242 beq.b $138290 */
    if ((rd8(m, a5 - 0x6105u) & 0x02u) != 0u) {
        /* 0x138246 tst.w $9a(a5) ; 0x13824A bge.b $138290 */
        if ((int16_t)rd16(m, a5 + 0x009Au) < 0) {
            tab = 0x00138292u;                     /* 0x138252 lea $138292(pc),a0 */
            d0 = rd16(m, a5 + 0x00E8u);            /* 0x13824E move.w $e8(a5),d0 */
            a0 = rd32(m, tab + 4u * (uint32_t)(int32_t)(int16_t)d0); /* 0x138256 */
            d0 = rd16(m, a4 + 0x40u);              /* 0x13825A move.w $40(a4),d0 */
            a0 = rd32(m, a0 + 4u * (uint32_t)(int32_t)(int16_t)d0); /* 0x13825E */
            r->a[0] = a0;
            d0 = (uint16_t)(0xFE48u - rd16(m, a4 + 0x000Cu)); /* 0x138262/0x138266 */
            r->d[0] = set_word(r->d[0], d0);
            if (rd16(m, a5 + 0x1CF4u) != 0u) {     /* 0x13826A beq.b $138290 */
                a1 = rd32(m, a5 + 0x1D08u);        /* 0x138270 */
                a1 -= 2u; wr16(m, a1, 0u);         /* 0x138274 clr.w -(a1) */
                a1 -= 2u; wr16(m, a1, 0u);         /* 0x138276 */
                a1 -= 2u; wr16(m, a1, 0x0042u);    /* 0x138278 move.w #$42,-(a1) */
                a1 -= 2u; wr16(m, a1, d0);         /* 0x13827C move.w d0,-(a1) */
                a1 -= 2u; wr16(m, a1, rd16(m, a4 + 0x3Cu)); /* 0x13827E */
                a1 -= 2u; wr16(m, a1, 0u);         /* 0x138282 clr.w -(a1) */
                a1 -= 2u; wr16(m, a1, 0u);         /* 0x138284 */
                a1 -= 4u; wr32(m, a1, a0);         /* 0x138286 move.l a0,-(a1) */
                wr16(m, a5 + 0x1CF4u,             /* 0x138288 subq.w #$1,$1cf4 */
                     (uint16_t)(rd16(m, a5 + 0x1CF4u) - 1u));
                wr32(m, a5 + 0x1D08u, a1);         /* 0x13828C move.l a1,$1d08 */
                r->a[1] = a1;
            }
        }
    }

    r->a[7] += 4u;                                 /* 0x138290 rts */
    return 0;
}

int Ea_137368(const f3mem_t *m, f3regs_t *r)
{
    ea_callee_bailed = 0;
    uint32_t a4 = r->a[4];
    uint32_t d0;

    d0 = rd32(m, a4 + 0x1Cu);                      /* 0x137368 move.l $1c(a4),d0 */
    wr32(m, a4 + 0x14u, rd32(m, a4 + 0x14u) + d0); /* 0x13736C add.l d0,$14(a4) */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + 0xFFFFF800u); /* 0x137370 addi.l */

    d0 = rd32(m, a4 + 0x20u);                      /* 0x137378 move.l $20(a4),d0 */
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + d0); /* 0x13737C add.l d0,$18(a4) */
    wr32(m, a4 + 0x20u, rd32(m, a4 + 0x20u) + 0xFFFFF800u); /* 0x137380 addi.l */
    r->d[0] = d0;

    push_long(m, r, 0x13738Cu);                    /* 0x137388 bsr.w $137f66 */
    (void)s_137f66(m, r);
    push_long(m, r, 0x137390u);                    /* 0x13738C bsr.w $13807a */
    (void)Ea_13807A(m, r);
    push_long(m, r, 0x137394u);                    /* 0x137390 bsr.w $13836a */
    (void)Ea_13836A(m, r);
    push_long(m, r, 0x137398u);                    /* 0x137394 bsr.w $138176 */
    (void)Ea_138176(m, r);
    push_long(m, r, 0x13739Cu);                    /* 0x137398 bsr.w $1381de */
    (void)s_1381de(m, r);

    r->a[7] += 4u;                                 /* 0x13739C rts */
    return ea_callee_bailed ? -1 : 0;
}
