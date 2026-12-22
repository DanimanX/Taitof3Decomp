/* ROM 0x039D84: AI handlers 0x039D84-0x039E0F (targets of the jump table 0x0394AA), ending in 0x038EBA, 0x0395A4, 0x039762 */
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

int Kk_039D84(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x039DBAu: goto L_039DBA;
    case 0x039DE0u: goto L_039DE0;
    case 0x039E00u: goto L_039E00;
    case 0x039E0Cu: goto L_039E0C;
    default: goto L_039D84;
    }

L_039D84:
    push_long(m, r, 0x039D8Au);                                        /* 0x039D84 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x039FB0u);           /* 0x039D8A beq.w $39fb0 */
    push_long(m, r, 0x039D92u);                                        /* 0x039D8E jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) return leave(r, 0x039FB0u);              /* 0x039D92 bmi.w $39fb0 */
    push_long(m, r, 0x039D9Au);                                        /* 0x039D96 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x039D9A andi.w #$3, d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_039DE4;                        /* 0x039D9E bne.w $39de4 */
L_039DA2:
    if (rd16(m, r->a[3] + 0x5Cu) == 0u) goto L_039DBC;                 /* 0x039DA2 tst.w $5c(a3); 0x039DA6 beq.w $39dbc */
    push_long(m, r, 0x039DB0u);                                        /* 0x039DAA jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x039DB0 clr.w $58(a2) */
    push_long(m, r, 0x039DBAu);                                        /* 0x039DB4 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_039DBA:
    goto L_039DA2;                                                     /* 0x039DBA bra.b $39da2 */
L_039DBC:
    if ((int16_t)r->d[2] > 0x44) return leave(r, 0x038EBAu);           /* 0x039DBC cmpi.w #$44, d2; 0x039DC0 bgt.w $38eba */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFBu;                         /* 0x039DC4 move.b #$fb, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) != 0u) {                       /* 0x039DC8 btst.b #$0, $c(a2); 0x039DCE beq.b $39dd4 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xF7u;                     /* 0x039DD0 move.b #$f7, d0 */
    }
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x039DD4 swap d0 */
    r->d[0] = set_word(r->d[0], 8u);                                   /* 0x039DD6 move.w #$8, d0 */
    push_long(m, r, 0x039DE0u);                                        /* 0x039DDA jsr $2a902.l */
    r->pc = 0x02A902u;
    if (Kk_02A902(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_039DE0:
    return leave(r, 0x038EBAu);                                        /* 0x039DE0 bra.w $38eba */
L_039DE4:
    if (rd16(m, r->a[3] + 0x5Cu) == 0u) goto L_039DBC;                 /* 0x039DE4 tst.w $5c(a3); 0x039DE8 beq.b $39dbc */
    if ((int16_t)r->d[2] <= 0x80) goto L_039E02;                       /* 0x039DEA cmpi.w #$80, d2; 0x039DEE ble.b $39e02 */
    push_long(m, r, 0x039DF6u);                                        /* 0x039DF0 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x039DF6 clr.w $58(a2) */
    push_long(m, r, 0x039E00u);                                        /* 0x039DFA jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_039E00:
    goto L_039DE4;                                                     /* 0x039E00 bra.b $39de4 */
L_039E02:
    r->d[0] = set_word(r->d[0], 0x2Eu);                                /* 0x039E02 move.w #$2e, d0 */
    push_long(m, r, 0x039E0Cu);                                        /* 0x039E06 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_039E0C:
    return leave(r, 0x038EBAu);                                        /* 0x039E0C bra.w $38eba */
}
