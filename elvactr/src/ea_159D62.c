/* ROM 0x159D62: one step of the elevator/stage object state machine. It
 * measures D5 = D2.w - D0.w; when the gap is >= 0x38 it just arms the 0x159808
 * script and falls into the shared epilogue at 0x159E18. Otherwise it decrements
 * D0.w, stores it at A4+0xD8, probes the word row at 0x626200+(A5-0x7EC0)
 * around index D0+0x10: 0x0B0B re-arms the 0x159808 script, 0xBBBB / 0xCBFB
 * also clear the same run at 0x626200 through 0x150F1C/0x150DF0 and set
 * A5+0x4DC8 = -1. The epilogue latches A5+0x1BC6 into A4+0xD6, clears
 * A4+0x64/0x68, puts 0x00003100 in A4+0x90 and calls 0x14F550 with the
 * A4+0x46 / A4+0x4A coordinates pushed.
 *
 *   159D62  move.w d2,d5 ; sub.w d0,d5 ; cmpi.w #$38,d5 ; blt $159d86
 *   159D6E  A4+0x1C = 0x159808 ; A4+0x20 = A4+0x34 ; clr.w A4+0x44
 *   159D82  bra $159e18
 *   159D86  subq.w #1,d0 ; A4+0xD8 = d0.w ; a0 = $626200 + (A5-0x7EC0)
 *   159D9A  d3 = d0+0x10 ; probe (a0,d3.w*2): $b0b / $bbbb / $cbfb
 *   159DC2  ($bbbb/$cbfb) clear run, A5+0x4DC8 = -1, A4+0x56 = 0x3c
 *   159DFE  ($b0b/other) A4+0x56 = 0x3c, re-arm 0x159808
 *   159E18  A4+0xD6 = A5+0x1BC6 ; A4+0x64/0x68 = 0 ; A4+0x90 = 0x3100
 *   159E2E  push A4+0x4A, A4+0x46 ; jsr $14f550 ; addq.w #4,a7 ; rts
 */
#include "ea_auto.h"

/* 0x0BD546: classify the point (D0.w,D1.w) against the object list at
 * 0x41B81C: cell test first, then a linear box scan; returns 1 or 2 for the
 * two box kinds, 0 for no hit, and leaves the original D0 when the cell test
 * said "set". The Z flag of the cell test is what 0x14F550 branches on, so
 * this returns 1 only when the following 'ble' is taken. */
