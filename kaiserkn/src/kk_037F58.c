/* ROM 0x037F58: AI reaction branch: roll 0x02AE04, inspect projectile distance/flags, and either return to 0x037B98 or invoke a yielding action (0x02A902/0x02A96A/0x02A8A2/0x02A9E0). */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

/* 0x02A8A2 up to its jsr $A86.w: give the frame back to the scheduler */
static int yield_02A8A2(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x02A8AAu);                                    /* 0x02A8A6 jsr $a86.w */
    return leave(r, 0x000A86u);
}

/* ROM 0x02ABB0: walk forward/backward until |dx| reaches D0.w; up to its first yield. */
static int s_02ABB0(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)r->d[0], d2w = (uint16_t)r->d[2];
    if (d2w == d0w) return Kk_02A516(m, r);                            /* 0x02ABB0 cmp.w d0, d2; 0x02ABB4 beq.w $2a516 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x02ABB8 / 0x02ABEC swap d0 */
    push_long(m, r, r->d[0]);                                          /* 0x02ABBA / 0x02ABEE move.l d0, -(a7) */
    wr16(m, r->a[2] + 0x58u, d2w > d0w ? 1u : 2u);                     /* 0x02ABF0 move.w #$1, $58(a2) / 0x02ABBC move.w #$2, $58(a2) */
    push_long(m, r, d2w > d0w ? 0x02ABFAu : 0x02ABC6u);                /* 0x02ABF6 / 0x02ABC2 jsr $2a8a2(pc) */
    return yield_02A8A2(m, r);
}

/* ROM 0x02AC2E: done (D0 = -1) when |D2.w| <= D0.w, else walk; r->pc = 0x000A86 when it yields. */
static int s_02AC2E(const f3mem_t *m, f3regs_t *r)
{
    if ((int16_t)r->d[2] < 0) r->d[2] = set_word(r->d[2], (uint16_t)-(uint16_t)r->d[2]); /* 0x02AC2E tst.w d2; 0x02AC32 neg.w d2 */
    if ((uint16_t)r->d[2] <= (uint16_t)r->d[0]) return Kk_02A516(m, r); /* 0x02AC34 cmp.w d0, d2; 0x02AC36 bls.w $2a516 */
    return s_02ABB0(m, r);                                             /* 0x02AC3A bra.w $2abb0 */
}

/* ROM 0x02AC20: done (D0 = -1) when |D2.w| >= D0.w, else walk; r->pc = 0x000A86 when it yields. */
static int s_02AC20(const f3mem_t *m, f3regs_t *r)
{
    if ((int16_t)r->d[2] < 0) r->d[2] = set_word(r->d[2], (uint16_t)-(uint16_t)r->d[2]); /* 0x02AC20 tst.w d2; 0x02AC24 neg.w d2 */
    if ((uint16_t)r->d[2] >= (uint16_t)r->d[0]) return Kk_02A516(m, r); /* 0x02AC26 cmp.w d0, d2; 0x02AC28 bcc.w $2a516 */
    return s_02ABB0(m, r);                                             /* 0x02AC2C bra.b $2abb0 */
}

int Kk_037F58(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x038028u: goto L_038028;   /* other entry of this span */
    case 0x037FBCu: goto L_037FBC;
    case 0x037FD2u: goto L_037FD2;
    case 0x037FF0u: goto L_037FF0;
    case 0x037FFCu: goto L_037FFC;
    case 0x038012u: goto L_038012;
    case 0x038024u: goto L_038024;
    case 0x03803Au: goto L_03803A;
    case 0x038058u: goto L_038058;
    case 0x038068u: goto L_038068;
    case 0x038088u: goto L_038088;
    case 0x038092u: goto L_038092;
    case 0x0380A0u: goto L_0380A0;
    case 0x0380B0u: goto L_0380B0;
    case 0x0380C0u: goto L_0380C0;
    case 0x0380DEu: goto L_0380DE;
    default: goto L_037F58;
    }

