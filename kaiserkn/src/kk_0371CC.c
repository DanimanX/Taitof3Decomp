/* ROM 0x0371CC: AI handlers 0x0371CC-0x03723B (targets of the weight table 0x036F3C), ending in 0x0367D6, 0x037014 */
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

int Kk_0371CC(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0371FEu: goto L_0371FE;   /* other entry of this span */
    case 0x0371FAu: goto L_0371FA;
    case 0x03720Eu: goto L_03720E;
    case 0x03721Cu: goto L_03721C;
    case 0x03722Eu: goto L_03722E;
    case 0x03723Au: goto L_03723A;
    default: goto L_0371CC;
    }

L_0371CC:
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x2Cu) + 1u) >= 0) {          /* 0x0371CC tst.b ([$2c, a3], $1); 0x0371D4 bmi.b $371e2 */
        if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x30u) + 1u) >= 0) return leave(r, 0x0367D6u); /* 0x0371D6 tst.b ([$30, a3], $1); 0x0371DE bpl.w $367d6 */
    }
    push_long(m, r, 0x0371E8u);                                        /* 0x0371E2 jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) return -1;
    if ((int16_t)r->d[0] <= 0xA8) return leave(r, 0x037014u);          /* 0x0371E8 cmpi.w #$a8, d0; 0x0371EC ble.w $37014 */
    r->d[0] = set_word(r->d[0], 0x3Du);                                /* 0x0371F0 move.w #$3d, d0 */
    push_long(m, r, 0x0371FAu);                                        /* 0x0371F4 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0371FA:
    return leave(r, 0x0367D6u);                                        /* 0x0371FA bra.w $367d6 */
L_0371FE:
    push_long(m, r, 0x037202u);                                        /* 0x0371FE jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 1u));             /* 0x037202 andi.w #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 4u));             /* 0x037206 addq.w #$4, d0 */
    push_long(m, r, 0x03720Eu);                                        /* 0x037208 jsr $2aa22.l */
    return s_02AA22(m, r);
L_03720E:
    if ((int16_t)rd16(m, r->a[2] + 8u) >= 0x50) goto L_037224;         /* 0x03720E cmpi.w #$50, $8(a2); 0x037214 bge.b $37224 */
    push_long(m, r, 0x03721Cu);                                        /* 0x037216 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03721C:
    if ((int32_t)r->d[7] >= 0) return leave(r, 0x0367D6u);             /* 0x03721C tst.l d7; 0x03721E bpl.w $367d6 */
    goto L_03720E;                                                     /* 0x037222 bra.b $3720e */
L_037224:
    r->d[0] = set_word(r->d[0], 0x2Cu);                                /* 0x037224 move.w #$2c, d0 */
    push_long(m, r, 0x03722Eu);                                        /* 0x037228 jsr $2a9e0.l */
    return leave(r, 0x02A9E0u);
L_03722E:
    if ((int32_t)r->d[7] >= 0) return leave(r, 0x0367D6u);             /* 0x03722E tst.l d7; 0x037230 bpl.w $367d6 */
    push_long(m, r, 0x03723Au);                                        /* 0x037234 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03723A:
    goto L_03722E;                                                     /* 0x03723A bra.b $3722e */
}
