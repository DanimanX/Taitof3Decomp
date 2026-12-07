/* ROM 0x13735C: object tick of a falling enemy: play sound command 0xA2, add
 * the 32-bit velocities at A4+0x1C / A4+0x20 to the positions at A4+0x14 /
 * A4+0x18, subtract 0x800 of gravity from both velocities, then run the five
 * visual helpers: 0x137F66 (two 0x12C348 text sprites), 0x13807A (four-record
 * sprite queue), 0x13836A (A4+0x26 ring index mod 4), 0x138176 (explosion
 * descriptor) and 0x1381DE (two descriptor pushes driven by the A5-0x6105
 * bits and the A5-ROM pointer table).
 *
 *   13735C  move.w #$a2,-(a7) ; jsr $2f3a.l ; addq.l #$2,a7
 *   137368  d0 = long A4+0x1C ; add.l d0,A4+0x14 ; addi.l #-$800,A4+0x1C
 *   137378  d0 = long A4+0x20 ; add.l d0,A4+0x18 ; addi.l #-$800,A4+0x20
 *   137388  bsr $137F66 ; bsr $13807A ; bsr $13836A ; bsr $138176 ; bsr $1381DE
 *   13739C  rts
 *
 * The entry is a task function (table entry 0x136DA8) entered with A4 = the
 * object; 0x13735A rts above it belongs to the previous routine. The two
 * helpers not yet in ea_auto.h are translated here as static helpers. */
#include "ea_auto.h"

/* Set when a callee reached from a helper could not finish: the entry then reports the bail. */
static int ea_callee_bailed;

/* ROM 0x137F66: two 0x12C348 text-sprite calls (strings 0x138890 / 0x13889A,
 * arg long first, then seven words; 18 bytes of arguments). A5+0x34FE set
 * turns it into a bare rts. Saves/restores nothing itself. */
static void s_137F66(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t base = r->a[7];                       /* return address pushed by bsr */

    if (rd16(m, a5 + 0x34FEu) != 0u) {             /* 0x137F66 tst.w $34fe(a5) */
        r->a[7] = base + 4u;                       /* 0x137F6E rts */
        return;
    }

    push_word(m, r, 0x0001u);                      /* 0x137F70 move.w #$1,-(a7) */
    push_word(m, r, 0x0000u);                      /* 0x137F74 */
    push_word(m, r, 0x0080u);                      /* 0x137F78 */
    push_word(m, r, 0x0000u);                      /* 0x137F7C */
    push_word(m, r, 0x001Cu);                      /* 0x137F80 */
    push_word(m, r, 0x0040u);                      /* 0x137F84 */
    push_word(m, r, 0x00A0u);                      /* 0x137F88 */
    push_long(m, r, 0x00138890u);                  /* 0x137F8C move.l #$138890,-(a7) */
    push_long(m, r, 0x00137F98u);                  /* 0x137F92 jsr $12c348.l */
    if (Ea_12C348(m, r) != 0) ea_callee_bailed = 1;
    r->a[7] = base;                                /* 0x137F98 lea.l $12(a7),a7 */

    push_word(m, r, 0x0001u);                      /* 0x137F9C move.w #$1,-(a7) */
    push_word(m, r, 0x0000u);                      /* 0x137FA0 */
    push_word(m, r, 0x0000u);                      /* 0x137FA4 */
    push_word(m, r, 0x0000u);                      /* 0x137FA8 */
    push_word(m, r, 0x001Cu);                      /* 0x137FAC */
    push_word(m, r, 0x0060u);                      /* 0x137FB0 */
    push_word(m, r, 0x00A0u);                      /* 0x137FB4 */
    push_long(m, r, 0x0013889Au);                  /* 0x137FB8 move.l #$13889a,-(a7) */
    push_long(m, r, 0x00137FC4u);                  /* 0x137FBE jsr $12c348.l */
    if (Ea_12C348(m, r) != 0) ea_callee_bailed = 1;
    r->a[7] = base;                                /* 0x137FC4 lea.l $12(a7),a7 */
    r->a[7] = base + 4u;                           /* 0x137FC8 rts */
}

