/* ROM 0x030C30: AI handlers 0x030C30-0x030CA9 (targets of the jump table 0x0304D6), ending in 0x02FDDE */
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

int Kk_030C30(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x030C54u: goto L_030C54;
    case 0x030C62u: goto L_030C62;   /* other entry of this span */
    case 0x030C50u: goto L_030C50;
    case 0x030C5Eu: goto L_030C5E;
    case 0x030C96u: goto L_030C96;
    case 0x030CA8u: goto L_030CA8;
    default: goto L_030C30;
    }

L_030C30:
    push_long(m, r, 0x030C36u);                                        /* 0x030C30 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x030F64u);           /* 0x030C36 beq.w $30f64 */
    if ((uint16_t)r->d[2] < 0x9Cu) goto L_030C54;                      /* 0x030C3A cmpi.w #$9c, d2; 0x030C3E bcs.b $30c54 */
    push_long(m, r, 0x030C44u);                                        /* 0x030C40 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) goto L_030C54;                           /* 0x030C44 bmi.b $30c54 */
    r->d[0] = set_word(r->d[0], 0xBu);                                 /* 0x030C46 move.w #$b, d0 */
    push_long(m, r, 0x030C50u);                                        /* 0x030C4A jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_030C50:
    return leave(r, 0x02FDDEu);                                        /* 0x030C50 bra.w $2fdde */
L_030C54:
    r->d[0] = set_word(r->d[0], 0xEu);                                 /* 0x030C54 move.w #$e, d0 */
    push_long(m, r, 0x030C5Eu);                                        /* 0x030C58 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_030C5E:
    return leave(r, 0x02FDDEu);                                        /* 0x030C5E bra.w $2fdde */
L_030C62:
    push_long(m, r, 0x030C68u);                                        /* 0x030C62 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x030F64u);           /* 0x030C68 beq.w $30f64 */
    push_long(m, r, 0x030C70u);                                        /* 0x030C6C jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x030C70 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x030C14u);           /* 0x030C74 beq.b $30c14 */
L_030C76:
    if (rd16(m, r->a[3] + 0x5Cu) != 4u) return leave(r, 0x02FDDEu);    /* 0x030C76 cmpi.w #$4, $5c(a3); 0x030C7C bne.w $2fdde */
    if ((uint16_t)r->d[2] <= 0x80u) goto L_030C98;                     /* 0x030C80 cmpi.w #$80, d2; 0x030C84 bls.b $30c98 */
L_030C86:
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x030C86 clr.w $58(a2) */
    push_long(m, r, 0x030C90u);                                        /* 0x030C8A jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    push_long(m, r, 0x030C96u);                                        /* 0x030C90 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_030C96:
    goto L_030C76;                                                     /* 0x030C96 bra.b $30c76 */
L_030C98:
    if ((uint16_t)r->d[2] <= 0x68u) goto L_030C86;                     /* 0x030C98 cmpi.w #$68, d2; 0x030C9C bls.b $30c86 */
    r->d[0] = set_word(r->d[0], 0x1Cu);                                /* 0x030C9E move.w #$1c, d0 */
    push_long(m, r, 0x030CA8u);                                        /* 0x030CA2 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_030CA8:
    goto L_030C76;                                                     /* 0x030CA8 bra.b $30c76 */
}