static int s_bd546(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], a0, a1, d2;
    int cellset, ble;

    /* 0x0BD546 movem.w d0-d1,-(a7) ; 0x0BD54A bsr $bd516 */
    wr16(m, sp - 4u, (uint16_t)d0);
    wr16(m, sp - 2u, (uint16_t)d1);
    r->a[7] = sp - 4u;
    push_long(m, r, 0x0BD54Cu);                    /* 0x0BD54A bsr.w $bd516 */
    (void)Ea_0BD516(m, r);
    cellset = ((uint16_t)r->d[0] != 0u);           /* Z clear after ext.w d0 */

    /* 0x0BD54C movem.w (a7)+,d0-d1: a word load into a data register sign
     * extends the word into the full register. */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;
    r->d[1] = (uint32_t)(int32_t)(int16_t)(uint16_t)d1;
    r->a[7] = sp;

    if (cellset) {                                 /* 0x0BD550 bne $bd59c (rts) */
        r->a[7] = sp + 4u;
        return 1;                                  /* N=1,Z=0 -> ble taken */
    }
    if ((int16_t)rd16(m, 0x0041B818u) < 0) {       /* 0x0BD552 tst.w ; 0x0BD558 bmi */
        r->d[0] = 0u;                              /* 0x0BD59A moveq #$0,d0 */
        r->a[7] = sp + 4u;
        return 1;
    }

    /* 0x0BD55A movem.l d2/a1,-(a7) */
    d2 = r->d[2];
    a1 = r->a[1];
    r->a[7] = sp - 8u;
    wr32(m, sp - 8u, d2);
    wr32(m, sp - 4u, a1);

    r->d[2] = set_word(d2, rd16(m, 0x0041B818u));  /* 0x0BD55E move.w $41b818.l,d2 */
    r->a[1] = 0x0041B81Cu;                         /* 0x0BD564 lea.l $41b81c.l,a1 */
    ble = 1;                                       /* every exit but 1/2 takes ble */
    for (;;) {
        a0 = rd32(m, r->a[1]);                     /* 0x0BD56A movea.l (a1)+,a0 */
        r->a[1] += 4u;
        if (!((int16_t)(uint16_t)d0 < (int16_t)rd16(m, a0 + 0x0034u) ||
              (int16_t)(uint16_t)d0 > (int16_t)rd16(m, a0 + 0x0036u))) {
                                                   /* 0x0BD56C cmp2.w $34(a0),d0 ; bcs */
            if (!((int16_t)(uint16_t)d1 < (int16_t)rd16(m, a0 + 0x003Cu) ||
                  (int16_t)(uint16_t)d1 > (int16_t)rd16(m, a0 + 0x003Eu))) {
                                                   /* 0x0BD574 cmp2.w $3c(a0),d1 ; bcc */
                r->d[0] = 1u;                      /* 0x0BD5AA moveq #$1,d0 */
                ble = 0;
                break;
            }
        }
        if (rd32(m, a0 + 0x0024u) != 0u) {         /* 0x0BD57C tst.l $24(a0) ; beq */
            if (!((int16_t)(uint16_t)d0 < (int16_t)rd16(m, a0 + 0x0024u) ||
                  (int16_t)(uint16_t)d0 > (int16_t)rd16(m, a0 + 0x0026u))) {
                                                   /* 0x0BD582 cmp2.w $24(a0),d0 ; bcs */
                if (!((int16_t)(uint16_t)d1 < (int16_t)rd16(m, a0 + 0x002Cu) ||
                      (int16_t)(uint16_t)d1 > (int16_t)rd16(m, a0 + 0x002Eu))) {
                                                   /* 0x0BD58A cmp2.w $2c(a0),d1 ; bcc */
                    r->d[0] = 2u;                  /* 0x0BD5A2 moveq #$2,d0 */
                    ble = 0;
                    break;
                }
            }
        }
        /* 0x0BD592 dbra d2,$bd56a */
        if ((uint16_t)r->d[2] == 0u)
            break;
        r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - 1u));
    }
    if (ble)
        r->d[0] = 0u;                              /* 0x0BD59A moveq #$0,d0 */
    r->a[0] = a0;                                  /* A0 is not in the movem list */

    /* 0x0BD596 / 0x0BD59E / 0x0BD5A6 movem.l (a7)+,d2/a1 */
    r->d[2] = rd32(m, sp - 8u);
    r->a[1] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;
    return ble;
}

/* 0x14F550: resolve the A4+0x46/+0x4A coordinates through 0x0BD9F2, latch the
 * returned key and its four words into A4+0xBC..0xC4, then let 0x0BD546
 * classify the A4+0x46 word: A4+0xC6 gets the box pointer, or 0 on a
 * non-positive classification. */
static void s_14f550(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    int ble;

    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x004Au)); /* 0x14F550 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0046u)); /* 0x14F554 */
    push_long(m, r, 0x14F55Eu);                    /* 0x14F558 jsr $bd9f2.l */
    (void)Ea_0BD9F2(m, r);

    wr16(m, a4 + 0x00BCu, (uint16_t)r->d[0]);      /* 0x14F55E move.w d0,$bc(a4) */
    wr16(m, a4 + 0x00BEu, rd16(m, r->a[0] + 0x0000u)); /* 0x14F562 */
    wr16(m, a4 + 0x00C0u, rd16(m, r->a[0] + 0x0002u)); /* 0x14F566 */
    wr16(m, a4 + 0x00C2u, rd16(m, r->a[0] + 0x0004u)); /* 0x14F56C */
    wr16(m, a4 + 0x00C4u, rd16(m, r->a[0] + 0x0006u)); /* 0x14F572 */

    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);    /* 0x14F578 move.w d0,d1 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0046u)); /* 0x14F57A */
    push_long(m, r, 0x14F584u);                    /* 0x14F57E jsr $bd546.l */
    ble = s_bd546(m, r);
    if (ble)                                       /* 0x14F584 ble.w $14f58e */
        wr32(m, a4 + 0x00C6u, 0u);                 /* 0x14F58E */
    else
        wr32(m, a4 + 0x00C6u, r->a[0]);            /* 0x14F588 move.l a0,$c6(a4) */
    r->a[7] += 4u;                                 /* 0x14F596 rts */
}

