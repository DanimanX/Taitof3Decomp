/* ROM 0x010EDA: run fighter state 0x23 (table 0x0103E2): handle grounded lunge at 0x010C02 or airborne special/attack via 0x0074EE, 0x007C16(0xB2), and 0x005CC0. */
#include "kk_auto.h"

int Kk_010EDA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if ((int8_t)rd8(m, a2) >= 0) {                                 /* 0x010EDA..0x010EDC tst.b (a2) ; bpl.w $10c02 */
        return (r->pc = 0x010C02u, Kk_010C02(m, r));
    }

    push_long(m, r, 0x00010EE4u);                                  /* 0x010EE0 jsr $74ee.w */
    if (Kk_0074EE(m, r) < 0) {
        return -1;
    }

    if ((rd8(m, a2 + 1u) & 0x20u) != 0u) {                         /* 0x010EE4..0x010EEA btst.b #$5,$1(a2) ; beq.b $10ef6 */
        wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));      /* 0x010EEC bclr.b #$5,$1(a2) */
        { r->pc = 0x0103D4u; return 0; }                                                  /* 0x010EF2 bra.w $103d4 (dispatcher, stack untouched) */
    }

    push_long(m, r, r->d[0]);                                      /* 0x010EF6 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00B2u);                          /* 0x010EFA move.w #$b2,d0 */
    push_long(m, r, 0x00010F04u);                                  /* 0x010EFE jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x010F04 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    if (rd32(m, a2 + 0x34u) == 0u) {                               /* 0x010F08..0x010F0C tst.l $34(a2) ; bne.b $10f18 */
        wr16(m, a2 + 0x5Au, 0x003Bu);                              /* 0x010F0E move.w #$3b,$5a(a2) */
    } else {
        wr16(m, a2 + 0x5Au, 0x0045u);                              /* 0x010F18 move.w #$45,$5a(a2) */
    }

    if ((rd8(m, a2) & 0x80u) == 0u) {                              /* 0x010F14 / 0x010F1E jmp $5cc0.w -> 0x005CC0 btst.b #$7,$0(a2) */
        /* 0x005CC6 (not counted: impossible, bit 7 of (A2) was tested as set at the entry and nothing clears it) */
        return -1;
    }
    return (r->pc = 0x005CD6u, Kk_005CD6(m, r));                                       /* 0x005CCA bra.b $5cd6 */
}
