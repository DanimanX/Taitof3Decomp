/* ROM 0x0099D8: palette viewer of the test menu: draws the page (hex digits, colour bars), then every frame the inputs, the selected palette and colour and the texts; ends when bit 7 toggles A5+0x2800. */
#include "kk_auto.h"
int Kk_009BB4(const f3mem_t *m, f3regs_t *r);
int Kk_009BE4(const f3mem_t *m, f3regs_t *r);
int Kk_009C34(const f3mem_t *m, f3regs_t *r);
int Kk_009C64(const f3mem_t *m, f3regs_t *r);
int Kk_009CCE(const f3mem_t *m, f3regs_t *r);
int Kk_009D08(const f3mem_t *m, f3regs_t *r);
int Kk_009E1C(const f3mem_t *m, f3regs_t *r);
int Kk_009E50(const f3mem_t *m, f3regs_t *r);
int Kk_009FDA(const f3mem_t *m, f3regs_t *r);
int Kk_00A2FE(const f3mem_t *m, f3regs_t *r);

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* 0x0022B2: print the text after the jsr (up to a zero byte) backwards from A0 with the attribute in D6, and return behind it */
static void print_text(const f3mem_t *m, f3regs_t *r, uint32_t text)
{
    uint8_t c;

    while ((c = rd8(m, text++)) != 0u) {
        r->d[6] = set_byte(r->d[6], c);
        r->a[0] -= 2u;
        wr16(m, r->a[0], (uint16_t)r->d[6]);
    }
    r->d[6] = set_byte(r->d[6], 0u);                                 /* 0x0022BC..0x0022C8 */
    r->a[1] = (text + 1u) & ~1u;
    wr32(m, r->a[7] - 4u, r->a[1]);
}

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_0099D8(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x009AC8u: goto L_009AC8;
    default: break;
    }
    wr16(m, r->a[5] + 0x2800u, 0u);                                  /* 0x0099D8 clr.w $2800(a5) */
    wr32(m, r->a[5] + 0x27F4u, 0u);                                  /* 0x0099DC clr.l $27f4(a5) */
    wr32(m, r->a[5] + 0x27F8u, 0x1Fu);                               /* 0x0099E0 move.l #$1f, $27f8(a5) */
    wr32(m, r->a[5] + 0x27FCu, 2u);                                  /* 0x0099E8 move.l #$2, $27fc(a5) */
    wr32(m, r->a[5] - 0x7EACu, 0u);                                  /* 0x0099F0 clr.l -$7eac(a5) */
L_0099F4:
    r->a[0] = 0x61C000u;                                             /* 0x0099F4 lea.l $61c000.l, a0 */
    r->d[0] = set_word(r->d[0], 0xEu);                               /* 0x0099FA move.w #$e, d0 */
L_0099FE:
    r->d[1] = set_word(r->d[1], 0x27u);                              /* 0x0099FE move.w #$27, d1 */
    r->d[2] = set_word(r->d[2], 0u);                                 /* 0x009A02 clr.w d2 */
L_009A04:
    wr16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[2], 0u);      /* 0x009A04 move.w #$0, (a0, d2.w) */
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] + 2u));           /* 0x009A0A addq.w #$2, d2 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));           /* 0x009A0C dbra d1, $9a04 */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_009A04;
    r->a[0] += 128u;                                                 /* 0x009A10 adda.w #$80, a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));           /* 0x009A14 dbra d0, $99fe */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_0099FE;
    r->a[0] = 0x61FCE0u;                                             /* 0x009A18 lea.l $61fce0.l, a0 */
    r->a[1] = 0x00A1DEu;                                             /* 0x009A1E lea.l $a1de(pc), a1 */
    r->d[0] = set_word(r->d[0], 8u);                                 /* 0x009A22 move.w #$8, d0 */