/* ROM 0x1381DE: two sprite-descriptor pushes. Each block is gated by one bit
 * of the byte at A5-0x6105 and a negative word (A5-0x842 / A5+0x9A), picks a
 * descriptor with the double ROM table lookup at 0x138292, computes
 * 0xFE48 - (A4+0xC) and, while the A5+0x1CF4 count is non-zero, pushes an
 * 18-byte record on the A5+0x1D08 queue (kind 0x40 / 0x42). */
static void s_1381DE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4];
    uint32_t base = r->a[7];
    uint32_t d0, a0, a1;

    if (rd16(m, a5 + 0x34FEu) != 0u) {             /* 0x1381DE tst.w $34fe(a5) */
        r->a[7] = base + 4u;                       /* 0x1381E6 rts */
        return;
    }

    d0 = r->d[0];
    a0 = r->a[0];
    a1 = r->a[1];

    /* first block, bit 0 at A5-0x6105 and A5-0x842 negative */
    if ((rd8(m, a5 - 0x6105u) & 0x01u) != 0u      /* 0x1381E8 btst.b #$0 */
        && (int16_t)rd16(m, a5 - 0x0842u) < 0) {  /* 0x1381F2 tst.w ; bge */
        d0 = set_word(d0, rd16(m, a5 - 0x07F4u)); /* 0x1381FA move.w -$7f4(a5),d0 */
        a0 = rd32(m, 0x00138292u
                  + (uint32_t)(int32_t)(int16_t)(uint16_t)d0 * 4u); /* 0x1381FE */
        d0 = set_word(d0, rd16(m, a4 + 0x0036u)); /* 0x138206 move.w $36(a4),d0 */
        a0 = rd32(m, a0
                  + (uint32_t)(int32_t)(int16_t)(uint16_t)d0 * 4u); /* 0x13820A */
        d0 = set_word(d0, 0xFE48u);               /* 0x13820E move.w #$fe48,d0 */
        d0 = set_word(d0, (uint16_t)(d0 - rd16(m, a4 + 0x000Cu))); /* 0x138212 */
        if (rd16(m, a5 + 0x1CF4u) != 0u) {        /* 0x138216 tst.w $1cf4 */
            a1 = rd32(m, a5 + 0x1D08u);           /* 0x13821C movea.l $1d08(a5),a1 */
            a1 -= 2u; wr16(m, a1, 0u);            /* 0x138220 clr.w -(a1) */
            a1 -= 2u; wr16(m, a1, 0u);            /* 0x138222 */
            a1 -= 2u; wr16(m, a1, 0x0040u);       /* 0x138224 move.w #$40,-(a1) */
            a1 -= 2u; wr16(m, a1, (uint16_t)d0);  /* 0x138228 move.w d0,-(a1) */
            a1 -= 2u; wr16(m, a1, rd16(m, a4 + 0x0032u)); /* 0x13822A */
            a1 -= 2u; wr16(m, a1, 0u);            /* 0x13822E */
            a1 -= 2u; wr16(m, a1, 0u);            /* 0x138230 */
            a1 -= 4u; wr32(m, a1, a0);            /* 0x138232 move.l a0,-(a1) */
            wr16(m, a5 + 0x1CF4u,                 /* 0x138234 subq.w #$1,$1cf4 */
                 (uint16_t)(rd16(m, a5 + 0x1CF4u) - 1u));
            wr32(m, a5 + 0x1D08u, a1);            /* 0x138238 move.l a1,$1d08 */
        }
    }

    /* second block, bit 1 at A5-0x6105 and A5+0x9A negative */
    if ((rd8(m, a5 - 0x6105u) & 0x02u) != 0u      /* 0x13823C btst.b #$1 */
        && (int16_t)rd16(m, a5 + 0x009Au) < 0) {  /* 0x138246 tst.w ; bge */
        d0 = set_word(d0, rd16(m, a5 + 0x00E8u)); /* 0x13824E move.w $e8(a5),d0 */
        a0 = rd32(m, 0x00138292u
                  + (uint32_t)(int32_t)(int16_t)(uint16_t)d0 * 4u); /* 0x138252 */
        d0 = set_word(d0, rd16(m, a4 + 0x0040u)); /* 0x13825A move.w $40(a4),d0 */
        a0 = rd32(m, a0
                  + (uint32_t)(int32_t)(int16_t)(uint16_t)d0 * 4u); /* 0x13825E */
        d0 = set_word(d0, 0xFE48u);               /* 0x138262 move.w #$fe48,d0 */
        d0 = set_word(d0, (uint16_t)(d0 - rd16(m, a4 + 0x000Cu))); /* 0x138266 */
        if (rd16(m, a5 + 0x1CF4u) != 0u) {        /* 0x13826A tst.w $1cf4 */
            a1 = rd32(m, a5 + 0x1D08u);           /* 0x138270 movea.l $1d08(a5),a1 */
            a1 -= 2u; wr16(m, a1, 0u);            /* 0x138274 clr.w -(a1) */
            a1 -= 2u; wr16(m, a1, 0u);            /* 0x138276 */
            a1 -= 2u; wr16(m, a1, 0x0042u);       /* 0x138278 move.w #$42,-(a1) */
            a1 -= 2u; wr16(m, a1, (uint16_t)d0);  /* 0x13827C move.w d0,-(a1) */
            a1 -= 2u; wr16(m, a1, rd16(m, a4 + 0x003Cu)); /* 0x13827E */
            a1 -= 2u; wr16(m, a1, 0u);            /* 0x138282 */
            a1 -= 2u; wr16(m, a1, 0u);            /* 0x138284 */
            a1 -= 4u; wr32(m, a1, a0);            /* 0x138286 move.l a0,-(a1) */
            wr16(m, a5 + 0x1CF4u,                 /* 0x138288 subq.w #$1,$1cf4 */
                 (uint16_t)(rd16(m, a5 + 0x1CF4u) - 1u));
            wr32(m, a5 + 0x1D08u, a1);            /* 0x13828C move.l a1,$1d08 */
        }
    }

    r->d[0] = d0;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] = base + 4u;                           /* 0x138290 rts */
}

