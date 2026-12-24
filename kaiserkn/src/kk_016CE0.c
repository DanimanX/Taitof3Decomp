/* ROM 0x016CE0: flip fighter facing flag (A2+0x0C bit 8), optionally initialize mid-air jump-turn state (anim 0x62, velocity +/-A2+0x48), and tail-jump to 0x005960. */
#include "kk_auto.h"

int Kk_016CE0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x005A02u: goto L_005A02;                                     /* waits inside the shared tail */
    case 0x005B10u: return Kk_005A74(m, r);
    case 0x016CE6u: goto L_016CE6;                                     /* state 0x42 of the table 0x016B4C */
    case 0x016D1Cu: goto L_016D1C;
    default: goto L_016CE0;
    }
L_016CE0:
    wr16(m, a2 + 0x0Cu, (uint16_t)(rd16(m, a2 + 0x0Cu) ^ 0x0100u));    /* 0x016CE0 eori.w #$100, $c(a2) */
L_016CE6:
    if ((rd8(m, a2 + 0x03u) & 0x02u) != 0u) goto L_016D60;             /* 0x016CE6..0x016CEC btst.b #$1, $3(a2) ; bne.b $16d60 */
    wr16(m, a2 + 0x58u, 0x0042u);                                      /* 0x016CEE move.w #$42, $58(a2) */
    wr16(m, a2 + 0x5Au, 0x0062u);                                      /* 0x016CF4 move.w #$62, $5a(a2) */
    push_long(m, r, 0x016CFEu);                                        /* 0x016CFA jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x016CFE clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x016D02 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x016D06 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x016D0A clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x016D0E clr.w $62(a2) */
L_016D12:
    if (rd8(m, r->a[4] + 0x06u) != 0u) goto L_016D1E;                  /* 0x016D12..0x016D16 tst.b $6(a4) ; bne.b $16d1e */
    push_long(m, r, 0x016D1Cu);                                        /* 0x016D18 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_016D1C:
    goto L_016D12;                                                     /* 0x016D1C bra.b $16d12 */
L_016D1E:
    wr16(m, a2 + 0xA2u, 0u);                                           /* 0x016D1E clr.w $a2(a2) */
    r->d[0] = rd32(m, a2 + 0x48u);                                     /* 0x016D22 move.l $48(a2), d0 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_016D30;             /* 0x016D26..0x016D2C btst.b #$0, $c(a2) ; beq.b $16d30 */
    r->d[0] = 0u - r->d[0];                                            /* 0x016D2E neg.l d0 */
L_016D30:
    wr32(m, a2 + 0x34u, r->d[0]);                                      /* 0x016D30 move.l d0, $34(a2) */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) | 0x02u));         /* 0x016D34 bset.b #$1, $3(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x016D3A clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, rd32(m, a2 + 0x4Cu));                          /* 0x016D3E move.l $4c(a2), $3c(a2) */
    wr16(m, a2 + 0x3Cu, (uint16_t)(rd16(m, a2 + 0x3Cu) - 0x0001u));    /* 0x016D44 subq.w #$1, $3c(a2) */
    wr32(m, a2 + 0x40u, rd32(m, a2 + 0x50u));                          /* 0x016D48 move.l $50(a2), $40(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                      /* 0x016D4E move.w #$a, $10(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                          /* 0x016D54 move.w $20(a2), $1e(a2) */
    wr16(m, a2 + 0xA8u, 0x0030u);                                      /* 0x016D5A move.w #$30, $a8(a2) */
L_016D60:
    r->pc = 0x005960u;                                                 /* 0x016D60 jmp $5960.w */
L_005A02:
    if (Kk_005946(m, r) < 0) return -1;
    if (r->pc != 0x005A70u) return 0;
    return Kk_005A74(m, r);                                            /* landed: it goes on at 0x005A70 */
}
