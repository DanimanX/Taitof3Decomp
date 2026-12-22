/* ROM 0x03707A: CPU fighter AI wait loop: return to 0x0367D6 if both ([$2C,A3],$1) and ([$30,A3],$1) are non-negative, else clear A2+0x58 if (A2+1)&3, update status via Kk_02A770, and yield 1 frame via 0x02A8A2/0x000A86. */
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

int Kk_03707A(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0370AAu: goto L_0370AA;
    default: goto L_03707A;
    }

L_03707A:
    if ((int16_t)rd16(m, rd32(m, r->a[3] + 0x2Cu) + 1u) >= 0) {        /* 0x03707A tst.w ([$2c, a3], $1); 0x037082 bmi.b $37090 */
        if ((int16_t)rd16(m, rd32(m, r->a[3] + 0x30u) + 1u) >= 0) return leave(r, 0x0367D6u); /* 0x037084 tst.w ([$30, a3], $1); 0x03708C bpl.w $367d6 */
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[2] + 1u);          /* 0x037090 move.b $1(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] & 3u);       /* 0x037094 andi.b #$3, d0 */
    if ((uint8_t)r->d[0] != 0u) {                                      /* 0x037098 beq.b $3709e */
        wr16(m, r->a[2] + 0x58u, 0u);                                  /* 0x03709A clr.w $58(a2) */
    }
    push_long(m, r, 0x0370A4u);                                        /* 0x03709E jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    push_long(m, r, 0x0370AAu);                                        /* 0x0370A4 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_0370AA:
    goto L_03707A;                                                     /* 0x0370AA bra.b $3707a */
}
