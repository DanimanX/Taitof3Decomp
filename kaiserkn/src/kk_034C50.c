/* ROM 0x034C50: AI handlers 0x034C50-0x034CD7 (jsr 034FA8), ending in 0x0337C8 */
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

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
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

int Kk_034C50(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x034CBCu: goto L_034CBC;   /* other entry of this span */
    case 0x034C56u: goto L_034C56;
    case 0x034C6Eu: goto L_034C6E;
    case 0x034C78u: goto L_034C78;
    case 0x034CACu: goto L_034CAC;
    case 0x034CD4u: goto L_034CD4;
    default: goto L_034C50;
    }

L_034C50:
    push_long(m, r, 0x034C56u);                                        /* 0x034C50 jsr $347fc.l */
    return leave(r, 0x0347FCu);
L_034C56:
    if ((r->sr & 8u) != 0u) goto L_034C72;                             /* 0x034C56 bmi.w $34c72 */
    if ((uint16_t)r->d[2] < 0xA0u) goto L_034CB0;                      /* 0x034C5A cmpi.w #$a0, d2; 0x034C5E bcs.w $34cb0 */
    wr16(m, r->a[2] + 0x58u, 1u);                                      /* 0x034C62 move.w #$1, $58(a2) */
    push_long(m, r, 0x034C6Eu);                                        /* 0x034C68 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_034C6E:
    goto L_034C50;                                                     /* 0x034C6E bra.w $34c50 */
L_034C72:
    push_long(m, r, 0x034C78u);                                        /* 0x034C72 jsr $347fc.l */
    return leave(r, 0x0347FCu);
L_034C78:
    if ((r->sr & 4u) != 0u) goto L_034CB6;                             /* 0x034C78 beq.w $34cb6 */
    push_long(m, r, 0x034C82u);                                        /* 0x034C7C jsr $2add8.l */
    if (Kk_02ADD8(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x132u, (uint16_t)r->d[0]);                      /* 0x034C82 move.w d0, $132(a2) */
    r->d[0] = set_word(r->d[0], 8u);                                   /* 0x034C86 move.w #$8, d0 */
    push_long(m, r, 0x034C90u);                                        /* 0x034C8A jsr $2ac72.l */
    if (Kk_02AC72(m, r) < 0) return -1;
    if ((int16_t)r->d[0] <= (int16_t)rd16(m, r->a[2] + 0x132u)) goto L_034CB0; /* 0x034C90 cmp.w $132(a2), d0; 0x034C94 ble.w $34cb0 */
    if ((uint16_t)r->d[2] < 0xA0u) goto L_034CB0;                      /* 0x034C98 cmpi.w #$a0, d2; 0x034C9C bcs.w $34cb0 */
    wr16(m, r->a[2] + 0x58u, 1u);                                      /* 0x034CA0 move.w #$1, $58(a2) */
    push_long(m, r, 0x034CACu);                                        /* 0x034CA6 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_034CAC:
    goto L_034C72;                                                     /* 0x034CAC bra.w $34c72 */
L_034CB0:
    r->d[0] = set_word(r->d[0], 0xFFFFu);                              /* 0x034CB0 move.w #$ffff, d0 */
    r->sr = (uint16_t)((r->sr & 0xFFF0u) | 8u);                  /* its flags: a beq / bmi after the rts reads them */
    return rts(m, r);                                                  /* 0x034CB4 rts */
L_034CB6:
    r->d[0] = set_word(r->d[0], 0u);                                   /* 0x034CB6 move.w #$0, d0 */
    r->sr = (uint16_t)((r->sr & 0xFFF0u) | 4u);                  /* its flags: a beq / bmi after the rts reads them */
    return rts(m, r);                                                  /* 0x034CBA rts */
L_034CBC:
    push_long(m, r, 0x034CC0u);                                        /* 0x034CBC jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 5u));             /* 0x034CC0 andi.w #$5, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));        /* 0x034CC4 add.w d0, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x034CD8u + (uint32_t)(int16_t)r->d[0])); /* 0x034CC6 move.w $34cd8(pc, d0.w), d0 */
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0337C8u);           /* 0x034CCA beq.w $337c8 */
    push_long(m, r, 0x034CD4u);                                        /* 0x034CCE jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_034CD4:
    return leave(r, 0x0337C8u);                                        /* 0x034CD4 bra.w $337c8 */
}
