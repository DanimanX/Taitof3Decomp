/* ROM 0x038C74: AI handlers 0x038C74-0x038CE3 (targets of the jump table 0x038304), ending in 0x037B98, 0x038E6C */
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

int Kk_038C74(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x038CACu: goto L_038CAC;   /* other entry of this span */
    case 0x038C84u: goto L_038C84;
    case 0x038CA8u: goto L_038CA8;
    case 0x038CBCu: goto L_038CBC;
    case 0x038CE0u: goto L_038CE0;
    default: goto L_038C74;
    }

L_038C74:
    push_long(m, r, 0x038C7Au);                                        /* 0x038C74 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x038E6Cu);           /* 0x038C7A beq.w $38e6c */
L_038C7E:
    push_long(m, r, 0x038C84u);                                        /* 0x038C7E jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_038C84:
    push_long(m, r, 0x038C88u);                                        /* 0x038C84 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) return leave(r, 0x038E6Cu);              /* 0x038C88 bmi.w $38e6c */
    if ((int16_t)rd16(m, r->a[3] + 0x62u) <= 0xA) goto L_038C7E;       /* 0x038C8C cmpi.w #$a, $62(a3); 0x038C92 ble.b $38c7e */
    if ((int16_t)rd16(m, r->a[3] + 0x62u) > 0x18) return leave(r, 0x037B98u); /* 0x038C94 cmpi.w #$18, $62(a3); 0x038C9A bgt.w $37b98 */
    r->d[0] = set_word(r->d[0], 0x35u);                                /* 0x038C9E move.w #$35, d0 */
    push_long(m, r, 0x038CA8u);                                        /* 0x038CA2 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_038CA8:
    return leave(r, 0x037B98u);                                        /* 0x038CA8 bra.w $37b98 */
L_038CAC:
    push_long(m, r, 0x038CB2u);                                        /* 0x038CAC jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x038E6Cu);           /* 0x038CB2 beq.w $38e6c */
L_038CB6:
    push_long(m, r, 0x038CBCu);                                        /* 0x038CB6 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_038CBC:
    push_long(m, r, 0x038CC0u);                                        /* 0x038CBC jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) return leave(r, 0x038E6Cu);              /* 0x038CC0 bmi.w $38e6c */
    if ((int16_t)rd16(m, r->a[3] + 0x62u) <= 5) goto L_038CB6;         /* 0x038CC4 cmpi.w #$5, $62(a3); 0x038CCA ble.b $38cb6 */
    if ((int16_t)rd16(m, r->a[3] + 0x62u) > 0xF) return leave(r, 0x037B98u); /* 0x038CCC cmpi.w #$f, $62(a3); 0x038CD2 bgt.w $37b98 */
    r->d[0] = set_word(r->d[0], 0x33u);                                /* 0x038CD6 move.w #$33, d0 */
    push_long(m, r, 0x038CE0u);                                        /* 0x038CDA jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_038CE0:
    return leave(r, 0x037B98u);                                        /* 0x038CE0 bra.w $37b98 */
}
