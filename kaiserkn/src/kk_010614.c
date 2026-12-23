/* ROM 0x010614: handle fighter ground/air state: if airborne (bit 7 of A2+0) dispatch to 0x0108EA; else check AI via Kk_006A32, try throw via 0x007A58 if distance <= 0x40, else play sound 0xB0, pick anim 0x20 (> 0x41) or 0x16 (<= 0x41), and tail-jump to 0x005B6E. */
#include "kk_auto.h"

/* ROM 0x007A58: check throw eligibility against opponent A2+0x6C and directional input (D0=sound/throw ID, D1=mode). */
static int sKk_007A58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = rd32(m, a2 + 0x6Cu);                             /* 0x007A58 movea.l $6c(a2),a3 */
    uint8_t f0 = rd8(m, a3);

    r->a[3] = a3;
    if ((f0 & 0x80u) != 0u ||                                      /* 0x007A5C btst.b #$7,$0(a3) */
        ((f0 & 0x10u) != 0u && rd16(m, a3 + 0x1Au) != 0u) ||       /* 0x007A64..0x007A70 */
        ((uint16_t)r->d[1] != 3u && (rd8(m, a3 + 1u) & 0x04u) != 0u) || /* 0x007A72..0x007A7E */
        (f0 & 0x04u) != 0u ||                                      /* 0x007A80 btst.b #$2,$0(a3) */
        rd16(m, a3 + 0xA6u) != 0u) {                               /* 0x007A88 tst.w $a6(a3) */
        r->d[0] = 0xFFFFFFFFu;                                     /* 0x007A54 moveq #$ff,d0 */
        r->a[7] += 4u;                                             /* 0x007A56 rts */
        return 0;
    }

    /* 0x007A8E..0x007B88 (no capture reaches it yet, not counted) */
    return -1;
}

/* ROM 0x005B7C: initialize fighter attack/move state A2 with D7.w AI-check limit and loop until cancelled/done, exiting via jmp ($78(A2)). */
static int sKk_005B7C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d0w;

    push_long(m, r, 0x00005B80u);                                  /* 0x005B7C jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x00005B84u);                                  /* 0x005B80 jsr $76f0(pc) */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    wr32(m, a2 + 0x34u, 0u);                                       /* 0x005B84 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x005B88 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x005B8C clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x005B90 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x005B94 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x005B98 move.w #$b,$10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                       /* 0x005B9E clr.w $54(a2) */

    for (;;) {
        d0w = rd16(m, a2 + 0x62u);                                 /* 0x005BA2 move.w $62(a2),d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if ((int16_t)d0w < (int16_t)(uint16_t)r->d[7]) {           /* 0x005BA6..0x005BA8 cmp.w d7,d0 ; bge.b $5bb6 */
            push_long(m, r, r->d[7]);                              /* 0x005BAA movem.l d7,-(a7) */
            push_long(m, r, 0x00005BB2u);                          /* 0x005BAE jsr $6a32(pc) */
            if (Kk_006A32(m, r) < 0) {
                return -1;
            }
            r->d[7] = rd32(m, r->a[7]);                            /* 0x005BB2 movem.l (a7)+,d7 */
            r->a[7] += 4u;
        }

        if ((rd8(m, a2 + 1u) & 0x20u) != 0u ||                     /* 0x005BB6..0x005BBC btst.b #$5,$1(a2) ; bne.b $5bc4 */
            rd16(m, a2 + 0x5Eu) != 0u) {                           /* 0x005BBE..0x005BC2 tst.w $5e(a2) ; beq.b $5bea */
            wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));  /* 0x005BC4 bclr.b #$5,$1(a2) */
            wr16(m, a2 + 0x5Cu, 0u);                               /* 0x005BCA clr.w $5c(a2) */
            wr16(m, a2 + 0x5Eu, 0u);                               /* 0x005BCE clr.w $5e(a2) */
            wr16(m, a2 + 0x9Au, 0u);                               /* 0x005BD2 clr.w $9a(a2) */
            if ((rd8(m, a2) & 0x40u) != 0u) {                      /* 0x005BD6..0x005BDC btst.b #$6,$0(a2) ; beq.b $5be4 */
                wr16(m, a2 + 0x9Au, 0x0032u);                      /* 0x005BDE move.w #$32,$9a(a2) */
            }
            r->a[0] = rd32(m, a2 + 0x78u);                         /* 0x005BE4 movea.l $78(a2),a0 */
            { r->pc = r->a[0]; return 0; }                      /* 0x005BE8 jmp (a0) (stack untouched) */
        }

        push_long(m, r, 0x00005BEEu);                              /* 0x005BEA jsr $66de(pc) */
        if (Kk_0066DE(m, r) < 0) {
            return -1;
        }
    }
}

