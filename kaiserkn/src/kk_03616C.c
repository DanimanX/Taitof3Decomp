/* ROM 0x03616C: AI handlers 0x03616C-0x0361B9 (bmi 03613A), ending in 0x0337C8 */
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

/* ROM 0x001FF4: two PRNG steps: D0 = first word in the high half, second word in the low half. */
static int s_001FF4(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x001FF8u);                                    /* 0x001FF4 jsr $1ffa(pc) */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                   /* 0x001FF8 swap d0 */
    return Kk_001FFA(m, r);                                        /* falls into 0x001FFA */
}

int Kk_03616C(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x036188u: goto L_036188;   /* other entry of this span */
    case 0x036184u: goto L_036184;
    case 0x036198u: goto L_036198;
    case 0x0361B6u: goto L_0361B6;
    default: goto L_03616C;
    }

L_03616C:
    r->d[0] = set_word(r->d[0], 5u);                                   /* 0x03616C move.w #$5, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x036170 swap d0 */
    r->a[0] = 0x0345DAu;                                               /* 0x036172 lea.l $345da.l, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                     /* 0x036178 move.w (a0), d0 */
    r->d[1] = rd32(m, r->a[0] + 2u);                                   /* 0x03617A move.l $2(a0), d1 */
    push_long(m, r, 0x036184u);                                        /* 0x03617E jsr $2aa50.l */
    r->pc = 0x02AA50u;
    if (Kk_02AA50(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_036184:
    return leave(r, 0x0337C8u);                                        /* 0x036184 bra.w $337c8 */
L_036188:
    push_long(m, r, 0x03618Eu);                                        /* 0x036188 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03618E clr.w $58(a2) */
    push_long(m, r, 0x036198u);                                        /* 0x036192 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_036198:
    if ((int16_t)rd16(m, r->a[3] + 0x62u) < 0x20) goto L_036188;       /* 0x036198 cmpi.w #$20, $62(a3); 0x03619E blt.w $36188 */
    push_long(m, r, 0x0361A6u);                                        /* 0x0361A2 jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x0361A6 andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));        /* 0x0361AA add.w d0, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x0361BAu + (uint32_t)(int16_t)r->d[0])); /* 0x0361AC move.w $361ba(pc, d0.w), d0 */
    push_long(m, r, 0x0361B6u);                                        /* 0x0361B0 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0361B6:
    return leave(r, 0x0337C8u);                                        /* 0x0361B6 bra.w $337c8 */
}
