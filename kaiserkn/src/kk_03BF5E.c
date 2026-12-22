/* ROM 0x03BF5E: AI handlers 0x03BF5E-0x03BFCD (targets of the weight table 0x03BCD0), ending in 0x03B6E0, 0x03BDA8 */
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

int Kk_03BF5E(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03BF90u: goto L_03BF90;   /* other entry of this span */
    case 0x03BF8Cu: goto L_03BF8C;
    case 0x03BFA0u: goto L_03BFA0;
    case 0x03BFAEu: goto L_03BFAE;
    case 0x03BFC0u: goto L_03BFC0;
    case 0x03BFCCu: goto L_03BFCC;
    default: goto L_03BF5E;
    }

L_03BF5E:
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x2Cu) + 1u) >= 0) {          /* 0x03BF5E tst.b ([$2c, a3], $1); 0x03BF66 bmi.b $3bf74 */
        if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x30u) + 1u) >= 0) return leave(r, 0x03B6E0u); /* 0x03BF68 tst.b ([$30, a3], $1); 0x03BF70 bpl.w $3b6e0 */
    }
    push_long(m, r, 0x03BF7Au);                                        /* 0x03BF74 jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) return -1;
    if ((int16_t)r->d[0] <= 0xA0) return leave(r, 0x03BDA8u);          /* 0x03BF7A cmpi.w #$a0, d0; 0x03BF7E ble.w $3bda8 */
    r->d[0] = set_word(r->d[0], 0xAu);                                 /* 0x03BF82 move.w #$a, d0 */
    push_long(m, r, 0x03BF8Cu);                                        /* 0x03BF86 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03BF8C:
    return leave(r, 0x03B6E0u);                                        /* 0x03BF8C bra.w $3b6e0 */
L_03BF90:
    push_long(m, r, 0x03BF94u);                                        /* 0x03BF90 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 1u));             /* 0x03BF94 andi.w #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 4u));             /* 0x03BF98 addq.w #$4, d0 */
    push_long(m, r, 0x03BFA0u);                                        /* 0x03BF9A jsr $2aa22.l */
    return s_02AA22(m, r);
L_03BFA0:
    if ((int16_t)rd16(m, r->a[2] + 8u) >= 0x50) goto L_03BFB6;         /* 0x03BFA0 cmpi.w #$50, $8(a2); 0x03BFA6 bge.b $3bfb6 */
    push_long(m, r, 0x03BFAEu);                                        /* 0x03BFA8 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03BFAE:
    if ((int32_t)r->d[7] >= 0) return leave(r, 0x03B6E0u);             /* 0x03BFAE tst.l d7; 0x03BFB0 bpl.w $3b6e0 */
    goto L_03BFA0;                                                     /* 0x03BFB4 bra.b $3bfa0 */
L_03BFB6:
    r->d[0] = set_word(r->d[0], 0x2Cu);                                /* 0x03BFB6 move.w #$2c, d0 */
    push_long(m, r, 0x03BFC0u);                                        /* 0x03BFBA jsr $2a9e0.l */
    return leave(r, 0x02A9E0u);
L_03BFC0:
    if ((int32_t)r->d[7] >= 0) return leave(r, 0x03B6E0u);             /* 0x03BFC0 tst.l d7; 0x03BFC2 bpl.w $3b6e0 */
    push_long(m, r, 0x03BFCCu);                                        /* 0x03BFC6 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03BFCC:
    goto L_03BFC0;                                                     /* 0x03BFCC bra.b $3bfc0 */
}
