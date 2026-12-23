/* ROM 0x01745E: run AI check via 0x006A32, cancel to 0x016B3E if A2+1 bit 5 is set, else play sound 0x5E, set animation 0x32, and run 0x017520. */
#include "kk_auto.h"

/* ROM 0x017520: initialize dash/projectile attack state 0x32 on fighter A2 and loop until cancelled (exit at 0x016B3E). */
static int sKk_017520(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d0w;
    const int resume = r->pc == 0x017554u || r->pc == 0x0175BCu || r->pc == 0x0175C2u;
    if (r->pc == 0x0175BCu) goto after_effect;
    if (r->pc == 0x0175C2u) goto update;                            /* 0x0175C2 bra.b $17554 */
    if (resume) goto update;

    push_long(m, r, 0x00017524u);                                  /* 0x017520 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    wr32(m, a2 + 0x34u, 0u);                                       /* 0x017524 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x017528 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x01752C clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x017530 clr.l $40(a2) */
    wr16(m, a2 + 0x5Cu, 0x0003u);                                  /* 0x017534 move.w #$3,$5c(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x01753A move.w #$b,$10(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x22u));                      /* 0x017540 move.w $22(a2),$1e(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x017546 clr.w $62(a2) */
    wr16(m, a2 + 0x54u, 0u);                                       /* 0x01754A clr.w $54(a2) */
    r->d[7] = 0u;                                                  /* 0x01754E moveq #$0,d7 */

    push_long(m, r, 0x00017554u);                                  /* 0x017550 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    for (;;) {
    update:
        if (rd16(m, a2 + 0x5Eu) != 0u) {                           /* 0x017554..0x017558 tst.w $5e(a2) ; bne.b $175c4 */
            wr16(m, a2 + 0x5Cu, 0u);                               /* 0x0175C4 clr.w $5c(a2) */
            wr16(m, a2 + 0x5Eu, 0u);                               /* 0x0175C8 clr.w $5e(a2) */
            r->pc = 0x016B3Eu;
            return 0;                                              /* 0x0175CC bra.w $16b3e (tail jump, stack untouched) */
        }

        if ((uint16_t)r->d[7] == 0u) {                             /* 0x01755A..0x01755C tst.w d7 ; bne.b $17598 */
            if (rd8(m, r->a[4] + 6u) == 0u) {                      /* 0x01755E..0x017562 tst.b $6(a4) ; beq.b $175be */
                goto L_0175BE;
            }
            wr32(m, a2 + 0x34u, 0x00060000u);                      /* 0x017564 move.l #$60000,$34(a2) */
            wr32(m, a2 + 0x38u, 0xFFFFDC00u);                      /* 0x01756C move.l #$ffffdc00,$38(a2) */
            r->d[7] = 0xFFFFFFFFu;                                 /* 0x017574 moveq #$ff,d7 */

            push_long(m, r, r->d[0]);                              /* 0x017576 movem.l d0,-(a7) */
            r->d[0] = set_word(r->d[0], 0x00AAu);                  /* 0x01757A move.w #$aa,d0 */
            push_long(m, r, 0x00017584u);                          /* 0x01757E jsr $7c16.l */
            if (Kk_007C16(m, r) < 0) {
                return -1;
            }
            r->d[0] = rd32(m, r->a[7]);                            /* 0x017584 movem.l (a7)+,d0 */
            r->a[7] += 4u;

            if ((rd8(m, a2 + 0x0Cu) & 1u) != 0u) {                 /* 0x017588..0x01758E btst.b #$0,$c(a2) ; beq.b $17598 */
                wr32(m, a2 + 0x34u, (uint32_t)(0u - rd32(m, a2 + 0x34u))); /* 0x017590 neg.l $34(a2) */
                wr32(m, a2 + 0x38u, (uint32_t)(0u - rd32(m, a2 + 0x38u))); /* 0x017594 neg.l $38(a2) */
            }
        }

        if (rd32(m, a2 + 0x34u) == 0u) {                           /* 0x017598..0x01759C tst.l $34(a2) ; bne.b $175a4 */
            wr32(m, a2 + 0x38u, 0u);                               /* 0x01759E clr.l $38(a2) */
            goto L_0175BE;                                         /* 0x0175A2 bra.b $175be */
        }

        d0w = rd16(m, a2 + 0x62u);                                 /* 0x0175A4 move.w $62(a2),d0 */
        d0w &= 0x0007u;                                            /* 0x0175A8 andi.w #$7,d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w == 0u) {                                           /* 0x0175AC bne.b $175be */
            d0w = rd16(m, a2 + 0x04u);                             /* 0x0175AE move.w $4(a2),d0 */
            r->d[0] = set_word(r->d[0], d0w);
            push_long(m, r, r->d[0]);                              /* 0x0175B2 move.l d0,-(a7) */
            push_word(m, r, 0x0026u);                              /* 0x0175B4 move.w #$26,-(a7) */
            push_long(m, r, 0x000175BCu);                          /* 0x0175B8 jsr $cc4.w */
            if (resume) { r->pc = 0x000CC4u; return 0; }
            if (Kk_000CC4(m, r) < 0) {
                return -1;
            }
        after_effect:
            r->a[7] += 6u;                                         /* 0x0175BC addq.l #$6,a7 */
        }

    L_0175BE:
        push_long(m, r, 0x000175C2u);                              /* 0x0175BE jsr $66de.w */
        if (resume) { r->pc = 0x0066DEu; return 0; }
        r->pc = 0x0066DEu;
        if (Kk_0066DE(m, r) < 0) {
            return -1;
        }
        if (r->pc == 0x000A86u) return 0;                          /* yielded: the task resumes at 0x0175C2 */
    }
}

int Kk_01745E(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x017554u || r->pc == 0x0175BCu || r->pc == 0x0175C2u)
        return sKk_017520(m, r);

    uint32_t a2 = r->a[2];

    push_long(m, r, 0x00017462u);                                  /* 0x01745E jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) {
        return -1;
    }

    if ((rd8(m, a2 + 1u) & 0x20u) != 0u) {                         /* 0x017462..0x017468 btst.b #$5,$1(a2) ; beq.b $17474 */
        wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));      /* 0x01746A bclr.b #$5,$1(a2) */
        { r->pc = 0x016B3Eu; return 0; }                                                  /* 0x017470 bra.w $16b3e (tail jump, stack untouched) */
    }

    push_long(m, r, r->d[0]);                                      /* 0x017474 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x005Eu);                          /* 0x017478 move.w #$5e,d0 */
    push_long(m, r, 0x00017482u);                                  /* 0x01747C jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x017482 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    wr16(m, a2 + 0x5Au, 0x0032u);                                  /* 0x017486 move.w #$32,$5a(a2) */
    return sKk_017520(m, r);                                       /* 0x01748C bra.w $17520 */
}