int Kk_010614(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if ((rd8(m, a2) & 0x80u) != 0u) {                              /* 0x010614..0x01061A btst.b #$7,$0(a2) ; bne.w $108ea */
        push_long(m, r, 0x000108F4u);                              /* 0x0108F0 jsr $74ee.w */
        if (Kk_0074EE(m, r) < 0) {
            return -1;
        }
        if ((rd8(m, a2 + 1u) & 0x20u) != 0u) {                     /* 0x0108F4..0x0108FA btst.b #$5,$1(a2) ; beq.b $10906 */
            wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));  /* 0x0108FC bclr.b #$5,$1(a2) */
            { r->pc = 0x0103D4u; return 0; }                                              /* 0x010902 bra.w $103d4 (dispatcher, stack untouched) */
        }
        return -1;
    }

    push_long(m, r, 0x00010622u);                                  /* 0x01061E jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) {
        return -1;
    }

    if ((rd8(m, a2 + 1u) & 0x20u) != 0u) {                         /* 0x010622..0x010628 btst.b #$5,$1(a2) ; beq.b $10634 */
        wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));      /* 0x01062A bclr.b #$5,$1(a2) */
        { r->pc = 0x0103D4u; return 0; }                                                  /* 0x010630 bra.w $103d4 (dispatcher, stack untouched) */
    }

    push_long(m, r, 0x00010638u);                                  /* 0x010634 jsr $7722.w */
    if (Kk_007722(m, r) < 0) {
        return -1;
    }

    if ((int16_t)(uint16_t)r->d[0] <= 0x0040) {                    /* 0x010638..0x01063C cmpi.w #$40,d0 ; bgt.b $1064c */
        r->d[0] = 0x00000007u;                                     /* 0x01063E moveq #$7,d0 */
        r->d[1] = 0u;                                              /* 0x010640 moveq #$0,d1 */
        push_long(m, r, 0x00010646u);                              /* 0x010642 jsr $7a58.w */
        if (sKk_007A58(m, r) < 0) {
            return -1;
        }
        if ((int16_t)(uint16_t)r->d[0] >= 0) {                     /* 0x010646..0x010648 tst.w d0 ; bpl.w $117fc */
            return -1;
        }
    }

    push_long(m, r, r->d[0]);                                      /* 0x01064C movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00B0u);                          /* 0x010650 move.w #$b0,d0 */
    push_long(m, r, 0x0001065Au);                                  /* 0x010654 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x01065A movem.l (a7)+,d0 */
    r->a[7] += 4u;

    push_long(m, r, 0x00010662u);                                  /* 0x01065E jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x00010666u);                                  /* 0x010662 jsr $7722.w */
    if (Kk_007722(m, r) < 0) {
        return -1;
    }

    if ((int16_t)(uint16_t)r->d[0] > 0x0041) {                     /* 0x010666..0x01066A cmpi.w #$41,d0 ; ble.b $10676 */
        wr16(m, a2 + 0x5Au, 0x0020u);                              /* 0x01066C move.w #$20,$5a(a2) */
    } else {
        wr16(m, a2 + 0x5Au, 0x0016u);                              /* 0x010676 move.w #$16,$5a(a2) */
    }

    r->d[7] = 4u;                                                  /* 0x010672/0x01067C jmp $5b6e.w -> 0x005B6E moveq #$4,d7 */
    return sKk_005B7C(m, r);
}
