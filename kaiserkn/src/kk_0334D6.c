/* ROM 0x0334D6: return -1 in D0.w if bit 7 of *(A2+0x2C)+1 is clear; otherwise wait via 0x02A8A2 (VBlank task yield). */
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

int Kk_0334D6(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0334ECu: goto L_0334EC;
    default: goto L_0334D6;
    }

L_0334D6:
    r->a[1] = rd32(m, r->a[2] + 0x2Cu);                                /* 0x0334D6 movea.l $2c(a2), a1 */
    if ((int8_t)rd8(m, r->a[1] + 1u) >= 0) goto L_0334F8;              /* 0x0334DA tst.b $1(a1); 0x0334DE bpl.w $334f8 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x0334E2 clr.w $58(a2) */
    push_long(m, r, 0x0334ECu);                                        /* 0x0334E6 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_0334EC:
    if (rd16(m, r->a[2] + 0x138u) == 0u) goto L_0334FE;                /* 0x0334EC tst.w $138(a2); 0x0334F0 beq.w $334fe */
    goto L_0334D6;                                                     /* 0x0334F4 bra.w $334d6 */
L_0334F8:
    r->d[0] = set_word(r->d[0], 0xFFFFu);                              /* 0x0334F8 move.w #$ffff, d0 */
    r->sr = (uint16_t)((r->sr & 0xFFF0u) | 8u);                  /* its flags: a beq / bmi after the rts reads them */
    return rts(m, r);                                                  /* 0x0334FC rts */
L_0334FE:
    r->d[0] = set_word(r->d[0], 0u);                                   /* 0x0334FE move.w #$0, d0 */
    r->sr = (uint16_t)((r->sr & 0xFFF0u) | 4u);                  /* its flags: a beq / bmi after the rts reads them */
    return rts(m, r);                                                  /* 0x033502 rts */
}
