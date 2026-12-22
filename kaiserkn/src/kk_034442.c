/* ROM 0x034442: branch on opponent A3+0x3C sign: if negative, clear A2+0x58, update A2+0x67 via Kk_02A770, and yield via 0x02A8A2; else set A2+0x58=1 and yield via 0x02A8A2 (jsr $A86). */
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

int Kk_034442(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x034458u: goto L_034458;
    case 0x034470u: goto L_034470;
    case 0x0344AEu: goto L_0344AE;
    case 0x0344D0u: goto L_0344D0;
    case 0x0344ECu: goto L_0344EC;
    default: goto L_034442;
    }

L_034442:
    if ((int32_t)rd32(m, r->a[3] + 0x3Cu) >= 0) goto L_034464;         /* 0x034442 tst.l $3c(a3); 0x034446 bpl.b $34464 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x034448 clr.w $58(a2) */
    push_long(m, r, 0x034452u);                                        /* 0x03444C jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    push_long(m, r, 0x034458u);                                        /* 0x034452 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_034458:
    if ((r->d[6] & 0x80000000u) == 0u) return leave(r, 0x0337C8u);     /* 0x034458 btst.b #$1f, d6; 0x03445C beq.w $337c8 */
    goto L_034442;                                                     /* 0x034460 bra.w $34442 */
L_034464:
    wr16(m, r->a[2] + 0x58u, 1u);                                      /* 0x034464 move.w #$1, $58(a2) */
    push_long(m, r, 0x034470u);                                        /* 0x03446A jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_034470:
    if (rd16(m, r->a[3] + 0x5Cu) == 6u) return leave(r, 0x034FC6u);    /* 0x034470 cmpi.w #$6, $5c(a3); 0x034476 beq.w $34fc6 */
    if (rd16(m, r->a[3] + 0x5Cu) == 0xBu) return leave(r, 0x035B8Cu);  /* 0x03447A cmpi.w #$b, $5c(a3); 0x034480 beq.w $35b8c */
    if ((uint16_t)r->d[2] > 0x80u) goto L_034464;                      /* 0x034484 cmpi.w #$80, d2; 0x034488 bhi.w $34464 */
L_03448C:
    if ((r->d[6] & 0x80000000u) == 0u) goto L_0344C6;                  /* 0x03448C btst.b #$1f, d6; 0x034490 beq.w $344c6 */
    if ((int32_t)rd32(m, r->a[3] + 0x3Cu) < 0) {                       /* 0x034494 tst.l $3c(a3); 0x034498 bpl.w $344a4 */
        if ((uint16_t)r->d[3] < 0x40u) goto L_0344C6;                  /* 0x03449C cmpi.w #$40, d3; 0x0344A0 bcs.w $344c6 */
    }
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x0344A4 clr.w $58(a2) */
    push_long(m, r, 0x0344AEu);                                        /* 0x0344A8 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_0344AE:
    if (rd16(m, r->a[3] + 0x5Cu) == 6u) return leave(r, 0x034FC6u);    /* 0x0344AE cmpi.w #$6, $5c(a3); 0x0344B4 beq.w $34fc6 */
    if (rd16(m, r->a[3] + 0x5Cu) == 0xBu) return leave(r, 0x035B8Cu);  /* 0x0344B8 cmpi.w #$b, $5c(a3); 0x0344BE beq.w $35b8c */
    goto L_03448C;                                                     /* 0x0344C2 bra.w $3448c */
L_0344C6:
    r->d[0] = set_word(r->d[0], 0x32u);                                /* 0x0344C6 move.w #$32, d0 */
    push_long(m, r, 0x0344D0u);                                        /* 0x0344CA jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0344D0:
    if ((uint16_t)r->d[2] > 0x55u) return leave(r, 0x0337C8u);         /* 0x0344D0 cmpi.w #$55, d2; 0x0344D4 bhi.w $337c8 */
    push_long(m, r, 0x0344DEu);                                        /* 0x0344D8 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0337C8u);           /* 0x0344DE beq.w $337c8 */
    r->d[0] = set_word(r->d[0], 0x37u);                                /* 0x0344E2 move.w #$37, d0 */
    push_long(m, r, 0x0344ECu);                                        /* 0x0344E6 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0344EC:
    return leave(r, 0x0337C8u);                                        /* 0x0344EC bra.w $337c8 */
}
