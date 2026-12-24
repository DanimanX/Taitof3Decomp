/* ROM 0x038D28: answer to a projectile: attack 0x42, jump in, or wait; ends in 0x037B98 */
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

int Kk_038D28(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x038D9Eu: goto L_038D9E;
    case 0x038D8Cu: goto L_038D8C;
    case 0x038D60u: goto L_038D60;
    case 0x038D80u: goto L_038D80;   /* other entry of this span */
    case 0x038D5Cu: goto L_038D5C;
    case 0x038D7Cu: goto L_038D7C;
    case 0x038D88u: goto L_038D88;
    case 0x038D96u: goto L_038D96;
    case 0x038DA8u: goto L_038DA8;
    default: goto L_038D28;
    }

L_038D28:
    if ((int32_t)r->d[6] < 0) goto L_038D8C;                           /* 0x038D28 tst.l d6; 0x038D2A bmi.b $38d8c */
    if ((r->d[6] & 0x4000000u) != 0u) goto L_038D9E;                   /* 0x038D2C btst.b #$1a, d6; 0x038D30 bne.b $38d9e */
    if ((int8_t)rd8(m, r->a[5] + 0x1398u) > 0) goto L_038D60;          /* 0x038D32 tst.b $1398(a5); 0x038D36 bgt.b $38d60 */
    if (rd16(m, r->a[5] + 0x13A6u) == 1u) goto L_038D60;               /* 0x038D38 cmpi.w #$1, $13a6(a5); 0x038D3E beq.b $38d60 */
    if ((int16_t)rd16(m, r->a[2] + 0x60u) > 0x22) goto L_038D60;       /* 0x038D40 cmpi.w #$22, $60(a2); 0x038D46 bgt.b $38d60 */
    push_long(m, r, 0x038D4Cu);                                        /* 0x038D48 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFu));           /* 0x038D4C andi.w #$f, d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_038D60;                        /* 0x038D50 bne.b $38d60 */
    r->d[0] = set_word(r->d[0], 0x42u);                                /* 0x038D52 move.w #$42, d0 */
    push_long(m, r, 0x038D5Cu);                                        /* 0x038D56 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_038D5C:
    return leave(r, 0x037B98u);                                        /* 0x038D5C bra.w $37b98 */
L_038D60:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xF7u;                         /* 0x038D60 move.b #$f7, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) == 0u) {                       /* 0x038D64 btst.b #$0, $c(a2); 0x038D6A bne.b $38d70 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFBu;                     /* 0x038D6C move.b #$fb, d0 */
    }
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x038D70 swap d0 */
    r->d[0] = set_word(r->d[0], 9u);                                   /* 0x038D72 move.w #$9, d0 */
    push_long(m, r, 0x038D7Cu);                                        /* 0x038D76 jsr $2a902.l */
    r->pc = 0x02A902u;
    if (Kk_02A902(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_038D7C:
    return leave(r, 0x037B98u);                                        /* 0x038D7C bra.w $37b98 */
L_038D80:
    r->d[0] = 6u;                                                      /* 0x038D80 moveq #$6, d0 */
    push_long(m, r, 0x038D88u);                                        /* 0x038D82 jsr $2aa3c.l */
    return leave(r, 0x02AA3Cu);
L_038D88:
    return leave(r, 0x037B98u);                                        /* 0x038D88 bra.w $37b98 */
L_038D8C:
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x038D8C clr.w $58(a2) */
    push_long(m, r, 0x038D96u);                                        /* 0x038D90 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_038D96:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x037B98u);             /* 0x038D96 tst.l d6; 0x038D98 bpl.w $37b98 */
    goto L_038D8C;                                                     /* 0x038D9C bra.b $38d8c */
L_038D9E:
    r->d[0] = set_word(r->d[0], 0x33u);                                /* 0x038D9E move.w #$33, d0 */
    push_long(m, r, 0x038DA8u);                                        /* 0x038DA2 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_038DA8:
    return leave(r, 0x037B98u);                                        /* 0x038DA8 bra.w $37b98 */
}