int Ea_159D62(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0, d3;
    uint16_t w;

    /* 0x159D62 move.w d2,d5 ; sub.w d0,d5 ; cmpi.w #$38,d5 ; blt */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[2] - (uint16_t)r->d[0]));
    if ((int16_t)(uint16_t)r->d[5] < 0x38) {
        /* 0x159D86 subq.w #1,d0 ; move.w d0,$d8(a4) */
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 1u));
        d0 = r->d[0];
        wr16(m, a4 + 0x00D8u, (uint16_t)d0);

        /* 0x159D8C a0 = $626200 + (int16)(A5-0x7EC0) */
        r->a[0] = 0x00626200u;
        r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EC0u); /* ext.l d1 */
        r->a[0] += r->d[1];                        /* 0x159D98 adda.l d1,a0 */

        r->d[3] = set_word(r->d[3], (uint16_t)d0); /* 0x159D9A move.w d0,d3 */
        r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)d0 + 0x10u)); /* 0x159D9C */
        d3 = r->d[3];

        w = rd16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)(uint16_t)d3 * 2u);
                                                   /* 0x159DA0 (a0,d3.w*2) */
        if (w != 0x0B0Bu) {                        /* 0x159DA6 beq $159dfe */
            if (w == 0xBBBBu || w == 0xCBFBu) {    /* 0x159DAA / 0x159DB4 beq $159dc2 */
                /* 0x159DC2 clear the run 0x626200[D0.w .. D2.w] with 0x0B0B */
                push_word(m, r, (uint16_t)r->d[2]);
                push_word(m, r, (uint16_t)r->d[0]);
                push_long(m, r, 0x00626200u);      /* 0x159DC6 pea.l $626200.l */
                push_long(m, r, 0x159DD2u);        /* 0x159DCC jsr $150f1c.l */
                (void)Ea_150F1C(m, r);
                r->a[7] += 8u;                     /* 0x159DD2 lea.l $8(a7),a7 */

                push_word(m, r, 0x0B0Bu);
                push_word(m, r, (uint16_t)r->d[2]);
                push_word(m, r, (uint16_t)r->d[0]);
                push_long(m, r, 0x00626200u);      /* 0x159DDE pea.l $626200.l */
                push_long(m, r, 0x159DEAu);        /* 0x159DE4 jsr $150df0.l */
                (void)Ea_150DF0(m, r);
                r->a[7] += 10u;                    /* 0x159DEA lea.l $a(a7),a7 */

                wr16(m, a5 + 0x4DC8u, 0xFFFFu);    /* 0x159DEE */
                wr16(m, a4 + 0x0056u, 0x003Cu);    /* 0x159DF4 */
                goto l_159e18;                     /* 0x159DFA bra.w $159e18 */
            }
        }
        /* 0x159DFE */
        wr16(m, a4 + 0x0056u, 0x003Cu);
    } else {
        /* 0x159D6E..0x159D82 */
    }

    /* fall-through of the >= 0x38 arm and the $b0b/other arm */
    wr32(m, a4 + 0x001Cu, 0x00159808u);            /* 0x159D6E / 0x159E04 */
    r->a[0] = a4 + 0x0034u;                        /* 0x159D76 / 0x159E0C */
    wr32(m, a4 + 0x0020u, r->a[0]);                /* 0x159D7A / 0x159E10 */
    wr16(m, a4 + 0x0044u, 0u);                     /* 0x159D7E / 0x159E14 */

l_159e18:
    /* 0x159E18 */
    wr16(m, a4 + 0x00D6u, rd16(m, a5 + 0x1BC6u));
    wr32(m, a4 + 0x0064u, 0u);                     /* 0x159E1E clr.l $64(a4) */
    wr32(m, a4 + 0x0068u, 0u);                     /* 0x159E22 clr.l $68(a4) */
    wr32(m, a4 + 0x0090u, 0x00003100u);            /* 0x159E26 move.l #$3100,$90(a4) */

    push_word(m, r, rd16(m, a4 + 0x004Au));        /* 0x159E2E */
    push_word(m, r, rd16(m, a4 + 0x0046u));        /* 0x159E32 */
    push_long(m, r, 0x159E3Cu);                    /* 0x159E36 jsr $14f550.l */
    s_14f550(m, r);
    r->a[7] += 4u;                                 /* 0x159E3C addq.w #4,a7 */

    r->a[7] += 4u;                                 /* 0x159E3E rts */
    return 0;
}
