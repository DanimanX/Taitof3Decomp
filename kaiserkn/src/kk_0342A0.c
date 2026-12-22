/* ROM 0x0342A0: AI handlers 0x0342A0-0x0342ED (beq 033C96), ending in 0x0337C8, 0x03433C, 0x034442 */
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

/* ROM 0x033A20: Z set when the opponent state A3+0x5C is 6, 7 or 8. */
static int s_033A20(const f3mem_t *m, f3regs_t *r)
{
    uint16_t st = rd16(m, r->a[3] + 0x5Cu);
    r->a[7] += 4u;                                                 /* 0x033A38 rts */
    return st == 6u || st == 7u || st == 8u;                       /* 0x033A20..0x033A32 */
}

int Kk_0342A0(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0342C4u: goto L_0342C4;
    default: goto L_0342A0;
    }

L_0342A0:
    push_long(m, r, 0x0342A6u);                                        /* 0x0342A0 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x03433Cu);           /* 0x0342A6 beq.w $3433c */
    push_long(m, r, 0x0342B0u);                                        /* 0x0342AA jsr $1ff4.l */
    if (s_001FF4(m, r) < 0) return -1;
    if ((r->d[0] & 0x1u) == 0u) return leave(r, 0x034442u);            /* 0x0342B0 btst.b #$0, d0; 0x0342B4 beq.w $34442 */
L_0342B8:
    wr16(m, r->a[2] + 0x58u, 1u);                                      /* 0x0342B8 move.w #$1, $58(a2) */
    push_long(m, r, 0x0342C4u);                                        /* 0x0342BE jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_0342C4:
    push_long(m, r, 0x0342CAu);                                        /* 0x0342C4 jsr $33a20.l */
    if (s_033A20(m, r)) return leave(r, 0x0337C8u);                    /* 0x0342CA beq.w $337c8 */
    if ((r->d[6] & 0x80000000u) == 0u) return leave(r, 0x0337C8u);     /* 0x0342CE btst.b #$1f, d6; 0x0342D2 beq.w $337c8 */
    if (rd16(m, r->a[3] + 0x5Cu) == 6u) return leave(r, 0x034FC6u);    /* 0x0342D6 cmpi.w #$6, $5c(a3); 0x0342DC beq.w $34fc6 */
    if (rd16(m, r->a[3] + 0x5Cu) == 0xBu) return leave(r, 0x035B8Cu);  /* 0x0342E0 cmpi.w #$b, $5c(a3); 0x0342E6 beq.w $35b8c */
    goto L_0342B8;                                                     /* 0x0342EA bra.w $342b8 */
}
