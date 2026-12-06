/* ROM 0x00B3F0: second half of the round-start task body, the continuation
 * after the Line-A 0xA010 pause at 0x00B3EC (so it starts with `addq.l #2,a7`
 * to drop that pause's word argument). It uploads the current player's palette
 * through 0x00D136 (which itself pauses the task at its own $A010, 0x00D18A -
 * see the capture note), rebuilds the player objects (0x0175B8), resets the
 * enemy/round block (0x0C92D2), clears the flags A5+0x1F6/0x1F7/0x1F9/0x1FB/
 * 0x1FC/0x1E0/0x1FE/0x1FF, the split-screen word A5+0x18C and the counters
 * A5+0x102/0x1B0/0x1E4/0x28A/0x28E, folds the three HUD-timer bytes
 * 0x490/0x48E/0x48F into 0x48F (clamped to 0x40), refreshes the four
 * per-player word timers at A5-0x364C/-0x35CC/-0x354C/-0x34CC from the 0x1779C
 * table, re-arms the round timers A5+0x1B4/0x1B6 and 0x1B8..0x1BE from the
 * stage record *(A5+0x154)+0xC (or from table 0x00EBAC when A5+0xF8 equals
 * A5+0x1E2), takes the record bytes +0xE/+0xD into A5+0x1C8/0x1CC (and clears
 * 0x1CA), runs 0x043378 and, on the A5+0x203 path, sets 0x4081FB, forces the
 * two player timers to 0xFFFF and draws the block list selected by
 * ((A5+0x104 - 1) / 6) % 6 from table 0x01006C through 0x00636A. It always
 * ends with 0x00B616 (pick the 6-byte 0xAA2D8 row matching A5+0xF6/0xF8 into
 * A5+0x209) and the rts at 0x00B5C6.
 *
 * Capture note: 0x00D136 pauses the task for one frame at 0x00D18A, so a pair
 * taken from 0x00B3F0 to the rts would span a frame and contain a whole frame
 * of unrelated writes. The captures therefore skip that pause
 * (F3_REMASK=00D18A, which steps over the trap and leaves SP as the RTE would),
 * and this translation continues with the callee's own tail 0x00D18E..0x00D1EA
 * from where Bb_00D136 stops. The 21 pairs are seven inj.py variants
 * (inj.py 00B3F0 P_play2500 01B6E0 N=3 MAXF=60 F3_EXIT=00B5C6
 * F3_INJECT_ABORT=1 F3_NOIRQ=1 F3_REMASK=00D18A) concatenated: plain,
 * F3_POKE8=408203=01, F3_POKE32=4081E2=00010000, both, F3_POKE8=40848F=60,
 * 40ED44=E2,40ED45=FF,40ED46=08 with F3_POKE32=408348=12345678, F3_POKE8=
 * 404D95=03 with F3_POKE32=408348=12345678, and F3_POKE8=4080F6=00,4080F7=02,
 * 4080F8=00,4080F9=04 (the 0x00B616 row match); they cover both sides of every
 * branch here except the Line-A $A011 print path at 0x00D1D6.
 *
 * Fixed (full-register check): the capture (F3_EXIT=00B5C6 F3_EXITPC=1) stops
 * AT the rts 0x00B5C6, so the return-address pop is not part of the pair
 * (A7 = entry SP + 2 from the initial addq.l #2,a7). */
#include "bb_auto.h"

/* ROM 0x00385A: clear the 0x4000 longs at 0x630000 (above the captured gfx
 * window); D0/D1/A0 are loaded for the loop and put back by the movem. */
static void h_00385A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x00630000u;                  /* 0x00385E lea $630000.l,a0 */
    int i;

    for (i = 0x4000; i > 0; i--) {              /* 0x003864 move.w #$3fff ; dbra */
        wr32(m, a0, 0u);                        /* 0x00386A move.l d1,(a0)+ */
        a0 += 4u;
    }
    r->a[7] += 4u;                              /* 0x003874 rts */
}