int Ea_13735C(const f3mem_t *m, f3regs_t *r)
{
    ea_callee_bailed = 0;
    uint32_t sp0 = r->a[7];
    uint32_t a4 = r->a[4];

    push_word(m, r, 0x00A2u);                      /* 0x13735C move.w #$a2,-(a7) */
    push_long(m, r, 0x00137366u);                  /* 0x137360 jsr $2f3a.l */
    (void)Ea_002F3A(m, r);
    r->a[7] = sp0;                                 /* 0x137366 addq.l #$2,a7 */

    r->d[0] = rd32(m, a4 + 0x001Cu);               /* 0x137368 move.l $1c(a4),d0 */
    wr32(m, a4 + 0x0014u,                          /* 0x13736C add.l d0,$14(a4) */
         rd32(m, a4 + 0x0014u) + r->d[0]);
    wr32(m, a4 + 0x001Cu,                          /* 0x137370 addi.l #-$800,$1c(a4) */
         rd32(m, a4 + 0x001Cu) + 0xFFFFF800u);
    r->d[0] = rd32(m, a4 + 0x0020u);               /* 0x137378 move.l $20(a4),d0 */
    wr32(m, a4 + 0x0018u,                          /* 0x13737C add.l d0,$18(a4) */
         rd32(m, a4 + 0x0018u) + r->d[0]);
    wr32(m, a4 + 0x0020u,                          /* 0x137380 addi.l #-$800,$20(a4) */
         rd32(m, a4 + 0x0020u) + 0xFFFFF800u);

    push_long(m, r, 0x0013738Cu);                  /* 0x137388 bsr.w $137f66 */
    s_137F66(m, r);
    r->a[7] = sp0;
    push_long(m, r, 0x00137390u);                  /* 0x13738C bsr.w $13807a */
    (void)Ea_13807A(m, r);
    r->a[7] = sp0;
    push_long(m, r, 0x00137394u);                  /* 0x137390 bsr.w $13836a */
    (void)Ea_13836A(m, r);
    r->a[7] = sp0;
    push_long(m, r, 0x00137398u);                  /* 0x137394 bsr.w $138176 */
    (void)Ea_138176(m, r);
    r->a[7] = sp0;
    push_long(m, r, 0x0013739Cu);                  /* 0x137398 bsr.w $1381de */
    s_1381DE(m, r);

    r->a[7] = sp0 + 4u;                            /* 0x13739C rts */
    return ea_callee_bailed ? -1 : 0;
}