L_037F58:
    push_long(m, r, 0x037F5Eu);                                        /* 0x037F58 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x037B98u);           /* 0x037F5E beq.w $37b98 */
    r->a[7] = rd32(m, r->a[2] + 0x120u);                               /* 0x037F62 movea.l $120(a2), a7 */
    if ((int32_t)r->d[7] < 0) goto L_037FD6;                           /* 0x037F66 tst.l d7; 0x037F68 bmi.w $37fd6 */
    if ((int16_t)r->d[2] < 0) return leave(r, 0x037B98u);              /* 0x037F6C tst.w d2; 0x037F6E bmi.w $37b98 */
    if ((uint16_t)r->d[2] > 0x70u) return leave(r, 0x037B98u);         /* 0x037F72 cmpi.w #$70, d2; 0x037F76 bhi.w $37b98 */
    push_long(m, r, 0x037F80u);                                        /* 0x037F7A jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) return -1;
    if ((int16_t)r->d[0] <= 0xA0) {                                    /* 0x037F80 cmpi.w #$a0, d0; 0x037F84 bgt.b $37f8c */
        if ((int16_t)r->d[0] >= 0) return leave(r, 0x037B98u);         /* 0x037F86 tst.w d0; 0x037F88 bpl.w $37b98 */
    }
    if ((int32_t)r->d[6] < 0) goto L_037FC0;                           /* 0x037F8C tst.l d6; 0x037F8E bmi.b $37fc0 */
    if ((r->d[6] & 0x4000000u) != 0u) return leave(r, 0x037B98u);      /* 0x037F90 btst.b #$1a, d6; 0x037F94 bne.w $37b98 */
    if ((uint16_t)r->d[2] > 0x40u) return leave(r, 0x037B98u);         /* 0x037F98 cmpi.w #$40, d2; 0x037F9C bhi.w $37b98 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFBu;                         /* 0x037FA0 move.b #$fb, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) != 0u) {                       /* 0x037FA4 btst.b #$0, $c(a2); 0x037FAA beq.b $37fb0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xF7u;                     /* 0x037FAC move.b #$f7, d0 */
    }
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x037FB0 swap d0 */
    r->d[0] = set_word(r->d[0], 0x18u);                                /* 0x037FB2 move.w #$18, d0 */
    push_long(m, r, 0x037FBCu);                                        /* 0x037FB6 jsr $2a902.l */
    r->pc = 0x02A902u;
    if (Kk_02A902(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_037FBC:
    return leave(r, 0x037B98u);                                        /* 0x037FBC bra.w $37b98 */
L_037FC0:
    push_long(m, r, 0x037FC4u);                                        /* 0x037FC0 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] >= 0) return leave(r, 0x037B98u);             /* 0x037FC4 bpl.w $37b98 */
    r->d[0] = set_word(r->d[0], 0x38u);                                /* 0x037FC8 move.w #$38, d0 */
    push_long(m, r, 0x037FD2u);                                        /* 0x037FCC jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_037FD2:
    return leave(r, 0x037B98u);                                        /* 0x037FD2 bra.w $37b98 */
L_037FD6:
    push_long(m, r, 0x037FDAu);                                        /* 0x037FD6 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) goto L_038000;                           /* 0x037FDA bmi.b $38000 */
    if ((int16_t)rd16(m, r->a[2] + 8u) >= 0x52) goto L_037FF2;         /* 0x037FDC cmpi.w #$52, $8(a2); 0x037FE2 bge.b $37ff2 */
    if ((int32_t)r->d[7] >= 0) return leave(r, 0x037B98u);             /* 0x037FE4 tst.l d7; 0x037FE6 bpl.w $37b98 */
    push_long(m, r, 0x037FF0u);                                        /* 0x037FEA jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_037FF0:
    goto L_037FD6;                                                     /* 0x037FF0 bra.b $37fd6 */
L_037FF2:
    r->d[0] = set_word(r->d[0], 0x2Cu);                                /* 0x037FF2 move.w #$2c, d0 */
    push_long(m, r, 0x037FFCu);                                        /* 0x037FF6 jsr $2a9e0.l */
    return leave(r, 0x02A9E0u);
L_037FFC:
    return leave(r, 0x037B98u);                                        /* 0x037FFC bra.w $37b98 */
L_038000:
    if ((int32_t)r->d[7] >= 0) return leave(r, 0x037B98u);             /* 0x038000 tst.l d7; 0x038002 bpl.w $37b98 */
    if ((uint16_t)r->d[2] <= 0x50u) goto L_038014;                     /* 0x038006 cmpi.w #$50, d2; 0x03800A bls.b $38014 */
L_03800C:
    push_long(m, r, 0x038012u);                                        /* 0x03800C jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_038012:
    goto L_038000;                                                     /* 0x038012 bra.b $38000 */
L_038014:
    if ((uint16_t)r->d[3] > 0x30u) goto L_03800C;                      /* 0x038014 cmpi.w #$30, d3; 0x038018 bhi.b $3800c */
    r->d[0] = set_word(r->d[0], 0x23u);                                /* 0x03801A move.w #$23, d0 */
    push_long(m, r, 0x038024u);                                        /* 0x03801E jsr $2a9e0.l */
    return leave(r, 0x02A9E0u);
L_038024:
    return leave(r, 0x037B98u);                                        /* 0x038024 bra.w $37b98 */
L_038028:
    if (rd16(m, r->a[3] + 0x5Au) == 0xFu) goto L_03803C;               /* 0x038028 cmpi.w #$f, $5a(a3); 0x03802E beq.b $3803c */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x038030 clr.w $58(a2) */
    push_long(m, r, 0x03803Au);                                        /* 0x038034 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03803A:
    goto L_038028;                                                     /* 0x03803A bra.b $38028 */
L_03803C:
    push_long(m, r, 0x038042u);                                        /* 0x03803C jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) goto L_0380A4;                        /* 0x038042 beq.b $380a4 */
    if ((uint16_t)r->d[2] == 0x78u) goto L_038068;                     /* 0x038044 cmpi.w #$78, d2; 0x038048 beq.b $38068 */
    if ((int16_t)r->d[2] < 0x78) goto L_03805C;                        /* 0x03804A blt.b $3805c */
    r->d[0] = 0x1000078u;                                              /* 0x03804C move.l #$1000078, d0 */
    push_long(m, r, 0x038058u);                                        /* 0x038052 jsr $2ac2e.l */
    if (s_02AC2E(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_038058:
    goto L_038068;                                                     /* 0x038058 bra.w $38068 */
L_03805C:
    r->d[0] = 0x1000078u;                                              /* 0x03805C move.l #$1000078, d0 */
    push_long(m, r, 0x038068u);                                        /* 0x038062 jsr $2ac20.l */
    if (s_02AC20(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_038068:
    if (rd16(m, r->a[3] + 0x5Au) != 0xFu) return leave(r, 0x037B98u);  /* 0x038068 cmpi.w #$f, $5a(a3); 0x03806E bne.w $37b98 */
    r->d[0] = set_word(r->d[0], 5u);                                   /* 0x038072 move.w #$5, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x038076 swap d0 */
    r->d[0] = set_word(r->d[0], 0x23u);                                /* 0x038078 move.w #$23, d0 */
    r->d[1] = 0x600038u;                                               /* 0x03807C move.l #$600038, d1 */
    push_long(m, r, 0x038088u);                                        /* 0x038082 jsr $2aa50.l */
    r->pc = 0x02AA50u;
    if (Kk_02AA50(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_038088:
    r->d[0] = set_word(r->d[0], 0x1Cu);                                /* 0x038088 move.w #$1c, d0 */
    push_long(m, r, 0x038092u);                                        /* 0x03808C jsr $2a998.l */
    r->pc = 0x02A998u;
    if (Kk_02A998(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_038092:
    if ((r->sr & 4u) != 0u) return leave(r, 0x037B98u);                /* 0x038092 beq.w $37b98 */
    r->d[0] = set_word(r->d[0], 0x33u);                                /* 0x038096 move.w #$33, d0 */
    push_long(m, r, 0x0380A0u);                                        /* 0x03809A jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0380A0:
    return leave(r, 0x037B98u);                                        /* 0x0380A0 bra.w $37b98 */
L_0380A4:
    r->d[0] = 0x100003Eu;                                              /* 0x0380A4 move.l #$100003e, d0 */
    push_long(m, r, 0x0380B0u);                                        /* 0x0380AA jsr $2ac2e.l */
    if (s_02AC2E(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0380B0:
    if ((r->d[6] & 0x4000000u) == 0u) goto L_0380C2;                   /* 0x0380B0 btst.b #$1a, d6; 0x0380B4 beq.b $380c2 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x0380B6 clr.w $58(a2) */
    push_long(m, r, 0x0380C0u);                                        /* 0x0380BA jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_0380C0:
    goto L_0380B0;                                                     /* 0x0380C0 bra.b $380b0 */
L_0380C2:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFBu;                         /* 0x0380C2 move.b #$fb, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) != 0u) {                       /* 0x0380C6 btst.b #$0, $c(a2); 0x0380CC beq.b $380d2 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xF7u;                     /* 0x0380CE move.b #$f7, d0 */
    }
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x0380D2 swap d0 */
    r->d[0] = set_word(r->d[0], 9u);                                   /* 0x0380D4 move.w #$9, d0 */
    push_long(m, r, 0x0380DEu);                                        /* 0x0380D8 jsr $2a902.l */
    r->pc = 0x02A902u;
    if (Kk_02A902(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0380DE:
    return leave(r, 0x037B98u);                                        /* 0x0380DE bra.w $37b98 */
}
