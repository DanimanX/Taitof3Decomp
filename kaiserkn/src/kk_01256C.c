/* ROM 0x01256C: toggle facing-flip flag bit 8 in A2+0x0C, if A2+3 bit 1 is clear load animation 0x63 via Kk_0066D0 and wait for A4+6 nonzero, initialize velocity/state fields, and tail-jump to 0x005960. */
#include "kk_auto.h"

int Kk_01256C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t d0;

    wr16(m, a2 + 0x0Cu, (uint16_t)(rd16(m, a2 + 0x0Cu) ^ 0x0100u)); /* 0x01256C eori.w #$100,$c(a2) */
    if ((rd8(m, a2 + 0x03u) & 0x02u) != 0u) {                       /* 0x012572..0x012578 btst.b #$1,$3(a2) ; bne.b $125ec */
        return 0;                                                   /* 0x0125EC jmp $5960.w (stack untouched) */
    }

    wr16(m, a2 + 0x58u, 0x0048u);                                   /* 0x01257A move.w #$48,$58(a2) */
    wr16(m, a2 + 0x5Au, 0x0063u);                                   /* 0x012580 move.w #$63,$5a(a2) */
    push_long(m, r, 0x0001258Au);                                   /* 0x012586 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    wr32(m, a2 + 0x34u, 0u);                                        /* 0x01258A clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                        /* 0x01258E clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                        /* 0x012592 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                        /* 0x012596 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                        /* 0x01259A clr.w $62(a2) */

    if (rd8(m, r->a[4] + 0x06u) == 0u) {                            /* 0x01259E..0x0125A2 tst.b $6(a4) ; bne.b $125aa */
        /* 0x0125A4 (no capture reaches it yet, not counted): jsr $66de.w loop */
        return -1;
    }

    wr16(m, a2 + 0xA2u, 0u);                                        /* 0x0125AA clr.w $a2(a2) */
    d0 = rd32(m, a2 + 0x48u);                                       /* 0x0125AE move.l $48(a2),d0 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) {                       /* 0x0125B2..0x0125B8 btst.b #$0,$c(a2) ; beq.b $125bc */
        d0 = (uint32_t)(-(int32_t)d0);                              /* 0x0125BA neg.l d0 */
    }
    r->d[0] = d0;
    wr32(m, a2 + 0x34u, d0);                                        /* 0x0125BC move.l d0,$34(a2) */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) | 0x02u));      /* 0x0125C0 bset.b #$1,$3(a2) */
    wr32(m, a2 + 0x38u, 0u);                                        /* 0x0125C6 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, rd32(m, a2 + 0x4Cu));                       /* 0x0125CA move.l $4c(a2),$3c(a2) */
    wr16(m, a2 + 0x3Cu, (uint16_t)(rd16(m, a2 + 0x3Cu) - 1u));      /* 0x0125D0 subq.w #$1,$3c(a2) */
    wr32(m, a2 + 0x40u, rd32(m, a2 + 0x50u));                       /* 0x0125D4 move.l $50(a2),$40(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                   /* 0x0125DA move.w #$a,$10(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                       /* 0x0125E0 move.w $20(a2),$1e(a2) */
    wr16(m, a2 + 0xA8u, 0x0030u);                                   /* 0x0125E6 move.w #$30,$a8(a2) */
    return 0;                                                       /* 0x0125EC jmp $5960.w (stack untouched) */
}
