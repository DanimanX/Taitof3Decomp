/* ROM 0x030B86: AI handlers 0x030B86-0x030C2F (targets of the jump table 0x0304D6), ending in 0x02FDDE */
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

int Kk_030B86(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x030C14u: goto L_030C14;
    case 0x030BE6u: goto L_030BE6;   /* other entry of this span */
    case 0x030BB2u: goto L_030BB2;
    case 0x030BC2u: goto L_030BC2;
    case 0x030BE2u: goto L_030BE2;
    case 0x030C12u: goto L_030C12;
    case 0x030C2Eu: goto L_030C2E;
    default: goto L_030B86;
    }

L_030B86:
    push_long(m, r, 0x030B8Cu);                                        /* 0x030B86 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x030F64u);           /* 0x030B8C beq.w $30f64 */
    push_long(m, r, 0x030B96u);                                        /* 0x030B90 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
L_030B96:
    if (rd16(m, r->a[3] + 0x5Cu) != 2u) return leave(r, 0x02FDDEu);    /* 0x030B96 cmpi.w #$2, $5c(a3); 0x030B9C bne.w $2fdde */
    if ((uint16_t)r->d[2] <= 0x48u) goto L_030BB4;                     /* 0x030BA0 cmpi.w #$48, d2; 0x030BA4 bls.b $30bb4 */
    wr16(m, r->a[2] + 0x58u, 1u);                                      /* 0x030BA6 move.w #$1, $58(a2) */
    push_long(m, r, 0x030BB2u);                                        /* 0x030BAC jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_030BB2:
    goto L_030B96;                                                     /* 0x030BB2 bra.b $30b96 */
L_030BB4:
    if ((int32_t)r->d[6] >= 0) goto L_030BC4;                          /* 0x030BB4 tst.l d6; 0x030BB6 bpl.b $30bc4 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x030BB8 clr.w $58(a2) */
    push_long(m, r, 0x030BC2u);                                        /* 0x030BBC jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_030BC2:
    goto L_030BB4;                                                     /* 0x030BC2 bra.b $30bb4 */
L_030BC4:
    r->d[0] = 0u;                                                      /* 0x030BC4 moveq #$0, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFBu;                         /* 0x030BC6 move.b #$fb, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) != 0u) {                       /* 0x030BCA btst.b #$0, $c(a2); 0x030BD0 beq.b $30bd6 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xF7u;                     /* 0x030BD2 move.b #$f7, d0 */
    }
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x030BD6 swap d0 */
    r->d[0] = set_word(r->d[0], 9u);                                   /* 0x030BD8 move.w #$9, d0 */
    push_long(m, r, 0x030BE2u);                                        /* 0x030BDC jsr $2a902.l */
    r->pc = 0x02A902u;
    if (Kk_02A902(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_030BE2:
    return leave(r, 0x02FDDEu);                                        /* 0x030BE2 bra.w $2fdde */
L_030BE6:
    push_long(m, r, 0x030BECu);                                        /* 0x030BE6 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x030F64u);           /* 0x030BEC beq.w $30f64 */
    push_long(m, r, 0x030BF4u);                                        /* 0x030BF0 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x030BF4 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_030C14;                        /* 0x030BF8 beq.b $30c14 */
L_030BFA:
    if ((r->d[6] & 0x20000000u) == 0u) return leave(r, 0x02FDDEu);     /* 0x030BFA btst.b #$1d, d6; 0x030BFE beq.w $2fdde */
    push_long(m, r, 0x030C08u);                                        /* 0x030C02 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x030C08 clr.w $58(a2) */
    push_long(m, r, 0x030C12u);                                        /* 0x030C0C jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_030C12:
    goto L_030BFA;                                                     /* 0x030C12 bra.b $30bfa */
L_030C14:
    if ((r->d[6] & 0x20000000u) == 0u) return leave(r, 0x02FDDEu);     /* 0x030C14 btst.b #$1d, d6; 0x030C18 beq.w $2fdde */
    push_long(m, r, 0x030C22u);                                        /* 0x030C1C jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0x1Bu);                                   /* 0x030C22 move.w #$1b, $58(a2) */
    push_long(m, r, 0x030C2Eu);                                        /* 0x030C28 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_030C2E:
    goto L_030C14;                                                     /* 0x030C2E bra.b $30c14 */
}
