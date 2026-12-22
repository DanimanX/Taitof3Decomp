/* ROM 0x034FC6: choice by distance against an attack of kind 2 or another; 0x035046 blocks while bit 29 of D6 lasts */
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

int Kk_034FC6(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x034FE4u: goto L_034FE4;
    case 0x034FF2u: goto L_034FF2;
    case 0x03501Au: goto L_03501A;
    case 0x035030u: goto L_035030;
    case 0x035056u: goto L_035056;
    default: goto L_034FC6;
    }

L_034FC6:
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x034FC6 clr.w $138(a2) */
    push_long(m, r, 0x034FD0u);                                        /* 0x034FCA jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0338FEu);           /* 0x034FD0 beq.w $338fe */
    if (rd16(m, r->a[3] + 0x56u) == 2u) goto L_035002;                 /* 0x034FD4 cmpi.w #$2, $56(a3); 0x034FDA beq.w $35002 */
    push_long(m, r, 0x034FE4u);                                        /* 0x034FDE jsr $3508e.l */
    return leave(r, 0x03508Eu);
L_034FE4:
    if ((r->sr & 4u) != 0u) return leave(r, 0x0337C8u);                /* 0x034FE4 beq.w $337c8 */
    r->a[0] = 0x035040u;                                               /* 0x034FE8 lea.l $35040(pc), a0 */
    push_long(m, r, 0x034FF2u);                                        /* 0x034FEC jsr $35062.l */
    return leave(r, 0x035062u);
L_034FF2:
    if ((r->sr & 4u) != 0u) return leave(r, 0x0337C8u);                /* 0x034FF2 beq.w $337c8 */
    if ((uint16_t)r->d[2] < 0x58u) goto L_035046;                      /* 0x034FF6 cmpi.w #$58, d2; 0x034FFA bcs.w $35046 */
    return leave(r, 0x036792u);                                        /* 0x034FFE bra.w $36792 */
L_035002:
    r->d[0] = set_word(r->d[0], 0x3Cu);                                /* 0x035002 move.w #$3c, d0 */
L_035006:
    if ((int16_t)rd16(m, r->a[3] + 0x62u) > 8) goto L_035026;          /* 0x035006 cmpi.w #$8, $62(a3); 0x03500C bgt.w $35026 */
    push_long(m, r, r->d[0]);                                          /* 0x035010 movem.l d0, -(a7) */
    push_long(m, r, 0x03501Au);                                        /* 0x035014 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03501A:
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x03501A movem.l (a7)+, d0 */
    r->a[7] += 4u;
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 1u));   /* 0x03501E dbra d0, $35006 */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_035006;                   /* 0x03501E dbra d0, $35006 */
    return leave(r, 0x0337C8u);                                        /* 0x035022 bra.w $337c8 */
L_035026:
    r->a[0] = 0x035040u;                                               /* 0x035026 lea.l $35040(pc), a0 */
    push_long(m, r, 0x035030u);                                        /* 0x03502A jsr $35062.l */
    return leave(r, 0x035062u);
L_035030:
    if ((r->sr & 4u) != 0u) return leave(r, 0x0337C8u);                /* 0x035030 beq.w $337c8 */
    if ((uint16_t)r->d[2] >= 0xA0u) {                                  /* 0x035034 cmpi.w #$a0, d2; 0x035038 bcs.w $35046 */
        return leave(r, 0x036792u);                                    /* 0x03503C bra.w $36792 */
    }
L_035046:
    push_long(m, r, 0x03504Cu);                                        /* 0x035046 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03504C clr.w $58(a2) */
    push_long(m, r, 0x035056u);                                        /* 0x035050 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_035056:
    if ((r->d[6] & 0x20000000u) == 0u) return leave(r, 0x0337C8u);     /* 0x035056 btst.b #$1d, d6; 0x03505A beq.w $337c8 */
    goto L_035046;                                                     /* 0x03505E bra.w $35046 */
}
