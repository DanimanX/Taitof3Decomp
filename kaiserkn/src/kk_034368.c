/* ROM 0x034368: fighter AI state segment: update status byte A2+0x67 via Kk_02A770, clear A2+0x58, and yield 1 frame at 0x000A86 via 0x02A8A2. */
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

/* ROM 0x033A20: Z set when the opponent state A3+0x5C is 6, 7 or 8. */
static int s_033A20(const f3mem_t *m, f3regs_t *r)
{
    uint16_t st = rd16(m, r->a[3] + 0x5Cu);
    r->a[7] += 4u;                                                 /* 0x033A38 rts */
    return st == 6u || st == 7u || st == 8u;                       /* 0x033A20..0x033A32 */
}

int Kk_034368(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x034378u: goto L_034378;
    default: goto L_034368;
    }

L_034368:
    push_long(m, r, 0x03436Eu);                                        /* 0x034368 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03436E clr.w $58(a2) */
    push_long(m, r, 0x034378u);                                        /* 0x034372 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_034378:
    push_long(m, r, 0x03437Eu);                                        /* 0x034378 jsr $33a20.l */
    if (s_033A20(m, r)) return leave(r, 0x0337C8u);                    /* 0x03437E beq.w $337c8 */
    if ((r->d[6] & 0x80000000u) != 0u) {                               /* 0x034382 btst.b #$1f, d6; 0x034386 beq.b $343a0 */
        if (rd16(m, r->a[3] + 0x5Cu) == 6u) return leave(r, 0x034FC6u); /* 0x034388 cmpi.w #$6, $5c(a3); 0x03438E beq.w $34fc6 */
        if (rd16(m, r->a[3] + 0x5Cu) == 0xBu) return leave(r, 0x035B8Cu); /* 0x034392 cmpi.w #$b, $5c(a3); 0x034398 beq.w $35b8c */
        goto L_034368;                                                 /* 0x03439C bra.w $34368 */
    }
    return leave(r, 0x0337C8u);                                        /* 0x0343A0 bra.w $337c8 */
}