/* ROM 0x00B616 (not translated in src yet): scan the 6-byte ROM rows at
 * 0x00AA2D8 for the first one whose word 0 is A5+0xF6 and word 2 is A5+0xF8
 * (word 0 == 0 ends the table) and copy its byte +5 to A5+0x209; A5+0x208 and
 * A5+0x209 are cleared first. D0/D1 low words = A5+0xF6/A5+0xF8, D2 = the row's
 * word 0, A0 = the row reached. */
static void h_00B616(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0 = 0x000AA2D8u;
    uint16_t d0w, d1w, w;

    d0w = rd16(m, a5 + 0x00F6u);                   /* 0x00B61C move.w $f6(a5),d0 */
    r->d[0] = set_word(r->d[0], d0w);
    d1w = rd16(m, a5 + 0x00F8u);                   /* 0x00B620 move.w $f8(a5),d1 */
    r->d[1] = set_word(r->d[1], d1w);
    wr8(m, a5 + 0x0209u, 0u);                      /* 0x00B624 clr.b $209(a5) */
    wr8(m, a5 + 0x0208u, 0u);                      /* 0x00B628 clr.b $208(a5) */
    for (;;) {
        w = rd16(m, a0);                           /* 0x00B62C move.w (a0),d2 */
        r->d[2] = set_word(r->d[2], w);
        if (w == 0u)                               /* 0x00B62E beq.b $b648 */
            break;
        if (w != d0w ||                            /* 0x00B630 cmp.w d2,d0 ; bne.b */
            rd16(m, a0 + 2u) != d1w) {             /* 0x00B634 cmp.w $2(a0),d1 ; bne.b */
            a0 += 6u;                              /* 0x00B642 adda.w #$6,a0 */
            continue;
        }
        wr8(m, a5 + 0x0209u, rd8(m, a0 + 5u));     /* 0x00B63A move.b $5(a0),$209(a5) */
        break;
    }
    r->a[0] = a0;                                  /* A0 = the row reached */
    r->a[7] += 4u;                                 /* 0x00B648 rts */
}

/* 0x00B45A/0x00B46C/0x00B47E/0x00B490: word from the absolute 0x1779C table,
 * indexed by the sign-extended low word of D0 and scaled by 2. */
static uint16_t timer_word(const f3mem_t *m, uint32_t d0)
{
    return rd16(m, 0x0001779Cu + (uint32_t)(int32_t)(int16_t)(d0 & 0xFFFFu) * 2u);
}

