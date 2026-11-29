/* ROM 0x0A667E: per-frame body of the "hotspot cursor box" task.
 *
 *   0A667E  clr.w -$ad4(a5)                     ; re-arm the 0x0A6A7C pass
 *   0A6682  trap #5                             ; yield to the next frame
 *   0A6684  if (A5-0x6105 bit 0)                    ; player 1 object list
 *             for d6 = word[A5-0x73A] down to 0:
 *               a2 = long[A5-0x736 + 4i]        ; d0/d1 = a2+8 / a2+0xC
 *               0x0A6776(d0, d1, d4 = 0, d5 = 0x4077BE, a2)
 *   0A66B2  if (A5-0x6105 bit 1)                    ; player 2 object list
 *             same with A5+0x1A2 / A5+0x1A6, d5 = 0x40809A, d4 = 1
 *   0A66E0  0x0A6A7C                                ; 96-slot box recentre
 *   0A66E4  jsr 0x004356                            ; nearest-entity flags
 *   0A66EA  bra 0A6682                              ; the task never returns
 *
 * The capture enters after the TRAP #5 (0x0A6684) and stops at the loop-back
 * 0x0A66EA, so A7 is left at the entry value here (there is no rts).
 */
#include "ea_auto.h"

/* 0x0042FA: distance from (D0.w, D1.w) to the nearest live entity of the 16
 * 0x100-byte slots at A5-0x6070 (long +0 non-zero, word +0x56 > 0,
 * |word[+0x4A] - D1| <= 0x20), keeping only the sign D6 asks for; returns
 * D0 = distance or 0x7FFF. D2-D7 are saved and restored. */
static void h_0042FA(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t a0 = a5 - 0x6070u;                    /* 0x004302 lea.l -$6070(a5),a0 */
    uint32_t d2 = r->d[2], d3 = r->d[3], d4 = r->d[4], d5 = r->d[5], d6 = r->d[6];
    uint16_t d7 = 0x000Fu;                         /* 0x004306 move.w #$f,d7 */
    uint16_t d0w = (uint16_t)r->d[0], d1w = (uint16_t)r->d[1];

    d2 = set_word(d2, 0x7FFFu);                    /* 0x0042FE move.w #$7fff,d2 */
    for (;;) {
        if (rd32(m, a0) != 0u) {                   /* 0x00430A tst.l (a0) ; beq */
            if ((int16_t)rd16(m, a0 + 0x56u) > 0) { /* 0x00430E tst.w $56(a0) ; ble */
                d3 = set_word(d3, (uint16_t)(rd16(m, a0 + 0x4Au) - d1w)); /* 0x004314/0x004318 */
                if ((int16_t)(uint16_t)d3 <= 0) {   /* 0x00431A bgt */
                    d3 = set_word(d3, (uint16_t)(-(uint16_t)d3));   /* 0x00431C neg.w */
                    if ((int16_t)(uint16_t)d3 <= 0x20) {            /* 0x00431E cmpi.w #$20 ; bgt */
                        d3 = set_word(d3, (uint16_t)(rd16(m, a0 + 0x46u) - d0w)); /* 0x004324/0x004328 */
                        d4 = set_word(d4, (uint16_t)d3);            /* 0x00432A move.w d3,d4 */
                        if ((int16_t)(uint16_t)d3 >= 0) {           /* 0x00432C bge.b $4336 */
                            if ((int16_t)(uint16_t)d6 <= 0) {       /* 0x004336 tst.w d6 ; bgt */
                                d5 = set_word(d5, (uint16_t)d2);    /* 0x00433A move.w d2,d5 */
                                if ((int16_t)(uint16_t)d5 < 0)      /* 0x00433C bge.b $4340 */
                                    d5 = set_word(d5, (uint16_t)(-(uint16_t)d5));
                                if ((int16_t)(uint16_t)d4 < (int16_t)(uint16_t)d5) /* 0x004340 cmp+bge */
                                    d2 = set_word(d2, (uint16_t)d3); /* 0x004344 move.w d3,d2 */
                            }
                        } else {
                            d4 = set_word(d4, (uint16_t)(-(uint16_t)d4)); /* 0x00432E neg.w d4 */
                            if ((int16_t)(uint16_t)d6 != 0) {           /* 0x004330 tst.w d6 ; beq */
                                d5 = set_word(d5, (uint16_t)d2);        /* 0x00433A */
                                if ((int16_t)(uint16_t)d5 < 0)          /* 0x00433C */
                                    d5 = set_word(d5, (uint16_t)(-(uint16_t)d5));
                                if ((int16_t)(uint16_t)d4 < (int16_t)(uint16_t)d5) /* 0x004340 */
                                    d2 = set_word(d2, (uint16_t)d3);    /* 0x004344 */
                            }
                        }
                    }
                }
            }
        }
        a0 += 0x100u;                              /* 0x004346 lea.l $100(a0),a0 */
        d7 = (uint16_t)(d7 - 1u);                  /* 0x00434A dbra d7,$430a */
        if (d7 == 0xFFFFu)
            break;
    }
    r->d[0] = set_word(r->d[0], (uint16_t)d2);     /* 0x00434E move.w d2,d0 */
    r->d[2] = d2; r->d[3] = d3; r->d[4] = d4; r->d[5] = d5; r->d[6] = d6;
    r->a[0] = a0;
    /* 0x004350 movem.l (a7)+,d2-d7 */
}