L_009A26:
    wr32(m, r->a[0], rd32(m, r->a[1]));                              /* 0x009A26 move.l (a1)+, (a0)+ */
    r->a[1] += 4u;
    r->a[0] += 4u;
    wr32(m, r->a[0], rd32(m, r->a[1]));                              /* 0x009A28 move.l (a1)+, (a0)+ */
    r->a[1] += 4u;
    r->a[0] += 4u;
    wr32(m, r->a[0], rd32(m, r->a[1]));                              /* 0x009A2A move.l (a1)+, (a0)+ */
    r->a[1] += 4u;
    r->a[0] += 4u;
    wr32(m, r->a[0], rd32(m, r->a[1]));                              /* 0x009A2C move.l (a1)+, (a0)+ */
    r->a[1] += 4u;
    r->a[0] += 4u;
    wr32(m, r->a[0], rd32(m, r->a[1]));                              /* 0x009A2E move.l (a1)+, (a0)+ */
    r->a[1] += 4u;
    r->a[0] += 4u;
    wr32(m, r->a[0], rd32(m, r->a[1]));                              /* 0x009A30 move.l (a1)+, (a0)+ */
    r->a[1] += 4u;
    r->a[0] += 4u;
    wr32(m, r->a[0], rd32(m, r->a[1]));                              /* 0x009A32 move.l (a1)+, (a0)+ */
    r->a[1] += 4u;
    r->a[0] += 4u;
    wr32(m, r->a[0], rd32(m, r->a[1]));                              /* 0x009A34 move.l (a1)+, (a0)+ */
    r->a[1] += 4u;
    r->a[0] += 4u;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));           /* 0x009A36 dbra d0, $9a26 */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_009A26;
    r->d[0] = set_word(r->d[0], 0xFu);                               /* 0x009A3A move.w #$f, d0 */
    r->d[1] = 0u;                                                    /* 0x009A3E moveq #$0, d1 */
L_009A40:
    wr32(m, r->a[0], r->d[1]);                                       /* 0x009A40 move.l d1, (a0)+ */
    r->a[0] += 4u;
    wr32(m, r->a[0], r->d[1]);                                       /* 0x009A42 move.l d1, (a0)+ */
    r->a[0] += 4u;
    wr32(m, r->a[0], r->d[1]);                                       /* 0x009A44 move.l d1, (a0)+ */
    r->a[0] += 4u;
    wr32(m, r->a[0], r->d[1]);                                       /* 0x009A46 move.l d1, (a0)+ */
    r->a[0] += 4u;
    wr32(m, r->a[0], r->d[1]);                                       /* 0x009A48 move.l d1, (a0)+ */
    r->a[0] += 4u;
    wr32(m, r->a[0], r->d[1]);                                       /* 0x009A4A move.l d1, (a0)+ */
    r->a[0] += 4u;
    wr32(m, r->a[0], r->d[1]);                                       /* 0x009A4C move.l d1, (a0)+ */
    r->a[0] += 4u;
    wr32(m, r->a[0], r->d[1]);                                       /* 0x009A4E move.l d1, (a0)+ */
    r->a[0] += 4u;
    r->d[1] += 0x11111111u;                                          /* 0x009A50 addi.l #$11111111, d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));           /* 0x009A56 dbra d0, $9a40 */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_009A40;
    r->a[0] = 0x61C58Eu;                                             /* 0x009A5A lea.l $61c58e.l, a0 */
    r->a[1] = 0x00A1BEu;                                             /* 0x009A60 lea.l $a1be(pc), a1 */
    r->d[0] = set_word(r->d[0], 0xFu);                               /* 0x009A64 move.w #$f, d0 */
    r->d[1] = set_word(r->d[1], 0x18FFu);                            /* 0x009A68 move.w #$18ff, d1 */
    r->d[2] = set_word(r->d[2], 0x1AFFu);                            /* 0x009A6C move.w #$1aff, d2 */
