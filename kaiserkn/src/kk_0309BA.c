/* ROM 0x0309BA: AI handlers 0x0309BA-0x030A3F (targets of the jump table 0x0304D6), ending in 0x02FDDE */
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

int Kk_0309BA(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0309EAu: goto L_0309EA;
    case 0x030A22u: goto L_030A22;
    case 0x030A3Cu: goto L_030A3C;
    default: goto L_0309BA;
    }

L_0309BA:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x02FDDEu);             /* 0x0309BA tst.l d6; 0x0309BC bpl.w $2fdde */
    if (rd16(m, r->a[3] + 0x5Cu) == 6u) return leave(r, 0x030B7Cu);    /* 0x0309C0 cmpi.w #$6, $5c(a3); 0x0309C6 beq.w $30b7c */
    if (rd16(m, r->a[3] + 0x5Cu) == 0xBu) return leave(r, 0x030E5Au);  /* 0x0309CA cmpi.w #$b, $5c(a3); 0x0309D0 beq.w $30e5a */
    if ((int32_t)rd32(m, r->a[3] + 0x3Cu) < 0) goto L_0309EC;          /* 0x0309D4 tst.l $3c(a3); 0x0309D8 bmi.b $309ec */
    push_long(m, r, 0x0309E0u);                                        /* 0x0309DA jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x0309E0 clr.w $58(a2) */
    push_long(m, r, 0x0309EAu);                                        /* 0x0309E4 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_0309EA:
    goto L_0309BA;                                                     /* 0x0309EA bra.b $309ba */
L_0309EC:
    if ((uint16_t)r->d[2] < 0xA0u) return leave(r, 0x030A40u);         /* 0x0309EC cmpi.w #$a0, d2; 0x0309F0 bcs.b $30a40 */
L_0309F2:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x02FDDEu);             /* 0x0309F2 tst.l d6; 0x0309F4 bpl.w $2fdde */
    if (rd16(m, r->a[3] + 0x5Cu) == 6u) return leave(r, 0x030B7Cu);    /* 0x0309F8 cmpi.w #$6, $5c(a3); 0x0309FE beq.w $30b7c */
    if (rd16(m, r->a[3] + 0x5Cu) == 0xBu) return leave(r, 0x030E5Au);  /* 0x030A02 cmpi.w #$b, $5c(a3); 0x030A08 beq.w $30e5a */
    if ((uint16_t)r->d[2] <= 0x88u) goto L_030A24;                     /* 0x030A0C cmpi.w #$88, d2; 0x030A10 bls.b $30a24 */
L_030A12:
    push_long(m, r, 0x030A18u);                                        /* 0x030A12 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x030A18 clr.w $58(a2) */
    push_long(m, r, 0x030A22u);                                        /* 0x030A1C jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_030A22:
    goto L_0309F2;                                                     /* 0x030A22 bra.b $309f2 */
L_030A24:
    if ((int16_t)r->d[3] > 0x54) goto L_030A12;                        /* 0x030A24 cmpi.w #$54, d3; 0x030A28 bgt.b $30a12 */
    push_long(m, r, 0x030A2Eu);                                        /* 0x030A2A jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 1u));             /* 0x030A2E andi.w #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0xAu));           /* 0x030A32 addi.w #$a, d0 */
    push_long(m, r, 0x030A3Cu);                                        /* 0x030A36 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_030A3C:
    return leave(r, 0x02FDDEu);                                        /* 0x030A3C bra.w $2fdde */
}