/* 0x004356: for each enabled player slot (A5-0x842, A5+0x9A), if the nearest
 * entity is within 0x16, set the "near" word at +0x846. */
static void h_004356(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    if ((rd8(m, a5 - 0x6105u) & 0x01u) != 0u) {    /* 0x004356 btst.b #$0,-$6105(a5) */
        uint32_t a1 = a5 - 0x842u;                 /* 0x00435E lea.l -$842(a5),a1 */
        r->a[1] = a1;
        r->d[0] = set_word(r->d[0], rd16(m, a1 + 0xBAu)); /* 0x004362 */
        r->d[1] = set_word(r->d[1], rd16(m, a1 + 0x66u)); /* 0x004366 */
        r->d[6] = set_word(r->d[6], rd16(m, a1 + 0x6Au)); /* 0x00436A */
        push_long(m, r, 0x004370u);                /* 0x00436E bsr.b $42fa */
        h_0042FA(m, r);
        if ((int16_t)(uint16_t)r->d[0] < 0)        /* 0x004370 tst.w d0 ; bge */
            r->d[0] = set_word(r->d[0], (uint16_t)(-(uint16_t)r->d[0])); /* 0x004374 neg.w d0 */
        if ((int16_t)(uint16_t)r->d[0] <= 0x16)    /* 0x004376 cmpi.w #$16,d0 ; bgt */
            wr16(m, a1 + 0x846u, 1u);              /* 0x00437C move.w #$1,$846(a1) */
    }
    if ((rd8(m, a5 - 0x6105u) & 0x02u) != 0u) {    /* 0x004382 btst.b #$1,-$6105(a5) */
        uint32_t a1 = a5 + 0x9Au;                  /* 0x00438A lea.l $9a(a5),a1 */
        r->a[1] = a1;
        r->d[0] = set_word(r->d[0], rd16(m, a1 + 0xBAu)); /* 0x00438E */
        r->d[1] = set_word(r->d[1], rd16(m, a1 + 0x66u)); /* 0x004392 */
        r->d[6] = set_word(r->d[6], rd16(m, a1 + 0x6Au)); /* 0x004396 */
        push_long(m, r, 0x00439Cu);                /* 0x00439A bsr.w $42fa */
        h_0042FA(m, r);
        if ((int16_t)(uint16_t)r->d[0] < 0)        /* 0x00439E tst.w d0 ; bge */
            r->d[0] = set_word(r->d[0], (uint16_t)(-(uint16_t)r->d[0])); /* 0x0043A2 neg.w d0 */
        if ((int16_t)(uint16_t)r->d[0] <= 0x16)    /* 0x0043A4 cmpi.w #$16 ; bgt */
            wr16(m, a1 + 0x846u, 1u);              /* 0x0043AA move.w #$1,$846(a1) */
    }
    /* 0x0043B0 rts */
}

/* 0x0A6A7C: recentre the 96 box slots at A5-0x1568 (0x18-byte stride) on the
 * A5-0x1C94 camera and repaint their +0x10 flag bits. Gated by A5-0xAD4. */
