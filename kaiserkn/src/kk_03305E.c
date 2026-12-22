/* ROM 0x03305E: AI/fighter wait loop checking A3+0x5A against 0x0F and yielding via 0x02A8A2 (jsr $A86); follow-up attack sequence at 0x03307A is not reached by captures. */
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

int Kk_03305E(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03306Eu: goto L_03306E;
    case 0x033092u: goto L_033092;
    case 0x0330A0u: goto L_0330A0;
    case 0x0330C0u: goto L_0330C0;
    case 0x0330CAu: goto L_0330CA;
    case 0x0330D4u: goto L_0330D4;
    default: goto L_03305E;
    }

L_03305E:
    if ((int16_t)rd16(m, r->a[3] + 0x5Au) >= 0xF) goto L_03307A;       /* 0x03305E cmpi.w #$f, $5a(a3); 0x033064 bge.w $3307a */
    push_long(m, r, 0x03306Eu);                                        /* 0x033068 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03306E:
    if ((r->d[6] & 0x1000u) == 0u) return leave(r, 0x030FBCu);         /* 0x03306E btst.b #$c, d6; 0x033072 beq.w $30fbc */
    goto L_03305E;                                                     /* 0x033076 bra.w $3305e */
L_03307A:
    push_long(m, r, 0x033080u);                                        /* 0x03307A jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] != 0u) goto L_033096;                        /* 0x033080 bne.b $33096 */
    goto L_033086;                                                     /* 0x033082 bra.w $33086 */
L_033086:
    r->d[0] = 0xC00040u;                                               /* 0x033086 move.l #$c00040, d0 */
    push_long(m, r, 0x033092u);                                        /* 0x03308C jsr $2ac2e.l */
    if (s_02AC2E(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_033092:
    if ((r->sr & 8u) != 0u) return leave(r, 0x032C46u);                /* 0x033092 bmi.w $32c46 */
L_033096:
    r->d[0] = set_word(r->d[0], 0x87u);                                /* 0x033096 move.w #$87, d0 */
    push_long(m, r, 0x0330A0u);                                        /* 0x03309A jsr $2abaa.l */
    return leave(r, 0x02ABAAu);
L_0330A0:
    if ((r->d[6] & 0x1000u) == 0u) return leave(r, 0x030FBCu);         /* 0x0330A0 btst.b #$c, d6; 0x0330A4 beq.w $30fbc */
    if ((uint16_t)r->d[2] != 0x87u) goto L_033096;                     /* 0x0330A8 cmpi.w #$87, d2; 0x0330AC bne.b $33096 */
    r->a[1] = 0x031DF0u;                                               /* 0x0330AE lea.l $31df0.l, a1 */
    r->a[0] = 0x0330D8u;                                               /* 0x0330B4 lea.l $330d8.l, a0 */
    push_long(m, r, 0x0330C0u);                                        /* 0x0330BA jsr $33776.l */
    return leave(r, 0x033776u);
L_0330C0:
    r->d[0] = set_word(r->d[0], 9u);                                   /* 0x0330C0 move.w #$9, d0 */
    push_long(m, r, 0x0330CAu);                                        /* 0x0330C4 jsr $2a998.l */
    r->pc = 0x02A998u;
    if (Kk_02A998(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0330CA:
    r->d[0] = set_word(r->d[0], 0x39u);                                /* 0x0330CA move.w #$39, d0 */
    push_long(m, r, 0x0330D4u);                                        /* 0x0330CE jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0330D4:
    return leave(r, 0x030FBCu);                                        /* 0x0330D4 bra.w $30fbc */
}
