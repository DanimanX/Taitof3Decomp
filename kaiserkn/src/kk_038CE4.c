/* ROM 0x038CE4: AI aggressiveness check via Kk_02AE04; on miss update A2+0x11E from difficulty table at 0x038E7C and exit to 0x037B98. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_038CE4(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x038E6Cu: goto L_038E6C;
    case 0x038D18u: goto L_038D18;   /* other entry of this span */
    case 0x038CF4u: goto L_038CF4;
    case 0x038D14u: goto L_038D14;
    case 0x038D5Cu: goto L_038D5C;
    default: goto L_038CE4;
    }

L_038CE4:
    push_long(m, r, 0x038CEAu);                                        /* 0x038CE4 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) goto L_038E6C;                        /* 0x038CEA beq.w $38e6c */
L_038CEE:
    push_long(m, r, 0x038CF4u);                                        /* 0x038CEE jsr $2a8a2.l */
    return leave(r, 0x02A8A2u);
L_038CF4:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x037B98u);             /* 0x038CF4 tst.l d6; 0x038CF6 bpl.w $37b98 */
    if ((int16_t)rd16(m, r->a[3] + 0x62u) > 0x16) return leave(r, 0x037B98u); /* 0x038CFA cmpi.w #$16, $62(a3); 0x038D00 bgt.w $37b98 */
    if ((uint16_t)r->d[2] > 0x9Au) goto L_038CEE;                      /* 0x038D04 cmpi.w #$9a, d2; 0x038D08 bhi.b $38cee */
    r->d[0] = set_word(r->d[0], 0x34u);                                /* 0x038D0A move.w #$34, d0 */
    push_long(m, r, 0x038D14u);                                        /* 0x038D0E jsr $2a96a.l */
    return leave(r, 0x02A96Au);
L_038D14:
    return leave(r, 0x037B98u);                                        /* 0x038D14 bra.w $37b98 */
L_038D18:
    push_long(m, r, 0x038D1Eu);                                        /* 0x038D18 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) goto L_038E6C;                        /* 0x038D1E beq.w $38e6c */
    if (rd16(m, r->a[3] + 0x1Au) != 0u) return leave(r, 0x038D80u);    /* 0x038D22 tst.w $1a(a3); 0x038D26 bne.b $38d80 */
    if ((int32_t)r->d[6] < 0) return leave(r, 0x038D8Cu);              /* 0x038D28 tst.l d6; 0x038D2A bmi.b $38d8c */
    if ((r->d[6] & 0x4000000u) != 0u) return leave(r, 0x038D9Eu);      /* 0x038D2C btst.b #$1a, d6; 0x038D30 bne.b $38d9e */
    if ((int8_t)rd8(m, r->a[5] + 0x1398u) > 0) return leave(r, 0x038D60u); /* 0x038D32 tst.b $1398(a5); 0x038D36 bgt.b $38d60 */
    if (rd16(m, r->a[5] + 0x13A6u) == 1u) return leave(r, 0x038D60u);  /* 0x038D38 cmpi.w #$1, $13a6(a5); 0x038D3E beq.b $38d60 */
    if ((int16_t)rd16(m, r->a[2] + 0x60u) > 0x22) return leave(r, 0x038D60u); /* 0x038D40 cmpi.w #$22, $60(a2); 0x038D46 bgt.b $38d60 */
    push_long(m, r, 0x038D4Cu);                                        /* 0x038D48 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFu));           /* 0x038D4C andi.w #$f, d0 */
    if ((uint16_t)r->d[0] != 0u) return leave(r, 0x038D60u);           /* 0x038D50 bne.b $38d60 */
    r->d[0] = set_word(r->d[0], 0x42u);                                /* 0x038D52 move.w #$42, d0 */
    push_long(m, r, 0x038D5Cu);                                        /* 0x038D56 jsr $2a96a.l */
    return leave(r, 0x02A96Au);
L_038D5C:
    return leave(r, 0x037B98u);                                        /* 0x038D5C bra.w $37b98 */
L_038E6C:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x13BCu));           /* 0x038E6C move.w $13bc(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));        /* 0x038E70 add.w d0, d0 */
    wr16(m, r->a[2] + 0x11Eu, rd16(m, 0x038E7Cu + (uint32_t)(int16_t)r->d[0])); /* 0x038E72 move.w $38e7c(pc, d0.w), $11e(a2) */
    return leave(r, 0x037B98u);                                        /* 0x038E78 bra.w $37b98 */
}
