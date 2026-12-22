/* ROM 0x0378CE: AI handlers 0x0378CE-0x03798B (targets of the jump table 0x036F1A), ending in 0x0367D6, 0x037B4A */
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

int Kk_0378CE(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03792Cu: goto L_03792C;   /* other entry of this span */
    case 0x03795Cu: goto L_03795C;   /* other entry of this span */
    case 0x037906u: goto L_037906;
    case 0x037912u: goto L_037912;
    case 0x037928u: goto L_037928;
    case 0x03793Cu: goto L_03793C;
    case 0x037958u: goto L_037958;
    case 0x03796Cu: goto L_03796C;
    case 0x037988u: goto L_037988;
    default: goto L_0378CE;
    }

L_0378CE:
    push_long(m, r, 0x0378D4u);                                        /* 0x0378CE jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x037B4Au);           /* 0x0378D4 beq.w $37b4a */
    push_long(m, r, 0x0378DCu);                                        /* 0x0378D8 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x0378DC andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_037916;                        /* 0x0378E0 beq.b $37916 */
L_0378E2:
    if (rd16(m, r->a[3] + 0x5Cu) == 0u) return leave(r, 0x0367D6u);    /* 0x0378E2 tst.w $5c(a3); 0x0378E6 beq.w $367d6 */
    if ((uint16_t)r->d[2] <= 0x5Eu) {                                  /* 0x0378EA cmpi.w #$5e, d2; 0x0378EE bhi.b $378f6 */
        if ((int16_t)r->d[3] <= 0x54) goto L_037908;                   /* 0x0378F0 cmpi.w #$54, d3; 0x0378F4 ble.b $37908 */
    }
    push_long(m, r, 0x0378FCu);                                        /* 0x0378F6 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x0378FC clr.w $58(a2) */
    push_long(m, r, 0x037906u);                                        /* 0x037900 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_037906:
    goto L_0378E2;                                                     /* 0x037906 bra.b $378e2 */
L_037908:
    r->d[0] = set_word(r->d[0], 0x35u);                                /* 0x037908 move.w #$35, d0 */
    push_long(m, r, 0x037912u);                                        /* 0x03790C jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_037912:
    return leave(r, 0x0367D6u);                                        /* 0x037912 bra.w $367d6 */
L_037916:
    if (rd16(m, r->a[3] + 0x5Cu) == 0u) return leave(r, 0x0367D6u);    /* 0x037916 tst.w $5c(a3); 0x03791A beq.w $367d6 */
    r->d[0] = set_word(r->d[0], 0x3Du);                                /* 0x03791E move.w #$3d, d0 */
    push_long(m, r, 0x037928u);                                        /* 0x037922 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_037928:
    return leave(r, 0x0367D6u);                                        /* 0x037928 bra.w $367d6 */
L_03792C:
    push_long(m, r, 0x037932u);                                        /* 0x03792C jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x037B4Au);           /* 0x037932 beq.w $37b4a */
    push_long(m, r, 0x03793Cu);                                        /* 0x037936 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03793C:
    push_long(m, r, 0x037940u);                                        /* 0x03793C jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) return leave(r, 0x037B4Au);              /* 0x037940 bmi.w $37b4a */
    if ((int16_t)rd16(m, r->a[3] + 0x62u) > 6) return leave(r, 0x0367D6u); /* 0x037944 cmpi.w #$6, $62(a3); 0x03794A bgt.w $367d6 */
    r->d[0] = set_word(r->d[0], 0x35u);                                /* 0x03794E move.w #$35, d0 */
    push_long(m, r, 0x037958u);                                        /* 0x037952 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_037958:
    return leave(r, 0x0367D6u);                                        /* 0x037958 bra.w $367d6 */
L_03795C:
    push_long(m, r, 0x037962u);                                        /* 0x03795C jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x037B4Au);           /* 0x037962 beq.w $37b4a */
    push_long(m, r, 0x03796Cu);                                        /* 0x037966 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03796C:
    push_long(m, r, 0x037970u);                                        /* 0x03796C jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) return leave(r, 0x037B4Au);              /* 0x037970 bmi.w $37b4a */
    if ((int16_t)rd16(m, r->a[3] + 0x62u) > 0xA) return leave(r, 0x0367D6u); /* 0x037974 cmpi.w #$a, $62(a3); 0x03797A bgt.w $367d6 */
    r->d[0] = set_word(r->d[0], 0x35u);                                /* 0x03797E move.w #$35, d0 */
    push_long(m, r, 0x037988u);                                        /* 0x037982 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_037988:
    return leave(r, 0x0367D6u);                                        /* 0x037988 bra.w $367d6 */
}
