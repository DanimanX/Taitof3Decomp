/* ROM 0x03469A: AI handlers 0x03469A-0x0346F5 (reached by call 0x03469E), ending in 0x0346FA, 0x034FC6, 0x035B8C */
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

int Kk_03469A(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0346AEu: goto L_0346AE;
    case 0x0346F4u: goto L_0346F4;
    default: goto L_03469A;
    }

L_03469A:
    wr32(m, r->a[2] + 0x134u, r->a[0]);                                /* 0x03469A move.l a0, $134(a2) */
    push_long(m, r, 0x0346A4u);                                        /* 0x03469E jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x0346A4 clr.w $58(a2) */
    push_long(m, r, 0x0346AEu);                                        /* 0x0346A8 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_0346AE:
    if (rd16(m, r->a[3] + 0x5Au) == 0x37u) return leave(r, 0x035B8Cu); /* 0x0346AE cmpi.w #$37, $5a(a3); 0x0346B4 beq.w $35b8c */
    if (rd16(m, r->a[3] + 0x5Cu) == 6u) return leave(r, 0x034FC6u);    /* 0x0346B8 cmpi.w #$6, $5c(a3); 0x0346BE beq.w $34fc6 */
    if (rd16(m, r->a[3] + 0x5Cu) == 0xBu) return leave(r, 0x035B8Cu);  /* 0x0346C2 cmpi.w #$b, $5c(a3); 0x0346C8 beq.w $35b8c */
    push_long(m, r, 0x0346D2u);                                        /* 0x0346CC jsr $33a20.l */
    if (!s_033A20(m, r)) {                                             /* 0x0346D2 beq.b $346f4 */
        if (rd16(m, r->a[2] + 0x138u) == 0u) {                         /* 0x0346D4 tst.w $138(a2); 0x0346D8 bne.b $346f4 */
            r->a[0] = rd32(m, r->a[2] + 0x134u);                       /* 0x0346DA movea.l $134(a2), a0 */
            if ((uint16_t)r->d[2] > rd16(m, r->a[0] + 2u)) return leave(r, 0x0346FAu); /* 0x0346DE cmp.w $2(a0), d2; 0x0346E2 bhi.b $346fa */
            if ((uint16_t)r->d[3] > rd16(m, r->a[0] + 4u)) return leave(r, 0x0346FAu); /* 0x0346E4 cmp.w $4(a0), d3; 0x0346E8 bhi.b $346fa */
            r->d[0] = set_word(r->d[0], 0u);                           /* 0x0346EA clr.w d0 */
            r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));             /* 0x0346EC move.w (a0), d0 */
            push_long(m, r, 0x0346F4u);                                /* 0x0346EE jsr $2a96a.l */
            r->pc = 0x02A96Au;
            if (Kk_02A96A(m, r) < 0) return -1;
            if (r->pc == 0x000A86u) return 0;
            r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
        }
    }
L_0346F4:
    return rts(m, r);                                                  /* 0x0346F4 rts */
}
