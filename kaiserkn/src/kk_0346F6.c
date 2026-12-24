/* ROM 0x0346F6: AI handlers 0x0346F6-0x034757 (jsr 0343FE), ending in 0x034FC6, 0x035B8C */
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

/* ROM 0x033A20: Z set when the opponent state A3+0x5C is 6, 7 or 8. */
static int s_033A20(const f3mem_t *m, f3regs_t *r)
{
    uint16_t st = rd16(m, r->a[3] + 0x5Cu);
    r->a[7] += 4u;                                                 /* 0x033A38 rts */
    return st == 6u || st == 7u || st == 8u;                       /* 0x033A20..0x033A32 */
}

int Kk_0346F6(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0346FAu: goto L_0346FA;
    case 0x03470Au: goto L_03470A;
    case 0x034756u: goto L_034756;
    default: goto L_0346F6;
    }

L_0346F6:
    wr32(m, r->a[2] + 0x134u, r->a[0]);                                /* 0x0346F6 move.l a0, $134(a2) */
L_0346FA:
    push_long(m, r, 0x034700u);                                        /* 0x0346FA jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x034700 clr.w $58(a2) */
    push_long(m, r, 0x03470Au);                                        /* 0x034704 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03470A:
    if (rd16(m, r->a[3] + 0x5Au) == 0x37u) return leave(r, 0x035B8Cu); /* 0x03470A cmpi.w #$37, $5a(a3); 0x034710 beq.w $35b8c */
    if (rd16(m, r->a[3] + 0x5Cu) == 6u) return leave(r, 0x034FC6u);    /* 0x034714 cmpi.w #$6, $5c(a3); 0x03471A beq.w $34fc6 */
    if (rd16(m, r->a[3] + 0x5Cu) == 0xBu) return leave(r, 0x035B8Cu);  /* 0x03471E cmpi.w #$b, $5c(a3); 0x034724 beq.w $35b8c */
    push_long(m, r, 0x03472Eu);                                        /* 0x034728 jsr $33a20.l */
    if (!s_033A20(m, r)) {                                             /* 0x03472E beq.b $34756 */
        if ((r->d[6] & 0x80000000u) != 0u) {                           /* 0x034730 btst.b #$1f, d6; 0x034734 beq.b $34756 */
            if ((int32_t)rd32(m, r->a[3] + 0x3Cu) >= 0) goto L_0346FA; /* 0x034736 tst.l $3c(a3); 0x03473A bpl.b $346fa */
            r->a[0] = rd32(m, r->a[2] + 0x134u);                       /* 0x03473C movea.l $134(a2), a0 */
            if ((uint16_t)r->d[2] > rd16(m, r->a[0] + 2u)) goto L_0346FA; /* 0x034740 cmp.w $2(a0), d2; 0x034744 bhi.b $346fa */
            if ((uint16_t)r->d[3] > rd16(m, r->a[0] + 4u)) goto L_0346FA; /* 0x034746 cmp.w $4(a0), d3; 0x03474A bhi.b $346fa */
            r->d[0] = set_word(r->d[0], 0u);                           /* 0x03474C clr.w d0 */
            r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));             /* 0x03474E move.w (a0), d0 */
            push_long(m, r, 0x034756u);                                /* 0x034750 jsr $2a96a.l */
            r->pc = 0x02A96Au;
            if (Kk_02A96A(m, r) < 0) return -1;
            if (r->pc == 0x000A86u) return 0;
            r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
        }
    }
L_034756:
    return rts(m, r);                                                  /* 0x034756 rts */
}
