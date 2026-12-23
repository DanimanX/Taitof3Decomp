/* ROM 0x01256C: toggle facing-flip flag bit 8 in A2+0x0C, if A2+3 bit 1 is clear load animation 0x63 via Kk_0066D0 and wait for A4+6 nonzero, initialize velocity/state fields, and tail-jump to 0x005960. */
#include "kk_auto.h"

int Kk_01256C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x012572u: goto L_012572;
    case 0x0125A8u: goto L_0125A8;
    default: goto L_01256C;
    }
L_01256C:
    wr16(m, a2 + 0x0Cu, (uint16_t)(rd16(m, a2 + 0x0Cu) ^ 0x0100u));    /* 0x01256C eori.w #$100, $c(a2) */
L_012572:
    if ((rd8(m, a2 + 0x03u) & 0x02u) != 0u) goto L_0125EC;             /* 0x012572..0x012578 btst.b #$1, $3(a2) ; bne.b $125ec */
    wr16(m, a2 + 0x58u, 0x0048u);                                      /* 0x01257A move.w #$48, $58(a2) */
    wr16(m, a2 + 0x5Au, 0x0063u);                                      /* 0x012580 move.w #$63, $5a(a2) */
    push_long(m, r, 0x01258Au);                                        /* 0x012586 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01258A clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01258E clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x012592 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x012596 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01259A clr.w $62(a2) */
L_01259E:
    if (rd8(m, r->a[4] + 0x06u) != 0u) goto L_0125AA;                  /* 0x01259E..0x0125A2 tst.b $6(a4) ; bne.b $125aa */
    push_long(m, r, 0x0125A8u);                                        /* 0x0125A4 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_0125A8:
    goto L_01259E;                                                     /* 0x0125A8 bra.b $1259e */
L_0125AA:
    wr16(m, a2 + 0xA2u, 0u);                                           /* 0x0125AA clr.w $a2(a2) */
    r->d[0] = rd32(m, a2 + 0x48u);                                     /* 0x0125AE move.l $48(a2), d0 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_0125BC;             /* 0x0125B2..0x0125B8 btst.b #$0, $c(a2) ; beq.b $125bc */
    r->d[0] = 0u - r->d[0];                                            /* 0x0125BA neg.l d0 */
L_0125BC:
    wr32(m, a2 + 0x34u, r->d[0]);                                      /* 0x0125BC move.l d0, $34(a2) */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) | 0x02u));         /* 0x0125C0 bset.b #$1, $3(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x0125C6 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, rd32(m, a2 + 0x4Cu));                          /* 0x0125CA move.l $4c(a2), $3c(a2) */
    wr16(m, a2 + 0x3Cu, (uint16_t)(rd16(m, a2 + 0x3Cu) - 0x0001u));    /* 0x0125D0 subq.w #$1, $3c(a2) */
    wr32(m, a2 + 0x40u, rd32(m, a2 + 0x50u));                          /* 0x0125D4 move.l $50(a2), $40(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                      /* 0x0125DA move.w #$a, $10(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                          /* 0x0125E0 move.w $20(a2), $1e(a2) */
    wr16(m, a2 + 0xA8u, 0x0030u);                                      /* 0x0125E6 move.w #$30, $a8(a2) */
L_0125EC:
    r->pc = 0x005960u; return 0;                                       /* 0x0125EC jmp $5960.w */
}
