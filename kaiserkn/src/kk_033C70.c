/* ROM 0x033C70: AI handlers 0x033C70-0x033CD5 (bhi 033C9E), ending in 0x0337C8, 0x033DD2, 0x033EE8 */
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

int Kk_033C70(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x033C8Cu: goto L_033C8C;   /* other entry of this span */
    case 0x033C80u: goto L_033C80;
    default: goto L_033C70;
    }

L_033C70:
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x033C70 clr.w $58(a2) */
    push_long(m, r, 0x033C7Au);                                        /* 0x033C74 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    push_long(m, r, 0x033C80u);                                        /* 0x033C7A jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_033C80:
    if ((r->d[6] & 0x20000000u) != 0u) goto L_033C70;                  /* 0x033C80 btst.b #$1d, d6; 0x033C84 bne.w $33c70 */
    return leave(r, 0x0337C8u);                                        /* 0x033C88 bra.w $337c8 */
L_033C8C:
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x033C8C clr.w $138(a2) */
    if (rd16(m, r->a[3] + 0x58u) == 6u) return leave(r, 0x0342A0u);    /* 0x033C90 cmpi.w #$6, $58(a3); 0x033C96 beq.w $342a0 */
    if ((uint16_t)r->d[2] <= 0xEBu) {                                  /* 0x033C9A cmpi.w #$eb, d2; 0x033C9E bhi.b $33cbc */
        if ((uint16_t)r->d[2] > 0xC0u) return leave(r, 0x033DD2u);     /* 0x033CA0 cmpi.w #$c0, d2; 0x033CA4 bhi.w $33dd2 */
        if ((uint16_t)r->d[2] > 0xA0u) return leave(r, 0x033EE8u);     /* 0x033CA8 cmpi.w #$a0, d2; 0x033CAC bhi.w $33ee8 */
        if ((uint16_t)r->d[2] > 0x70u) return leave(r, 0x033FC8u);     /* 0x033CB0 cmpi.w #$70, d2; 0x033CB4 bhi.w $33fc8 */
        return leave(r, 0x0340F0u);                                    /* 0x033CB8 bra.w $340f0 */
    }
    if (rd32(m, r->a[3] + 0x34u) == 0u) return leave(r, 0x03422Cu);    /* 0x033CBC tst.l $34(a3); 0x033CC0 beq.w $3422c */
    if (rd16(m, r->a[3] + 0x5Au) == 6u) return leave(r, 0x03422Cu);    /* 0x033CC4 cmpi.w #$6, $5a(a3); 0x033CCA beq.w $3422c */
    r->a[0] = 0x033CD6u;                                               /* 0x033CCE lea.l $33cd6(pc), a0 */
    return leave(r, 0x0341F4u);                                        /* 0x033CD2 bra.w $341f4 */
}
