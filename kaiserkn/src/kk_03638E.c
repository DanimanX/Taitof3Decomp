/* ROM 0x03638E: AI handlers 0x03638E-0x0363DD (targets of the weight table 0x0361DE), ending in 0x0337C8, 0x033806, 0x03380C */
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

/* ROM 0x02AC20: done (D0 = -1) when |D2.w| >= D0.w, else walk; r->pc = 0x000A86 when it yields. */
static int s_02AC20(const f3mem_t *m, f3regs_t *r)
{
    if ((int16_t)r->d[2] < 0) r->d[2] = set_word(r->d[2], (uint16_t)-(uint16_t)r->d[2]); /* 0x02AC20 tst.w d2; 0x02AC24 neg.w d2 */
    if ((uint16_t)r->d[2] >= (uint16_t)r->d[0]) return Kk_02A516(m, r); /* 0x02AC26 cmp.w d0, d2; 0x02AC28 bcc.w $2a516 */
    return s_02ABB0(m, r);                                             /* 0x02AC2C bra.b $2abb0 */
}

/* ROM 0x001FF4: two PRNG steps: D0 = first word in the high half, second word in the low half. */
static int s_001FF4(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x001FF8u);                                    /* 0x001FF4 jsr $1ffa(pc) */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                   /* 0x001FF8 swap d0 */
    return Kk_001FFA(m, r);                                        /* falls into 0x001FFA */
}

int Kk_03638E(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0363AEu: goto L_0363AE;   /* other entry of this span */
    case 0x0363A6u: goto L_0363A6;
    case 0x0363C6u: goto L_0363C6;
    case 0x0363CEu: goto L_0363CE;
    default: goto L_03638E;
    }

L_03638E:
    push_long(m, r, 0x036392u);                                        /* 0x03638E jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x036392 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_03638E;                        /* 0x036396 beq.b $3638e */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 3));   /* 0x036398 lsl.w #$3, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x03639A swap d0 */
    r->d[0] = set_word(r->d[0], 0xE0u);                                /* 0x03639C move.w #$e0, d0 */
    push_long(m, r, 0x0363A6u);                                        /* 0x0363A0 jsr $2ac20.l */
    if (s_02AC20(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0363A6:
    if ((r->sr & 4u) != 0u) return leave(r, 0x033806u);                /* 0x0363A6 beq.w $33806 */
    return leave(r, 0x0337C8u);                                        /* 0x0363AA bra.w $337c8 */
L_0363AE:
    push_long(m, r, 0x0363B2u);                                        /* 0x0363AE jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x0363B2 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_0363AE;                        /* 0x0363B6 beq.b $363ae */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 3));   /* 0x0363B8 lsl.w #$3, d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                    /* 0x0363BA move.w d0, d1 */
L_0363BC:
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x0363BC clr.w $58(a2) */
    push_long(m, r, 0x0363C6u);                                        /* 0x0363C0 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_0363C6:
    if ((r->sr & 4u) != 0u) return leave(r, 0x036708u);                /* 0x0363C6 beq.w $36708 */
    push_long(m, r, 0x0363CEu);                                        /* 0x0363CA jsr $33896(pc) */
    return leave(r, 0x033896u);
L_0363CE:
    if (rd16(m, r->a[2] + 0x138u) != 0u) return leave(r, 0x03380Cu);   /* 0x0363CE tst.w $138(a2); 0x0363D2 bne.w $3380c */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 1u));   /* 0x0363D6 dbra d1, $363bc */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_0363BC;                   /* 0x0363D6 dbra d1, $363bc */
    return leave(r, 0x0337C8u);                                        /* 0x0363DA bra.w $337c8 */
}
