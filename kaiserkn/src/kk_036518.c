/* ROM 0x036518: AI handlers 0x036518-0x03659F (targets of the weight table 0x0361DE), ending in 0x0337C8 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

/* ROM 0x001FF4: two PRNG steps: D0 = first word in the high half, second word in the low half. */
static int s_001FF4(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x001FF8u);                                    /* 0x001FF4 jsr $1ffa(pc) */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                   /* 0x001FF8 swap d0 */
    return Kk_001FFA(m, r);                                        /* falls into 0x001FFA */
}

int Kk_036518(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03656Cu: goto L_03656C;   /* other entry of this span */
    case 0x036548u: goto L_036548;
    case 0x036556u: goto L_036556;
    case 0x036568u: goto L_036568;
    case 0x03657Eu: goto L_03657E;
    case 0x03659Cu: goto L_03659C;
    default: goto L_036518;
    }

L_036518:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x13BCu));           /* 0x036518 move.w $13bc(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));        /* 0x03651C add.w d0, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x036510u + (uint32_t)(int16_t)r->d[0])); /* 0x03651E move.w $36510(pc, d0.w), d0 */
    if ((int16_t)r->d[2] > (int16_t)r->d[0]) return leave(r, 0x0337C8u); /* 0x036522 cmp.w d0, d2; 0x036524 bgt.w $337c8 */
    if ((uint16_t)r->d[2] > 0x7Au) goto L_036556;                      /* 0x036528 cmpi.w #$7a, d2; 0x03652C bhi.w $36556 */
    if ((r->d[6] & 0x20000000u) == 0u) goto L_036556;                  /* 0x036530 btst.b #$1d, d6; 0x036534 beq.w $36556 */
    if ((int32_t)rd32(m, r->a[3] + 0x3Cu) > 0) goto L_03654C;          /* 0x036538 tst.l $3c(a3); 0x03653C bgt.b $3654c */
    r->d[0] = set_word(r->d[0], 0x1Bu);                                /* 0x03653E move.w #$1b, d0 */
    push_long(m, r, 0x036548u);                                        /* 0x036542 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_036548:
    return leave(r, 0x0337C8u);                                        /* 0x036548 bra.w $337c8 */
L_03654C:
    r->d[0] = set_word(r->d[0], 7u);                                   /* 0x03654C move.w #$7, d0 */
    push_long(m, r, 0x036556u);                                        /* 0x036550 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_036556:
    push_long(m, r, 0x03655Au);                                        /* 0x036556 jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x03655A andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x33u));          /* 0x03655E addi.w #$33, d0 */
    push_long(m, r, 0x036568u);                                        /* 0x036562 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_036568:
    return leave(r, 0x0337C8u);                                        /* 0x036568 bra.w $337c8 */
L_03656C:
    if ((int16_t)r->d[2] > 0x80) return leave(r, 0x0337C8u);           /* 0x03656C cmpi.w #$80, d2; 0x036570 bgt.w $337c8 */
    r->d[0] = set_word(r->d[0], 0x1Eu);                                /* 0x036574 move.w #$1e, d0 */
    push_long(m, r, 0x03657Eu);                                        /* 0x036578 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03657E:
    if ((r->sr & 4u) != 0u) return leave(r, 0x0337C8u);                /* 0x03657E beq.w $337c8 */
    if ((r->d[6] & 0x80000000u) != 0u) return leave(r, 0x0337C8u);     /* 0x036582 btst.b #$1f, d6; 0x036586 bne.w $337c8 */
    if ((uint16_t)r->d[2] > 0x60u) return leave(r, 0x0337C8u);         /* 0x03658A cmpi.w #$60, d2; 0x03658E bhi.w $337c8 */
    r->d[0] = set_word(r->d[0], 0xFu);                                 /* 0x036592 move.w #$f, d0 */
    push_long(m, r, 0x03659Cu);                                        /* 0x036596 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03659C:
    return leave(r, 0x0337C8u);                                        /* 0x03659C bra.w $337c8 */
}
