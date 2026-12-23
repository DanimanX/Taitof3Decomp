/* ROM 0x010C4C: run fighter state 0x1A (table 0x0103E2): check AI via Kk_006A32, branch to 0x0103D4 or play sound 0xB2, check forward distance via Kk_0076F0/Kk_007722 (> 0x41: anim 0x28 + velocities -> 0x010DA8, else anim 0x1E -> 0x005B7A). */
#include "kk_auto.h"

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
            { r->pc = r->a[0]; return 0; }                                              /* 0x005BE8 jmp (a0) (stack untouched) */
        }

        /* 0x005BEA (no capture reaches it yet, not counted) */
        push_long(m, r, 0x00005BEEu);                              /* 0x005BEA jsr $66de(pc) */
        r->pc = 0x0066DEu;
        if (Kk_0066DE(m, r) < 0) {
            return -1;
        }
        if (r->pc == 0x000A86u) return 0;                      /* yielded: the task resumes at 0x005BEE */
    }
}

/* ROM 0x010DA8: initialize airborne attack animation/facing via Kk_0066D0/Kk_0076F0, tick Kk_0066DE while A2+8 > 0, then clear velocities and branch to 0x0103D4. */
static int sKk_010DA8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    push_long(m, r, 0x00010DACu);                                  /* 0x010DA8 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x00010DB0u);                                  /* 0x010DAC jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    wr32(m, a2 + 0x38u, 0u);                                       /* 0x010DB0 clr.l $38(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x010DB4 move.w #$b,$10(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                      /* 0x010DBA move.w $20(a2),$1e(a2) */
    wr16(m, a2 + 0xA8u, 0x0030u);                                  /* 0x010DC0 move.w #$30,$a8(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x010DC6 clr.w $62(a2) */
    wr16(m, a2 + 0x54u, 0u);                                       /* 0x010DCA clr.w $54(a2) */
    if ((rd8(m, a2 + 0x0Cu) & 1u) == 0u) {                         /* 0x010DCE..0x010DD4 btst.b #$0,$c(a2) ; bne.b $10dfc */
        wr32(m, a2 + 0x34u, (uint32_t)(-(int32_t)rd32(m, a2 + 0x34u))); /* 0x010DD6 neg.l $34(a2) */
    }

    do {
        push_long(m, r, 0x00010E00u);                              /* 0x010DFC jsr $66de.w */
        r->pc = 0x0066DEu;
        if (Kk_0066DE(m, r) < 0) {
            return -1;
        }
        if (r->pc == 0x000A86u) return 0;                      /* yielded: the task resumes at 0x010E00 */
    } while ((int32_t)rd32(m, a2 + 8u) > 0);                       /* 0x010DDC..0x010DE0 tst.l $8(a2) ; bgt.b $10dfc */

    wr8(m, a2 + 0u, (uint8_t)(rd8(m, a2 + 0u) & ~0x80u));          /* 0x010DE2 bclr.b #$7,$0(a2) */
    wr32(m, a2 + 0x34u, 0u);                                       /* 0x010DE8 clr.l $34(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x010DEC clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x010DF0 clr.l $40(a2) */
    wr16(m, a2 + 0xA8u, 0u);                                       /* 0x010DF4 clr.w $a8(a2) */
    { r->pc = 0x0103D4u; return 0; }                                                      /* 0x010DF8 bra.w $103d4 (dispatcher, stack untouched) */
}

int Kk_010C4C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    push_long(m, r, 0x00010C50u);                                  /* 0x010C4C jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) {
        return -1;
    }

    if ((rd8(m, a2 + 1u) & 0x20u) != 0u) {                         /* 0x010C50..0x010C56 btst.b #$5,$1(a2) ; beq.b $10c62 */
        wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));      /* 0x010C58 bclr.b #$5,$1(a2) */
        { r->pc = 0x0103D4u; return 0; }                                                  /* 0x010C5E bra.w $103d4 (dispatcher, stack untouched) */
    }

    push_long(m, r, r->d[0]);                                      /* 0x010C62 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00B2u);                          /* 0x010C66 move.w #$b2,d0 */
    push_long(m, r, 0x00010C70u);                                  /* 0x010C6A jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x010C70 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    push_long(m, r, 0x00010C78u);                                  /* 0x010C74 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x00010C7Cu);                                  /* 0x010C78 jsr $7722.w */
    if (Kk_007722(m, r) < 0) {
        return -1;
    }

    if ((int16_t)(uint16_t)r->d[0] > 0x0041) {                     /* 0x010C7C..0x010C80 cmpi.w #$41,d0 ; ble.b $10ca4 */
        wr16(m, a2 + 0x5Au, 0x0028u);                              /* 0x010C82 move.w #$28,$5a(a2) */
        wr32(m, a2 + 0x34u, 0xFFFF4000u);                          /* 0x010C88 move.l #$ffff4000,$34(a2) */
        wr32(m, a2 + 0x3Cu, 0x00060000u);                          /* 0x010C90 move.l #$60000,$3c(a2) */
        wr32(m, a2 + 0x40u, 0xFFFFA000u);                          /* 0x010C98 move.l #$ffffa000,$40(a2) */
        return sKk_010DA8(m, r);                                   /* 0x010CA0 bra.w $10da8 */
    }

    wr16(m, a2 + 0x5Au, 0x001Eu);                                  /* 0x010CA4 move.w #$1e,$5a(a2) */
    r->d[7] = 4u;                                                  /* 0x010CAA jmp $5b7a.w -> 0x005B7A moveq #$4,d7 */
    return sKk_005B7C(m, r);
}
