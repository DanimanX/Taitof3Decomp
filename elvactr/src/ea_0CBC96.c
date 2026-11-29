/* ROM 0x0CBC96: build one band of the 0x626230 / 0x6263D0 colour-ramp words.
 * On the first call (bit 0 of the byte at A5+0x1C84 clear) it latches the bit,
 * and if the A5+0x1C86 word is non-zero it queues one extra voice through
 * 0x00380C / 0x0032CA (the volume byte of the record at 0x7BC0 goes into the
 * two pitch slots of the request). Then D0 = A5+0x1C52 + A5+0x1BC6 - 0x5E0
 * selects, entry by entry from the signed (limit, value) pair table at 0xCBD24
 * (or 0xCBD48 when A5-0x7EC2 is set), the ramp value written to the 0xE8 words
 * at 0x626230 (incrementing) or 0x6263D0 (decrementing). */
#include "ea_auto.h"

/* Low word of a data register: .w operations leave the upper half alone. */
static uint16_t w_of(uint32_t v)
{
    return (uint16_t)v;
}

/* ROM 0x003706: slope-corrected pitch byte from A5-0x7F2A, stored at
 * A5-0x7E18. The ROM saves D0; the word at A5-0x7E1C picks the correction
 * sign. */
static void s_3706(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = rd16(m, a5 - 0x7F2Au);
    int16_t m16 = (int16_t)rd16(m, a5 - 0x7E1Au);
    uint16_t sub = (uint16_t)(d0 - 0x0020u);           /* 0x003716/0x003728 subi.w #$20 */
    int32_t s = (int32_t)(int16_t)d0 - 0x20;
    int n = (int)(sub >> 15) & 1;                      /* N of the subi.w result */
    int v = (s < -32768 || s > 32767);                 /* V of the subi.w result */
    int16_t res;

    if (rd16(m, a5 - 0x7E1Cu) != 0u) {                 /* 0x003710 tst.w ; bne */
        if (n == v) {                                  /* 0x00371A bge -> 0x373C */
            res = m16;
        } else {
            int32_t p = (int32_t)(int16_t)sub * m16;   /* 0x00371C muls.w */
            int16_t lo = (int16_t)(uint16_t)p;
            lo = (int16_t)(lo >> 8);                   /* 0x003720 asr.w #8 */
            res = (int16_t)(uint16_t)((uint16_t)lo + (uint16_t)m16); /* 0x003722 */
        }
    } else {
        if (sub == 0u || n != v) {                     /* 0x00372C ble -> 0x373C */
            res = m16;
        } else {
            int32_t p = (int32_t)(int16_t)sub * m16;   /* 0x00372E muls.w */
            int16_t lo = (int16_t)(uint16_t)p;
            lo = (int16_t)(lo >> 8);                   /* 0x003732 asr.w #8 */
            lo = (int16_t)(uint16_t)(0u - (uint16_t)lo); /* 0x003734 neg.w */
            res = (int16_t)(uint16_t)((uint16_t)lo + (uint16_t)m16); /* 0x003736 */
        }
    }
    wr8(m, a5 - 0x7E18u, (uint8_t)((uint8_t)res & 0x7Fu)); /* 0x003740/0x003744 */
    r->a[7] += 4u;                                     /* 0x00374C rts */
}

/* ROM 0x00380C: sound record for the id argument (word at 4(SP)): A0 =
 * table[id-1] + 1, or NULL when the id is out of range. Saves D0. */
static void s_380c(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    const uint16_t arg = rd16(m, sp + 4u);             /* 0x003814 move.w $8(a7),d0 */
    const uint32_t d0s = r->d[0];
    uint32_t a0;
    uint16_t d0;

    r->a[7] = sp - 4u;                                 /* 0x00380C move.l d0,-(a7) */
    wr32(m, r->a[7], d0s);
    d0 = (uint16_t)(arg - 1u);                         /* 0x003818 subq.w #1 */
    if (d0 >= rd16(m, 0x00008334u)) {                  /* 0x00381A cmp.w $8334.l ; bcc */
        a0 = 0u;                                       /* 0x00382A movea.l #$0,a0 */
    } else {
        a0 = rd32(m, 0x00007BC0u + (uint32_t)(int32_t)(int16_t)d0 * 4u); /* 0x003822 */
        a0 += 1u;                                      /* 0x003826 addq.w #$1 */
    }
    r->a[0] = a0;
    r->d[0] = rd32(m, r->a[7]);                        /* 0x003830 move.l (a7)+,d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                     /* 0x003832 rts */
}

/* ROM 0x0032CA: queue one 0x789 voice record. The word at 4(SP) is the sound
 * id, the bytes at 7(SP)/9(SP)/11(SP) are the record's +0x35 field and the two
 * pitch slots (negative = keep the record's own pitch). D0-D1/A0-A2 saved. */
