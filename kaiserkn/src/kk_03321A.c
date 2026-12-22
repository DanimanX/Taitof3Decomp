/* ROM 0x03321A: AI distance check segment; exit to 0x030FBC if D2.w < 0x90, else pick move table entry via 0x001FF4 and enter 0x02AAB8 (which yields at 0x000A86). */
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

/* ROM 0x02AA22 up to its first yield: action D0.w to A2+0x58, 8-frame counter in D1. */
static int s_02AA22(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[2] + 0x58u, (uint16_t)r->d[0]);                       /* 0x02AA22 move.w d0, $58(a2) */
    r->d[1] = 7u;                                                      /* 0x02AA26 moveq #$8, d1; 0x02AA28 subq.w #$1, d1 */
    push_long(m, r, 0x02AA32u);                                        /* 0x02AA2E jsr $2a8a2(pc) */
    return yield_02A8A2(m, r);
}

/* ROM 0x02AAB8 up to its first yield: save D0.w/D1/D4 and start the action in D0's high word. */
static int s_02AAB8(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, (uint16_t)r->d[0]);                                /* 0x02AAB8 move.w d0, -(a7) */
    push_long(m, r, r->d[1]);                                          /* 0x02AABA move.l d1, -(a7) */
    push_long(m, r, r->d[4]);                                          /* 0x02AABC move.l d4, -(a7) */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x02AABE swap d0 */
    push_long(m, r, 0x02AAC4u);                                        /* 0x02AAC0 jsr $2aa22(pc) */
    return s_02AA22(m, r);
}

/* ROM 0x001FF4: two PRNG steps: D0 = first word in the high half, second word in the low half. */
static int s_001FF4(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x001FF8u);                                    /* 0x001FF4 jsr $1ffa(pc) */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                   /* 0x001FF8 swap d0 */
    return Kk_001FFA(m, r);                                        /* falls into 0x001FFA */
}

int Kk_03321A(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x033252u: goto L_033252;
    case 0x033268u: goto L_033268;
    case 0x03327Eu: goto L_03327E;
    default: goto L_03321A;
    }

L_03321A:
    if ((uint16_t)r->d[2] < 0x90u) return leave(r, 0x030FBCu);         /* 0x03321A cmpi.w #$90, d2; 0x03321E bcs.w $30fbc */
    push_long(m, r, 0x033228u);                                        /* 0x033222 jsr $1ff4.l */
    if (s_001FF4(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 1u));             /* 0x033228 andi.w #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 2));   /* 0x03322C lsl.w #$2, d0 */
    r->a[0] = rd32(m, 0x033282u + (uint32_t)(int16_t)r->d[0]);         /* 0x03322E movem.l $33280(pc, d0.w), a0 */
    r->a[1] = 0x031DF0u;                                               /* 0x033234 lea.l $31df0.l, a1 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1]));                     /* 0x03323A move.w (a1), d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x03323C swap d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                     /* 0x03323E move.w (a0), d0 */
    r->d[1] = 0x900040u;                                               /* 0x033240 move.l #$900040, d1 */
    r->d[4] = 0x900050u;                                               /* 0x033246 move.l #$900050, d4 */
    push_long(m, r, 0x033252u);                                        /* 0x03324C jsr $2aab8.l */
    return s_02AAB8(m, r);
L_033252:
    if ((r->sr & 4u) != 0u) return leave(r, 0x030FBCu);                /* 0x033252 beq.w $30fbc */
    push_long(m, r, 0x03325Au);                                        /* 0x033256 jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) goto L_03326C;                        /* 0x03325A beq.w $3326c */
    r->d[0] = set_word(r->d[0], 9u);                                   /* 0x03325E move.w #$9, d0 */
    push_long(m, r, 0x033268u);                                        /* 0x033262 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_033268:
    return leave(r, 0x030FBCu);                                        /* 0x033268 bra.w $30fbc */
L_03326C:
    if ((uint16_t)r->d[2] > 0x50u) return leave(r, 0x030FBCu);         /* 0x03326C cmpi.w #$50, d2; 0x033270 bhi.w $30fbc */
    r->d[0] = set_word(r->d[0], 0x38u);                                /* 0x033274 move.w #$38, d0 */
    push_long(m, r, 0x03327Eu);                                        /* 0x033278 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03327E:
    return leave(r, 0x030FBCu);                                        /* 0x03327E bra.w $30fbc */
}
