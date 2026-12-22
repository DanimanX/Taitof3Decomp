/* ROM 0x031FAC: store table pointer A0 at A2+0x134, clear A2+0x58, and enter 0x02A8A2 (which yields 1 frame at 0x000A86). */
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

int Kk_031FAC(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x031FBAu: goto L_031FBA;
    case 0x031FEEu: goto L_031FEE;
    default: goto L_031FAC;
    }

L_031FAC:
    wr32(m, r->a[2] + 0x134u, r->a[0]);                                /* 0x031FAC move.l a0, $134(a2) */
L_031FB0:
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x031FB0 clr.w $58(a2) */
    push_long(m, r, 0x031FBAu);                                        /* 0x031FB4 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_031FBA:
    push_long(m, r, 0x031FC0u);                                        /* 0x031FBA jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    push_long(m, r, 0x031FC6u);                                        /* 0x031FC0 jsr $3124a.l */
    if (Kk_03124A(m, r) < 0) return -1;
    if ((uint8_t)r->d[0] == 0u) goto L_031FF2;                         /* 0x031FC6 tst.b d0; 0x031FC8 beq.b $31ff2 */
    if ((r->d[6] & 0x80000000u) == 0u) goto L_031FF2;                  /* 0x031FCA btst.b #$1f, d6; 0x031FCE beq.b $31ff2 */
    if ((int32_t)rd32(m, r->a[3] + 0x3Cu) >= 0) goto L_031FB0;         /* 0x031FD0 tst.l $3c(a3); 0x031FD4 bpl.b $31fb0 */
    r->a[0] = rd32(m, r->a[2] + 0x134u);                               /* 0x031FD6 movea.l $134(a2), a0 */
    if ((uint16_t)r->d[2] > rd16(m, r->a[0] + 2u)) goto L_031FB0;      /* 0x031FDA cmp.w $2(a0), d2; 0x031FDE bhi.b $31fb0 */
    if ((uint16_t)r->d[3] > rd16(m, r->a[0] + 4u)) goto L_031FB0;      /* 0x031FE0 cmp.w $4(a0), d3; 0x031FE4 bhi.b $31fb0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                     /* 0x031FE6 move.w (a0), d0 */
    push_long(m, r, 0x031FEEu);                                        /* 0x031FE8 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_031FEE:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFFu;                         /* 0x031FEE move.b #$ff, d0 */
L_031FF2:
    return rts(m, r);                                                  /* 0x031FF2 rts */
}
