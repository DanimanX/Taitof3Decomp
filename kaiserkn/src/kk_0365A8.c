/* ROM 0x0365A8: AI handlers 0x0365A8-0x036601 (targets of the weight table 0x0361DE), ending in 0x0337C8, 0x034F9E, 0x036708 */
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

/* ROM 0x001FF4: two PRNG steps: D0 = first word in the high half, second word in the low half. */
static int s_001FF4(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x001FF8u);                                    /* 0x001FF4 jsr $1ffa(pc) */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                   /* 0x001FF8 swap d0 */
    return Kk_001FFA(m, r);                                        /* falls into 0x001FFA */
}

int Kk_0365A8(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0365C6u: goto L_0365C6;   /* other entry of this span */
    case 0x0365E8u: goto L_0365E8;   /* other entry of this span */
    case 0x0365C2u: goto L_0365C2;
    case 0x0365E0u: goto L_0365E0;
    case 0x0365EEu: goto L_0365EE;
    case 0x036614u: goto L_036614;
    case 0x03662Eu: goto L_03662E;
    default: goto L_0365A8;
    }

L_0365A8:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x13BCu));           /* 0x0365A8 move.w $13bc(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));        /* 0x0365AC add.w d0, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x0365A0u + (uint32_t)(int16_t)r->d[0])); /* 0x0365AE move.w $365a0(pc, d0.w), d0 */
    if ((int16_t)r->d[2] > (int16_t)r->d[0]) return leave(r, 0x0337C8u); /* 0x0365B2 cmp.w d0, d2; 0x0365B4 bgt.w $337c8 */
    r->d[0] = set_word(r->d[0], 0xFu);                                 /* 0x0365B8 move.w #$f, d0 */
    push_long(m, r, 0x0365C2u);                                        /* 0x0365BC jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0365C2:
    return leave(r, 0x0337C8u);                                        /* 0x0365C2 bra.w $337c8 */
L_0365C6:
    push_long(m, r, 0x0365CAu);                                        /* 0x0365C6 jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x0365CA andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_0365C6;                        /* 0x0365CE beq.w $365c6 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 2));   /* 0x0365D2 lsl.w #$2, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x0365D4 swap d0 */
    r->d[0] = set_word(r->d[0], 0x78u);                                /* 0x0365D6 move.w #$78, d0 */
    push_long(m, r, 0x0365E0u);                                        /* 0x0365DA jsr $2ac2e.l */
    if (s_02AC2E(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0365E0:
    if ((r->sr & 4u) != 0u) return leave(r, 0x036708u);                /* 0x0365E0 beq.w $36708 */
    return leave(r, 0x0337C8u);                                        /* 0x0365E4 bra.w $337c8 */
L_0365E8:
    push_long(m, r, 0x0365EEu);                                        /* 0x0365E8 jsr $347fc.l */
    return leave(r, 0x0347FCu);
L_0365EE:
    if ((r->sr & 8u) != 0u) return leave(r, 0x034F9Eu);                /* 0x0365EE bmi.w $34f9e */
    push_long(m, r, 0x0365F8u);                                        /* 0x0365F2 jsr $1ff4.l */
    if (s_001FF4(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 1u));             /* 0x0365F8 andi.w #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 2));   /* 0x0365FC lsl.w #$2, d0 */
    r->a[0] = rd32(m, 0x036632u + (uint32_t)(int16_t)r->d[0]);         /* 0x0365FE movea.l $36632(pc, d0.w), a0 */
    r->d[0] = set_word(r->d[0], 5u);                                   /* 0x036602 move.w #$5, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x036606 swap d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                     /* 0x036608 move.w (a0), d0 */
    r->d[1] = rd32(m, r->a[0] + 2u);                                   /* 0x03660A move.l $2(a0), d1 */
    push_long(m, r, 0x036614u);                                        /* 0x03660E jsr $2aa50.l */
    r->pc = 0x02AA50u;
    if (Kk_02AA50(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_036614:
    if ((r->d[6] & 0x80000000u) != 0u) return leave(r, 0x0337C8u);     /* 0x036614 btst.b #$1f, d6; 0x036618 bne.w $337c8 */
    if ((uint16_t)r->d[2] > 0x50u) return leave(r, 0x0337C8u);         /* 0x03661C cmpi.w #$50, d2; 0x036620 bhi.w $337c8 */
    r->d[0] = set_word(r->d[0], 0x37u);                                /* 0x036624 move.w #$37, d0 */
    push_long(m, r, 0x03662Eu);                                        /* 0x036628 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03662E:
    return leave(r, 0x0337C8u);                                        /* 0x03662E bra.w $337c8 */
}