L_009A70:
    wr16(m, r->a[0] - 0x60u, rd16(m, r->a[1]));                      /* 0x009A70 move.w (a1), -$60(a0) */
    wr16(m, r->a[0] - 0x80u, rd16(m, r->a[1]));                      /* 0x009A74 move.w (a1)+, -$80(a0) */
    r->a[1] += 2u;
    wr16(m, r->a[0] + 0x120u, (uint16_t)r->d[1]);                    /* 0x009A78 move.w d1, $120(a0) */
    wr16(m, r->a[0] + 0x100u, (uint16_t)r->d[2]);                    /* 0x009A7C move.w d2, $100(a0) */
    wr16(m, r->a[0] + 0xA0u, (uint16_t)r->d[1]);                     /* 0x009A80 move.w d1, $a0(a0) */
    wr16(m, r->a[0] + 0x80u, (uint16_t)r->d[2]);                     /* 0x009A84 move.w d2, $80(a0) */
    wr16(m, r->a[0] + 0x20u, (uint16_t)r->d[1]);                     /* 0x009A88 move.w d1, $20(a0) */
    wr16(m, r->a[0], (uint16_t)r->d[2]);                             /* 0x009A8C move.w d2, (a0)+ */
    r->a[0] += 2u;
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));           /* 0x009A8E subq.w #$1, d1 */
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - 1u));           /* 0x009A90 subq.w #$1, d2 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));           /* 0x009A92 dbra d0, $9a70 */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_009A70;
    r->a[0] = 0x61C58Eu;                                             /* 0x009A96 lea.l $61c58e.l, a0 */
    r->a[0] += 30u;                                                  /* 0x009A9C adda.w #$1e, a0 */
    r->d[0] = set_word(r->d[0], 0x1CF3u);                            /* 0x009AA0 move.w #$1cf3, d0 */
    wr16(m, r->a[0] + 0x100u, (uint16_t)r->d[0]);                    /* 0x009AA4 move.w d0, $100(a0) */
    wr16(m, r->a[0] + 0x80u, (uint16_t)r->d[0]);                     /* 0x009AA8 move.w d0, $80(a0) */
    wr16(m, r->a[0], (uint16_t)r->d[0]);                             /* 0x009AAC move.w d0, (a0) */
    r->a[0] = 0x440384u;                                             /* 0x009AAE lea.l $440384.l, a0 */
    wr32(m, r->a[0], 0xE4E4E4u);                                     /* 0x009AB4 move.l #$e4e4e4, (a0)+ */
    r->a[0] += 4u;
    wr32(m, r->a[0], 0x323232u);                                     /* 0x009ABA move.l #$323232, (a0) */
L_009AC0:
    push_word(m, r, 1u);                                             /* 0x009AC0 move.w #$1, -(a7) */
    push_long(m, r, 0x009AC8u);                                      /* 0x009AC4 jsr $a86.w */
    r->pc = 0x000A86u; return 0;
L_009AC8:
    r->a[7] += 2u;                                                   /* 0x009AC8 addq.l #$2, a7 */
    wr16(m, r->a[5] + 0x301Eu, 0xEu);                                /* 0x009ACA move.w #$e, $301e(a5) */
    wr16(m, r->a[5] + 0x3020u, 6u);                                  /* 0x009AD0 move.w #$6, $3020(a5) */
    CALL(Kk_00A2FE, 0x00A2FEu, 0x009ADCu);                           /* 0x009AD6 jsr $a2fe.l */
    r->d[0] = set_byte(r->d[0], (uint8_t)(rd8(m, r->a[5] + 0x138Bu))); /* 0x009ADC move.b $138b(a5), d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)~r->d[0]);                  /* 0x009AE0 not.b d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(r->d[0] & rd8(m, r->a[5] + 0x138Au))); /* 0x009AE2 and.b $138a(a5), d0 */
    if ((r->d[0] & 0x40u) == 0u) goto L_009B08;                      /* 0x009AE6 btst.b #$6, d0 ; 0x009AEA beq.b $9b08 */
    if (rd16(m, r->a[5] - 0x7EACu) == 0u) goto L_009AFE;             /* 0x009AEC tst.w -$7eac(a5) ; 0x009AF0 beq.b $9afe */
    goto L_009AF6;                                                   /* 0x009AF2 bra.w $9af6 */
L_009AF6:
    wr16(m, r->a[5] - 0x7EACu, 0u);                                  /* 0x009AF6 clr.w -$7eac(a5) */
    goto L_009B08;                                                   /* 0x009AFA bra.w $9b08 */
L_009AFE:
    wr16(m, r->a[5] - 0x7EACu, 0x78u);                               /* 0x009AFE move.w #$78, -$7eac(a5) */
    goto L_009B08;                                                   /* 0x009B04 bra.w $9b08 */