static void s_32ca(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t e = r->a[7];
    const uint16_t id = rd16(m, e + 4u);
    const uint32_t d0s = r->d[0], d1s = r->d[1];
    const uint32_t a0s = r->a[0], a1s = r->a[1], a2s = r->a[2];
    uint32_t a0, a1, a2, d0;
    uint16_t d1;

    push_movem(m, r, 0x0707u);                         /* 0x0032CA movem.l d0-d1/a0-a2 */
    a0 = rd32(m, r->a[5] - 0x7EB4u);                   /* 0x0032D2 */
    a0 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)id * 4u); /* 0x0032D6 */
    a0 += 1u;                                          /* 0x0032DA adda.w #$1,a0 */
    d0 = rd8(m, a0);                                   /* 0x0032DE/0x0032E0 moveq #0 ; move.b (a0),d0 */
    d0 &= 0x007Fu;                                     /* 0x0032E2 andi.w #$7f */
    a1 = r->a[5] - 0x7EACu;                            /* 0x0032E6 lea.l -$7eac(a5),a1 */
    if (rd8(m, a1 + d0) == 0u)                         /* 0x0032EA tst.b ; beq 0x3368 */
        goto restore;

    a1 = 0x00C00000u;                                  /* 0x0032F0 lea.l $c00000.l,a1 */
    d1 = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);        /* 0x0032F6/0x0032FA lsr.w #1 */
    if ((int8_t)rd8(m, e + 9u) < 0)                    /* 0x0032FC tst.b $1d(a7) ; bpl */
        wr8(m, e + 9u, rd8(m, a0 + 1u));               /* 0x003302 move.b $1(a0),$1d(a7) */
    if ((int8_t)rd8(m, e + 11u) < 0)                   /* 0x003308 tst.b $1f(a7) ; bpl */
        wr8(m, e + 11u, rd8(m, a0 + 1u));              /* 0x00330E */

    wr16(m, r->a[5] - 0x7E1Cu, 0u);                    /* 0x003314 clr.w */
    wr16(m, r->a[5] - 0x7E1Au, 0u);                    /* 0x003318 clr.w */
    wr8(m, r->a[5] - 0x7E19u, rd8(m, e + 9u));         /* 0x00331C */
    push_long(m, r, 0x003326u);                        /* 0x003322 bsr.w $3706 */
    s_3706(m, r);
    wr8(m, e + 9u, rd8(m, r->a[5] - 0x7E18u));         /* 0x003326 */
    wr16(m, r->a[5] - 0x7E1Cu, 0u);                    /* 0x00332C clr.w */
    wr16(m, r->a[5] - 0x7E1Au, 0u);                    /* 0x003330 clr.w */
    wr8(m, r->a[5] - 0x7E19u, rd8(m, e + 11u));        /* 0x003334 */
    push_long(m, r, 0x00333Eu);                        /* 0x00333A bsr.w $3706 */
    s_3706(m, r);
    wr8(m, e + 11u, rd8(m, r->a[5] - 0x7E18u));        /* 0x00333E */

    a2 = r->a[5] - 0x7E2Cu;                            /* 0x003344 lea.l -$7e2c(a5),a2 */
    wr16(m, a2, 0x0789u);                              /* 0x003348 move.w #$789,(a2)+ */
    wr8(m, a2 + 2u, rd8(m, a0));                       /* 0x00334C move.b (a0),(a2)+ */
    wr8(m, a2 + 3u, rd8(m, e + 9u));                   /* 0x00334E */
    wr8(m, a2 + 4u, rd8(m, e + 11u));                  /* 0x003352 */
    wr8(m, a2 + 5u, rd8(m, e + 7u));                   /* 0x003356 move.b $1b(a7),(a2)+ */
    wr8(m, a2 + 6u, 0u);                               /* 0x00335A move.b #$0,(a2)+ */
    push_long(m, r, 0x003362u);                        /* 0x00335E bsr.w $2e8c */
    Ea_002E8C(m, r);
    d1 = (uint16_t)(d1 + d1);                          /* 0x003362 add.w d1,d1 */
    wr16(m, a1 + 0x480u, d1);                          /* 0x003364 */

restore:                                               /* 0x003368 movem.l (a7)+ */
    r->d[0] = d0s;
    r->d[1] = d1s;
    r->a[0] = a0s;
    r->a[1] = a1s;
    r->a[2] = a2s;
    r->a[7] += 20u;                                    /* the five saved + the rts */
}