int Bb_00B3F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0, d0, d0w;

    r->a[7] += 2u;                                 /* 0x00B3F0 addq.l #$2,a7 */
    push_long(m, r, 0x0000B3F6u);                  /* 0x00B3F2 bsr.w $d136 */
    if (Bb_00D136(m, r) < 0)
        return -1;
    /* 0x00D18E-0x00D1EA: the rest of 0x00D136 after its $A010 pause, which is
     * where Bb_00D136 stops (SP = the pause word 1 pushed at 0x00D186). */
    r->a[7] += 2u;                                 /* 0x00D18E addq.l #$2,a7 */
    if (rd8(m, a5 - 0x326Bu) != 3u) {              /* 0x00D190 cmpi.b #$3 ; 0x00D196 beq */
        wr32(m, a5 + 0x0348u, r->a[1]);            /* 0x00D198 move.l a1,$348(a5) */
        wr32(m, a5 + 0x034Cu, r->a[3]);            /* 0x00D19C move.l a3,$34c(a5) */
        if (rd8(m, a5 + 0x0205u) != 0u &&          /* 0x00D1A0 tst.b $205(a5) ; beq */
            (rd8(m, a5 - 0x326Bu) == 2u &&         /* 0x00D1A6 cmpi.b #$2 ; bne */
             rd8(m, a5 - 0x3268u) != 0u)) {        /* 0x00D1AE tst.b -$3268(a5) ; beq */
            /* 0x00D1D6-0x00D1E8: move.w #$6,-(a7) ; move.w #$1,-(a7) ;
             * pea.l $1c9d8.l ; dc.w $a011 ; addq.l #$8,a7
             * (Line-A $A011 print job; no capture reaches it, not counted) */
            return -1;
        }
    }
    push_long(m, r, 0x0000D1BAu);                  /* 0x00D1B4 jsr $385a.l */
    h_00385A(m, r);
    push_long(m, r, r->a[1]);                      /* 0x00D1BA pea.l (a1) */
    push_word(m, r, 0u);                           /* 0x00D1BC move.w #$0,-(a7) */
    push_word(m, r, 2u);                           /* 0x00D1C0 move.w #$2,-(a7) */
    push_word(m, r, 0u);                           /* 0x00D1C4 move.w #$0,-(a7) */
    push_long(m, r, 0x0000D1CEu);                  /* 0x00D1C8 jsr $1c24.l */
    if (Bb_001C24(m, r) < 0)
        return -1;
    r->a[7] += 0x0Au;                              /* 0x00D1CE lea.l $a(a7),a7 */
    r->a[7] += 4u;                                 /* 0x00D1EA rts (back to 0x00B3F6) */

    push_long(m, r, 0x0000B3FCu);                  /* 0x00B3F6 jsr $175b8.l */
    if (Bb_0175B8(m, r) < 0)
        return -1;
    push_long(m, r, 0x0000B402u);                  /* 0x00B3FC jsr $c92d2.l */
    if (Bb_0C92D2(m, r) < 0)
        return -1;

    wr8(m, a5 + 0x01F6u, 0u);                      /* 0x00B402 move.b #$0,$1f6(a5) */
    wr8(m, a5 + 0x01F7u, 0u);                      /* 0x00B408 move.b #$0,$1f7(a5) */
    wr16(m, a5 + 0x018Cu, 0u);                     /* 0x00B40E move.w #$0,$18c(a5) */
    wr16(m, a5 + 0x0102u, 0u);                     /* 0x00B414 move.w #$0,$102(a5) */
    wr8(m, a5 + 0x01FBu, 0u);                      /* 0x00B41A clr.b $1fb(a5) */
    push_long(m, r, 0x0000B422u);                  /* 0x00B41E bsr.w $d49a */
    if (Bb_00D49A(m, r) < 0)
        return -1;
    /* 0x00D49A's `moveq #$1,d1` clears D1's high word; the accepted 0x00D49A
     * model (src/bb_00D49A.c) keeps it, so clear it here as the ROM does. */
    r->d[1] &= 0x0000FFFFu;
    wr8(m, a5 + 0x01F9u, 0u);                      /* 0x00B422 move.b #$0,$1f9(a5) */

    /* 0x00B428-0x00B44C: fold the three HUD-timer bytes into A5+0x48F */
    d0 = set_word(r->d[0], rd8(m, a5 + 0x0490u));  /* 0x00B428 move.b $490(a5),d0 */
    d0 = set_word(d0, (uint16_t)((d0 & 0xFFu) + rd8(m, a5 + 0x048Eu))); /* 0x00B42C */
    d0 = set_word(d0, (uint16_t)((d0 & 0xFFu) + rd8(m, a5 + 0x048Fu))); /* 0x00B430 */
    d0 = set_word(d0, (uint16_t)(d0 & 0x00FFu));   /* 0x00B434 andi.w #$ff,d0 */
    if (!((uint16_t)(d0 - 0x40u) & 0x8000u))       /* 0x00B438 cmpi.w #$40 ; 0x00B43C bmi */
        d0 = set_word(d0, 0x0040u);                /* 0x00B43E move.w #$40,d0 */
    r->d[0] = d0;
    wr8(m, a5 + 0x048Fu, (uint8_t)d0);             /* 0x00B442 move.b d0,$48f(a5) */
    wr8(m, a5 + 0x0490u, 0u);                      /* 0x00B446 move.b #$0,$490(a5) */
    wr8(m, a5 + 0x048Eu, 0u);                      /* 0x00B44C move.b #$0,$48e(a5) */

    /* 0x00B452-0x00B490: the four per-player timers through table 0x1779C */
    d0 = set_word(r->d[0], rd16(m, a5 - 0x364Au)); /* 0x00B452 move.w -$364a(a5),d0 */
    d0 = set_word(d0, (uint16_t)(d0 + rd16(m, a5 - 0x3652u))); /* 0x00B456 add.w */
    r->d[0] = d0;
    wr16(m, a5 - 0x364Cu, timer_word(m, d0));      /* 0x00B45A move.w $1779c(d0.w*2),-$364c(a5) */
    d0 = set_word(r->d[0], rd16(m, a5 - 0x35CAu)); /* 0x00B464 */
    d0 = set_word(d0, (uint16_t)(d0 + rd16(m, a5 - 0x35D2u))); /* 0x00B468 */
    r->d[0] = d0;
    wr16(m, a5 - 0x35CCu, timer_word(m, d0));      /* 0x00B46C */
    d0 = set_word(r->d[0], rd16(m, a5 - 0x354Au)); /* 0x00B476 */
    d0 = set_word(d0, (uint16_t)(d0 + rd16(m, a5 - 0x3552u))); /* 0x00B47A */
    r->d[0] = d0;
    wr16(m, a5 - 0x354Cu, timer_word(m, d0));      /* 0x00B47E */
    d0 = set_word(r->d[0], rd16(m, a5 - 0x34CAu)); /* 0x00B488 */
    d0 = set_word(d0, (uint16_t)(d0 + rd16(m, a5 - 0x34D2u))); /* 0x00B48C */
    r->d[0] = d0;
    wr16(m, a5 - 0x34CCu, timer_word(m, d0));      /* 0x00B490 */

    push_long(m, r, 0x0000B49Eu);                  /* 0x00B49A bsr.w $b5c8 */
    if (Bb_00B5C8(m, r) < 0)
        return -1;
    wr16(m, a5 + 0x01B0u, 0u);                     /* 0x00B49E move.w #$0,$1b0(a5) */
    wr8(m, a5 + 0x01FCu, 0u);                      /* 0x00B4A4 move.b #$0,$1fc(a5) */

    a0 = rd32(m, a5 + 0x0154u);                    /* 0x00B4AA movea.l $154(a5),a0 */
    a0 = rd32(m, a0 + 0x000Cu);                    /* 0x00B4AE movea.l $c(a0),a0 */
    d0 = set_word(r->d[0], rd16(m, a5 + 0x00F8u)); /* 0x00B4B2 move.w $f8(a5),d0 */
    r->d[0] = d0;
    if ((uint16_t)d0 == rd16(m, a5 + 0x01E2u)) {   /* 0x00B4B6 cmp.w $1e2(a5),d0 ; 0x00B4BA beq */
        /* 0x00B4FE-0x00B51E: timers from table 0x00EBAC (reached when
         * A5+0xF8 == A5+0x1E2; capture F3_POKE32=4081E2=00010000) */
        wr32(m, a5 + 0x01B4u, 0u);                 /* 0x00B4FE move.l #$0,$1b4(a5) */
        d0 = set_word(r->d[0], rd16(m, a5 + 0x00F6u)); /* 0x00B506 move.w $f6(a5),d0 */
        d0 = set_word(d0, rd16(m, 0x0000EBACu
                               + (uint32_t)(int32_t)(int16_t)(d0 & 0xFFFFu) * 2u));
                                                   /* 0x00B50A move.w $36a0(a16,d0.w*2),d0 */
        r->d[0] = d0;
        wr16(m, a5 + 0x01B8u, (uint16_t)d0);       /* 0x00B510 move.w d0,$1b8(a5) */
        wr16(m, a5 + 0x01BAu, (uint16_t)d0);       /* 0x00B514 */
        wr16(m, a5 + 0x01BCu, (uint16_t)d0);       /* 0x00B518 */
        wr16(m, a5 + 0x01BEu, (uint16_t)d0);       /* 0x00B51C */
    } else {
        /* 0x00B4BC-0x00B4FC: the stage record's +0xB/+0xC bytes x 60 */
        d0 = set_word(0u, rd8(m, a0 + 0x0Bu));     /* 0x00B4BC moveq #$0,d0 ; move.b $b(a0),d0 */
        d0w = (uint16_t)((d0 & 0xFFu) + rd8(m, a5 + 0x6D44u));
        if (d0w > 0x00FFu)                         /* 0x00B4C2 add.b $6d44(a5),d0 ; bcc */
            d0 = set_word(0u, rd8(m, a0 + 0x0Bu)); /* 0x00B4C8 move.b $b(a0),d0 */
        else
            d0 = set_word(0u, d0w);
        d0 = (uint32_t)(uint16_t)(d0 & 0xFFFFu) * 0x003Cu; /* 0x00B4CC mulu.w #$3c,d0 */
        r->d[0] = d0;
        wr16(m, a5 + 0x01B4u, (uint16_t)d0);       /* 0x00B4D0 move.w d0,$1b4(a5) */
        wr16(m, a5 + 0x01B6u, (uint16_t)d0);       /* 0x00B4D4 move.w d0,$1b6(a5) */
        d0 = set_word(0u, rd8(m, a0 + 0x0Cu));     /* 0x00B4D8 moveq #$0,d0 ; move.b $c(a0),d0 */
        d0w = (uint16_t)((d0 & 0xFFu) + rd8(m, a5 + 0x6D45u));
        if (d0w > 0x00FFu)                         /* 0x00B4DE add.b $6d45(a5),d0 ; bcc */
            d0 = set_word(0u, rd8(m, a0 + 0x0Cu)); /* 0x00B4E4 move.b $c(a0),d0 */
        else
            d0 = set_word(0u, d0w);
        /* 0x00B4E8 muls.w #$3c,d0: the low word (0x00xx) is positive here */
        d0 = (uint32_t)(int32_t)((int16_t)(d0 & 0xFFFFu) * 0x3C);
        r->d[0] = d0;
        wr16(m, a5 + 0x01B8u, (uint16_t)d0);       /* 0x00B4EC move.w d0,$1b8(a5) */
        wr16(m, a5 + 0x01BAu, (uint16_t)d0);       /* 0x00B4F0 */
        wr16(m, a5 + 0x01BCu, (uint16_t)d0);       /* 0x00B4F4 */
        wr16(m, a5 + 0x01BEu, (uint16_t)d0);       /* 0x00B4F8 */
    }

    /* 0x00B520-0x00B550 */
    d0 = (r->d[0] & 0xFFFFFF00u) | rd8(m, a5 + 0x6D46u); /* 0x00B520 move.b $6d46(a5),d0 */
    a0 = rd32(m, a5 + 0x0154u);                    /* 0x00B524 movea.l $154(a5),a0 */
    a0 = rd32(m, a0 + 0x000Cu);                    /* 0x00B528 movea.l $c(a0),a0 */
    d0 = (d0 & 0xFFFFFF00u) | (uint8_t)((d0 & 0xFFu) + rd8(m, a0 + 0x0Eu)); /* 0x00B52C add.b */
    d0 = set_word(d0, (uint16_t)(int16_t)(int8_t)d0); /* 0x00B530 ext.w d0 */
    if ((int16_t)(uint16_t)d0 >= 7)                /* 0x00B532 cmpi.w #$7 ; 0x00B536 bmi */
        d0 = set_word(d0, 0x0007u);                /* 0x00B538 move.w #$7,d0 */
    r->d[0] = d0;
    wr16(m, a5 + 0x01C8u, (uint16_t)d0);           /* 0x00B53C move.w d0,$1c8(a5) */
    d0 = (uint32_t)(uint16_t)rd8(m, a0 + 0x0Du);   /* 0x00B540 moveq #$0,d0 ; 0x00B542 move.b $d(a0),d0 */
    d0 = (uint32_t)(uint16_t)((uint16_t)d0 * 0x003Cu); /* 0x00B546 mulu.w #$3c,d0 */
    r->d[0] = d0;
    wr16(m, a5 + 0x01CCu, (uint16_t)d0);           /* 0x00B54A move.w d0,$1cc(a5) */
    wr16(m, a5 + 0x01CAu, 0u);                     /* 0x00B54E move.w #$0,$1ca(a5) */

    push_long(m, r, 0x0000B55Au);                  /* 0x00B554 jsr $43378.l */
    if (Bb_043378(m, r) < 0)
        return -1;
    wr8(m, a5 + 0x01FEu, 0u);                      /* 0x00B55A move.b #$0,$1fe(a5) */
    wr8(m, a5 + 0x01FFu, 0u);                      /* 0x00B560 move.b #$0,$1ff(a5) */
    wr8(m, a5 + 0x01E0u, 0u);                      /* 0x00B566 move.b #$0,$1e0(a5) */
    wr16(m, a5 + 0x01E4u, 0u);                     /* 0x00B56C move.w #$0,$1e4(a5) */
    wr32(m, a5 + 0x028Au, 0u);                     /* 0x00B572 move.l #$0,$28a(a5) */
    wr32(m, a5 + 0x028Eu, 0u);                     /* 0x00B57A move.l #$0,$28e(a5) */

    if (rd8(m, a5 + 0x0203u) != 0u) {              /* 0x00B582 tst.b $203(a5) ; 0x00B586 beq */
        push_long(m, r, 0x0000B58Eu);              /* 0x00B588 jsr $b0a10.l */
        if (Bb_0B0A10(m, r) < 0)
            return -1;
        wr8(m, 0x004081FBu, 0xFFu);                /* 0x00B58E st.b $4081fb.l */
        wr16(m, a5 - 0x364Cu, 0xFFFFu);            /* 0x00B594 move.w #$ffff,-$364c(a5) */
        wr16(m, a5 - 0x35CCu, 0xFFFFu);            /* 0x00B59A move.w #$ffff,-$35cc(a5) */
        /* 0x00B5A0-0x00B5B0: (A5+0x104 - 1) / 6, the remainder selects a block
         * list at 0x01006C */
        d0 = set_word(r->d[0], rd16(m, a5 + 0x0104u)); /* 0x00B5A0 move.w $104(a5),d0 */
        d0 = set_word(d0, (uint16_t)(d0 - 1u));    /* 0x00B5A4 subq.w #$1,d0 */
        d0 = d0 & 0xFFFFu;                         /* 0x00B5A6 andi.l #$ffff,d0 */
        d0 = ((d0 % 6u) << 16) | (d0 / 6u);        /* 0x00B5AC divu.w #$6,d0 */
        d0 = (d0 << 16) | (d0 >> 16);              /* 0x00B5B0 swap d0 */
        r->d[0] = d0;
        d0w = d0 & 0xFFFFu;                        /* the divu remainder */
        push_long(m, r, rd32(m, 0x0001006Cu
                             + (uint32_t)(int32_t)(int16_t)d0w * 4u)); /* 0x00B5B2 */
        push_long(m, r, 0x0000B5BEu);              /* 0x00B5B8 jsr $636a.l */
        if (Bb_00636A(m, r) < 0)
            return -1;
        r->a[7] += 4u;                             /* 0x00B5BE adda.w #$4,a7 */
    }

    push_long(m, r, 0x0000B5C6u);                  /* 0x00B5C2 bsr.w $b616 */
    h_00B616(m, r);

    /* 0x00B5C6 rts: the capture's post state is taken at the rts itself, so the
     * return-address pop is not part of the pair. */
    return 0;
}