static void h_0A6A7C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t a0, d0;
    uint16_t d7;

    if ((int16_t)rd16(m, a5 - 0xAD4u) >= 0)        /* 0x0A6A7C tst.w -$ad4(a5) ; bge.b $a6acc */
        return;
    wr16(m, a5 - 0xAD4u, 0u);                      /* 0x0A6A82 clr.w -$ad4(a5) */
    a0 = a5 - 0x1568u;                             /* 0x0A6A86 lea.l -$1568(a5),a0 */
    for (d7 = 0x005Fu;; d7--) {                    /* 0x0A6A8A moveq #$5f,d7 */
        wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) & 0xFDu)); /* 0x0A6A8C bclr #1 */
        d0 = set_word(0u, rd16(m, a0 + 2u));       /* 0x0A6A92 */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a0)));  /* 0x0A6A96 sub.w (a0),d0 */
        d0 = set_word(d0, (uint16_t)((int16_t)(uint16_t)d0 >> 1));  /* 0x0A6A98 asr.w #1 */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a0)));  /* 0x0A6A9A */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BC4u))); /* 0x0A6A9C */
        if ((int16_t)(uint16_t)d0 > 0xA0)          /* 0x0A6AA0 cmpi.w #$a0 ; ble */
            wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) | 0x02u)); /* 0x0A6AA6 bset #1 */
        wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) | 0x04u));     /* 0x0A6AAC bset #2 */
        wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) & 0xFEu));     /* 0x0A6AB2 bclr #0 */
        wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) | 0x10u));     /* 0x0A6AB8 bset #4 */
        wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) | 0x20u));     /* 0x0A6ABE bset #5 */
        a0 += 0x18u;                               /* 0x0A6AC4 lea.l $18(a0),a0 */
        if (d7 == 0u)                              /* 0x0A6AC8 dbra d7,$a6a8c */
            break;
    }
    r->d[0] = d0;
    r->a[0] = a0;
    /* 0x0A6ACC rts */
}

int Ea_0A667E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t a3;
    uint16_t d6;

    wr16(m, a5 - 0x0AD4u, 0u);                     /* 0x0A667E clr.w -$ad4(a5) */
    /* 0x0A6682 trap #5 : yields to the next frame (the captured range starts
     * at 0x0A6684, which is where the kernel resumes the task) */

    if ((rd8(m, a5 - 0x6105u) & 0x01u) != 0u) {    /* 0x0A6684 btst.b #$0,-$6105(a5) */
        d6 = rd16(m, a5 - 0x73Au);                 /* 0x0A668C move.w -$73a(a5),d6 */
        if ((int16_t)d6 >= 0) {                    /* 0x0A6690 blt.b */
            a3 = a5 - 0x736u;                      /* 0x0A6692 lea.l -$736(a5),a3 */
            r->d[5] = 0x004077BEu;                 /* 0x0A6696 move.l #$4077be,d5 */
            for (;;) {
                r->a[2] = rd32(m, a3);             /* 0x0A669C movea.l (a3)+,a2 */
                a3 += 4u;
                r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 8u));  /* 0x0A669E */
                r->d[1] = set_word(r->d[1], rd16(m, r->a[2] + 12u)); /* 0x0A66A2 */
                r->d[4] = set_word(r->d[4], 0u);   /* 0x0A66A6 move.w #$0,d4 */
                push_long(m, r, 0x0A66AEu);        /* 0x0A66AA bsr.w $a6776 */
                (void)Ea_0A6776(m, r);
                d6 = (uint16_t)(d6 - 1u);          /* 0x0A66AE dbra d6,$a669c */
                if (d6 == 0xFFFFu)
                    break;
            }
            r->a[3] = a3;
        }
        r->d[6] = set_word(r->d[6], d6);
    }

    if ((rd8(m, a5 - 0x6105u) & 0x02u) != 0u) {    /* 0x0A66B2 btst.b #$1,-$6105(a5) */
        d6 = rd16(m, a5 + 0x1A2u);                 /* 0x0A66BA move.w $1a2(a5),d6 */
        if ((int16_t)d6 >= 0) {                    /* 0x0A66BE blt.b */
            a3 = a5 + 0x1A6u;                      /* 0x0A66C0 lea.l $1a6(a5),a3 */
            r->d[5] = 0x0040809Au;                 /* 0x0A66C4 move.l #$40809a,d5 */
            for (;;) {
                r->a[2] = rd32(m, a3);             /* 0x0A66CA movea.l (a3)+,a2 */
                a3 += 4u;
                r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 8u));  /* 0x0A66CC */
                r->d[1] = set_word(r->d[1], rd16(m, r->a[2] + 12u)); /* 0x0A66D0 */
                r->d[4] = set_word(r->d[4], 1u);   /* 0x0A66D4 move.w #$1,d4 */
                push_long(m, r, 0x0A66DCu);        /* 0x0A66D8 bsr.w $a6776 */
                (void)Ea_0A6776(m, r);
                d6 = (uint16_t)(d6 - 1u);          /* 0x0A66DC dbra d6,$a66ca */
                if (d6 == 0xFFFFu)
                    break;
            }
            r->a[3] = a3;
        }
        r->d[6] = set_word(r->d[6], d6);
    }

    push_long(m, r, 0x0A66E4u);                    /* 0x0A66E0 bsr.w $a6a7c */
    h_0A6A7C(m, r);
    push_long(m, r, 0x0A66EAu);                    /* 0x0A66E4 jsr $4356.l */
    h_004356(m, r);
    /* 0x0A66EA bra.b $a6682 : back to the TRAP #5, A7 is left as the capture
     * has it (the task never returns) */
    return 0;
}
