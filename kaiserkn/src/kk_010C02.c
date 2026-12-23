/* ROM 0x010C02: check AI via Kk_006A32, branch to 0x0103D4 if bit 5 of A2+1 is set, else play sound 0xB2 via Kk_007C16, set animation 0x1D and velocities, and tail-branch to 0x010DA8 airborne jump-attack loop. */
#include "kk_auto.h"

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

int Kk_010C02(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    push_long(m, r, 0x00010C06u);                                  /* 0x010C02 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) {
        return -1;
    }

    if ((rd8(m, a2 + 1u) & 0x20u) != 0u) {                         /* 0x010C06..0x010C0C btst.b #$5,$1(a2) ; beq.b $10c18 */
        wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));      /* 0x010C0E bclr.b #$5,$1(a2) */
        { r->pc = 0x0103D4u; return 0; }                                                  /* 0x010C14 bra.w $103d4 (dispatcher, stack untouched) */
    }

    push_long(m, r, r->d[0]);                                      /* 0x010C18 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00B2u);                          /* 0x010C1C move.w #$b2,d0 */
    push_long(m, r, 0x00010C26u);                                  /* 0x010C20 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x010C26 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    wr16(m, a2 + 0x5Au, 0x001Du);                                  /* 0x010C2A move.w #$1d,$5a(a2) */
    wr32(m, a2 + 0x34u, 0x0000C000u);                              /* 0x010C30 move.l #$c000,$34(a2) */
    wr32(m, a2 + 0x3Cu, 0x00080000u);                              /* 0x010C38 move.l #$80000,$3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFA000u);                              /* 0x010C40 move.l #$ffffa000,$40(a2) */
    return sKk_010DA8(m, r);                                       /* 0x010C48 bra.w $10da8 */
}