L_009B08:
    if ((r->d[0] & 0x80u) == 0u) goto L_009B1A;                      /* 0x009B08 btst.b #$7, d0 ; 0x009B0C beq.b $9b1a */
    wr16(m, r->a[5] + 0x2800u, (uint16_t)~rd16(m, r->a[5] + 0x2800u)); /* 0x009B0E not.w $2800(a5) */
    if (rd16(m, r->a[5] + 0x2800u) == 0u) goto L_0099F4;             /* 0x009B12 beq.w $99f4 */
    CALL(Kk_009BB4, 0x009BB4u, 0x009B1Au);                           /* 0x009B16 jsr $9bb4(pc) */
L_009B1A:
    if (rd16(m, r->a[5] + 0x2800u) != 0u) goto L_009AC0;             /* 0x009B1A tst.w $2800(a5) ; 0x009B1E bne.b $9ac0 */
    CALL(Kk_009BE4, 0x009BE4u, 0x009B26u);                           /* 0x009B20 jsr $9be4.l */
    CALL(Kk_009C34, 0x009C34u, 0x009B2Cu);                           /* 0x009B26 jsr $9c34.l */
    CALL(Kk_009C64, 0x009C64u, 0x009B32u);                           /* 0x009B2C jsr $9c64.l */
    CALL(Kk_009D08, 0x009D08u, 0x009B38u);                           /* 0x009B32 jsr $9d08.l */
    CALL(Kk_009E1C, 0x009E1Cu, 0x009B3Eu);                           /* 0x009B38 jsr $9e1c.l */
    CALL(Kk_009E50, 0x009E50u, 0x009B44u);                           /* 0x009B3E jsr $9e50.l */
    CALL(Kk_009C96, 0x009C96u, 0x009B4Au);                           /* 0x009B44 jsr $9c96.l */
    CALL(Kk_009CCE, 0x009CCEu, 0x009B50u);                           /* 0x009B4A jsr $9cce.l */
    CALL(Kk_009FDA, 0x009FDAu, 0x009B54u);                           /* 0x009B50 jsr $9fda(pc) */
    r->d[6] = set_word(r->d[6], 0x8300u);                            /* 0x009B54 move.w #$8300, d6 */
    r->a[0] = 0x61C724u;                                             /* 0x009B58 lea.l $61c724.l, a0 */
    print_text(m, r, 0x009B62u);                              /* DATA 0x009B62-0x009B67: inline text "MODE" read by 0x0022B2 */ /* 0x009B5E jsr $22b2.w */
    r->d[6] = set_word(r->d[6], 0xC700u);                            /* 0x009B68 move.w #$c700, d6 */
    r->a[0] = 0x61C71Au;                                             /* 0x009B6C lea.l $61c71a.l, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x27F4u));         /* 0x009B72 move.w $27f4(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0]);                  /* 0x009B76 move.w d0, d0 */
    CALL(Kk_002370, 0x002370u, 0x009B7Eu);                           /* 0x009B78 jsr $2370.l */
    r->d[6] = set_word(r->d[6], 0xCD00u);                            /* 0x009B7E move.w #$cd00, d6 */
    r->a[0] = 0x61C728u;                                             /* 0x009B82 lea.l $61c728.l, a0 */
    print_text(m, r, 0x009B8Cu);                              /* DATA 0x009B8C-0x009B8D: inline text "[" read by 0x0022B2 */ /* 0x009B88 jsr $22b2.w */
    r->d[6] = set_word(r->d[6], 0xCD00u);                            /* 0x009B8E move.w #$cd00, d6 */
    r->a[0] = 0x61C710u;                                             /* 0x009B92 lea.l $61c710.l, a0 */
    print_text(m, r, 0x009B9Cu);                              /* DATA 0x009B9C-0x009B9D: inline text "]" read by 0x0022B2 */ /* 0x009B98 jsr $22b2.w */
    wr16(m, r->a[5] + 0x27F6u, rd16(m, r->a[5] + 0x27F4u));          /* 0x009B9E move.w $27f4(a5), $27f6(a5) */
    wr16(m, r->a[5] + 0x27FAu, rd16(m, r->a[5] + 0x27F8u));          /* 0x009BA4 move.w $27f8(a5), $27fa(a5) */
    wr16(m, r->a[5] + 0x27FEu, rd16(m, r->a[5] + 0x27FCu));          /* 0x009BAA move.w $27fc(a5), $27fe(a5) */
    goto L_009AC0;                                                   /* 0x009BB0 bra.w $9ac0 */
}