int Ea_0CBC96(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0, a1;
    uint16_t d0, d1, d2, d3;
    uint8_t b;

    b = rd8(m, a5 + 0x1C84u);
    if ((b & 0x01u) != 0u)                             /* 0x0CBC96 btst.b #$0 ; bne */
        goto L_CBCD2;
    wr8(m, a5 + 0x1C84u, (uint8_t)(b | 0x01u));        /* 0x0CBC9E bset.b #$0 */
    if (rd16(m, a5 + 0x1C86u) == 0u)                   /* 0x0CBCA4 tst.w ; beq */
        goto L_CBCD2;

    push_word(m, r, rd16(m, a5 + 0x1C86u));            /* 0x0CBCAA move.w $1c86(a5),-(a7) */
    push_long(m, r, 0x0CBCB4u);                        /* 0x0CBCAE jsr $380c.l */
    s_380c(m, r);
    r->a[7] += 2u;                                     /* 0x0CBCB4 addq.w #$2,a7 */
    a0 = r->a[0];
    /* 0x0CBCB6 move.b $1(a0),d7 ; 0x0CBCBA ext.w d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(int16_t)(int8_t)rd8(m, a0 + 1u);
    push_word(m, r, 0u);                               /* 0x0CBCBC move.w #$0,-(a7) */
    push_word(m, r, w_of(r->d[7]));                    /* 0x0CBCC0 move.w d7,-(a7) */
    push_word(m, r, 0x0035u);                          /* 0x0CBCC2 move.w #$35,-(a7) */
    push_word(m, r, rd16(m, a5 + 0x1C86u));            /* 0x0CBCC6 move.w $1c86(a5),-(a7) */
    push_long(m, r, 0x0CBCD0u);                        /* 0x0CBCCA jsr $32ca.l */
    s_32ca(m, r);
    r->a[7] += 8u;                                     /* 0x0CBCD0 addq.l #$8,a7 */

L_CBCD2:
    /* 0x0CBCD2 move.w $1c52(a5),d0 ; 0x0CBCD6 add.w $1bc6(a5),d0 ;
     * 0x0CBCDA subi.w #$5e0,d0 ; 0x0CBCDE move.w #$e7,d1 */
    d0 = (uint16_t)(rd16(m, a5 + 0x1C52u) + rd16(m, a5 + 0x1BC6u) - 0x05E0u);
    r->d[0] = set_word(r->d[0], d0);
    d1 = 0x00E7u;
    r->d[1] = set_word(r->d[1], d1);
    if (rd16(m, a5 - 0x7EC2u) != 0u)                   /* 0x0CBCE2 tst.w ; bne.b */
        goto L_CBD04;

    /* 0x0CBCE8 lea.l $cbd24(pc),a1 ; 0x0CBCEC lea.l $626230.l,a0 */
    a1 = 0x000CBD24u;
    a0 = 0x00626230u;
    d2 = rd16(m, a1);                                  /* 0x0CBCF2 move.w (a1)+,d2 */
    d3 = rd16(m, a1 + 2u);                             /* 0x0CBCF4 move.w (a1)+,d3 */
    a1 += 4u;
    for (;;) {
        if ((int16_t)d0 >= (int16_t)d2) {              /* 0x0CBCF6 cmp.w d2,d0 ; bge */
            d2 = rd16(m, a1);                          /* 0x0CBCF2 */
            d3 = rd16(m, a1 + 2u);                     /* 0x0CBCF4 */
            a1 += 4u;
            continue;
        }
        d0 = (uint16_t)(d0 + 1u);                      /* 0x0CBCFA addq.w #$1,d0 */
        wr16(m, a0, d3);                               /* 0x0CBCFC move.w d3,(a0)+ */
        a0 += 2u;
        d1 = (uint16_t)(d1 - 1u);                      /* 0x0CBCFE dbra d1 */
        if (d1 == 0xFFFFu)
            break;
    }
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);
    r->d[2] = set_word(r->d[2], d2);
    r->d[3] = set_word(r->d[3], d3);
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                     /* 0x0CBD02 rts */
    return 0;

L_CBD04:
    /* 0x0CBD04 lea.l $cbd48(pc),a1 ; 0x0CBD08 lea.l $6263d0.l,a0 ;
     * 0x0CBD0E addi.w #$e7,d0 */
    a1 = 0x000CBD48u;
    a0 = 0x006263D0u;
    d0 = (uint16_t)(d0 + 0x00E7u);
    d2 = rd16(m, a1);                                  /* 0x0CBD12 move.w (a1)+,d2 */
    d3 = rd16(m, a1 + 2u);                             /* 0x0CBD14 move.w (a1)+,d3 */
    a1 += 4u;
    for (;;) {
        if ((int16_t)d0 < (int16_t)d2) {               /* 0x0CBD16 cmp.w d2,d0 ; blt */
            d2 = rd16(m, a1);                          /* 0x0CBD12 */
            d3 = rd16(m, a1 + 2u);                     /* 0x0CBD14 */
            a1 += 4u;
            continue;
        }
        d0 = (uint16_t)(d0 - 1u);                      /* 0x0CBD1A subq.w #$1,d0 */
        a0 -= 2u;                                      /* 0x0CBD1C move.w d3,-(a0) */
        wr16(m, a0, d3);
        d1 = (uint16_t)(d1 - 1u);                      /* 0x0CBD1E dbra d1 */
        if (d1 == 0xFFFFu)
            break;
    }
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);
    r->d[2] = set_word(r->d[2], d2);
    r->d[3] = set_word(r->d[3], d3);
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                     /* 0x0CBD22 rts */
    return 0;
}
