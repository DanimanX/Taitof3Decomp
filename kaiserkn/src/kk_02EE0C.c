/* ROM 0x02EE0C: Wait for opponent state 15, then choose a ranged approach or a facing-dependent close action. */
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

int Kk_02EE0C(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x02EE1Eu: goto L_02EE1E;
    case 0x02EE3Cu: goto L_02EE3C;
    case 0x02EE4Cu: goto L_02EE4C;
    case 0x02EE6Cu: goto L_02EE6C;
    case 0x02EE76u: goto L_02EE76;
    case 0x02EE84u: goto L_02EE84;
    case 0x02EE94u: goto L_02EE94;
    case 0x02EEA4u: goto L_02EEA4;
    case 0x02EEC2u: goto L_02EEC2;
    default: goto L_02EE0C;
    }

L_02EE0C:
    if (rd16(m, r->a[3] + 0x5Au) == 0xFu) goto L_02EE20;               /* 0x02EE0C cmpi.w #$f, $5a(a3); 0x02EE12 beq.b $2ee20 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x02EE14 clr.w $58(a2) */
    push_long(m, r, 0x02EE1Eu);                                        /* 0x02EE18 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_02EE1E:
    goto L_02EE0C;                                                     /* 0x02EE1E bra.b $2ee0c */
L_02EE20:
    push_long(m, r, 0x02EE26u);                                        /* 0x02EE20 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) goto L_02EE88;                        /* 0x02EE26 beq.b $2ee88 */
    if ((uint16_t)r->d[2] == 0x88u) goto L_02EE4C;                     /* 0x02EE28 cmpi.w #$88, d2; 0x02EE2C beq.b $2ee4c */
    if ((uint16_t)r->d[2] < 0x88u) goto L_02EE40;                      /* 0x02EE2E bcs.b $2ee40 */
    r->d[0] = 0x1000096u;                                              /* 0x02EE30 move.l #$1000096, d0 */
    push_long(m, r, 0x02EE3Cu);                                        /* 0x02EE36 jsr $2ac2e.l */
    r->pc = 0x02AC2Eu;
    if (Kk_02AC2E(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_02EE3C:
    goto L_02EE4C;                                                     /* 0x02EE3C bra.w $2ee4c */
L_02EE40:
    r->d[0] = 0x1000096u;                                              /* 0x02EE40 move.l #$1000096, d0 */
    push_long(m, r, 0x02EE4Cu);                                        /* 0x02EE46 jsr $2ac20.l */
    r->pc = 0x02AC20u;
    if (Kk_02AC20(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_02EE4C:
    if (rd16(m, r->a[3] + 0x5Au) != 0xFu) return leave(r, 0x02E88Cu);  /* 0x02EE4C cmpi.w #$f, $5a(a3); 0x02EE52 bne.w $2e88c */
    r->d[0] = set_word(r->d[0], 5u);                                   /* 0x02EE56 move.w #$5, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x02EE5A swap d0 */
    r->d[0] = set_word(r->d[0], 0x22u);                                /* 0x02EE5C move.w #$22, d0 */
    r->d[1] = 0x70004Eu;                                               /* 0x02EE60 move.l #$70004e, d1 */
    push_long(m, r, 0x02EE6Cu);                                        /* 0x02EE66 jsr $2aa50.l */
    r->pc = 0x02AA50u;
    if (Kk_02AA50(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_02EE6C:
    r->d[0] = set_word(r->d[0], 0x1Cu);                                /* 0x02EE6C move.w #$1c, d0 */
    push_long(m, r, 0x02EE76u);                                        /* 0x02EE70 jsr $2a998.l */
    r->pc = 0x02A998u;
    if (Kk_02A998(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_02EE76:
    if ((r->sr & 4u) != 0u) return leave(r, 0x02E88Cu);                /* 0x02EE76 beq.w $2e88c */
    r->d[0] = set_word(r->d[0], 0x38u);                                /* 0x02EE7A move.w #$38, d0 */
    push_long(m, r, 0x02EE84u);                                        /* 0x02EE7E jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_02EE84:
    return leave(r, 0x02E88Cu);                                        /* 0x02EE84 bra.w $2e88c */
L_02EE88:
    r->d[0] = 0x1000040u;                                              /* 0x02EE88 move.l #$1000040, d0 */
    push_long(m, r, 0x02EE94u);                                        /* 0x02EE8E jsr $2ac2e.l */
    r->pc = 0x02AC2Eu;
    if (Kk_02AC2E(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_02EE94:
    if ((r->d[6] & 0x4000000u) == 0u) goto L_02EEA6;                   /* 0x02EE94 btst.b #$1a, d6; 0x02EE98 beq.b $2eea6 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x02EE9A clr.w $58(a2) */
    push_long(m, r, 0x02EEA4u);                                        /* 0x02EE9E jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_02EEA4:
    goto L_02EE94;                                                     /* 0x02EEA4 bra.b $2ee94 */
L_02EEA6:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFBu;                         /* 0x02EEA6 move.b #$fb, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) != 0u) {                       /* 0x02EEAA btst.b #$0, $c(a2); 0x02EEB0 beq.b $2eeb6 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xF7u;                     /* 0x02EEB2 move.b #$f7, d0 */
    }
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x02EEB6 swap d0 */
    r->d[0] = set_word(r->d[0], 9u);                                   /* 0x02EEB8 move.w #$9, d0 */
    push_long(m, r, 0x02EEC2u);                                        /* 0x02EEBC jsr $2a902.l */
    r->pc = 0x02A902u;
    if (Kk_02A902(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_02EEC2:
    return leave(r, 0x02E88Cu);                                        /* 0x02EEC2 bra.w $2e88c */
}
