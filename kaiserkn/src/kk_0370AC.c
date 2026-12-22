/* ROM 0x0370AC: compute projectile reaction thresholds D4.w/D5.w via 0x02ADD8 (+0x08/+0x04), exit to 0x0367D6 if neither projectile is active, else check facing delta via Kk_02ACB4 and exit to 0x03707A when D0.w <= D5.w. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_0370AC(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0370E8u: goto L_0370E8;
    case 0x03711Eu: goto L_03711E;
    case 0x037130u: goto L_037130;
    case 0x03713Cu: goto L_03713C;
    case 0x037142u: goto L_037142;
    case 0x037160u: goto L_037160;
    default: goto L_0370AC;
    }

L_0370AC:
    push_long(m, r, 0x0370B2u);                                        /* 0x0370AC jsr $2add8.l */
    if (Kk_02ADD8(m, r) < 0) return -1;
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[0]);                    /* 0x0370B2 move.w d0, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + 8u));             /* 0x0370B4 addq.w #$8, d4 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[4]);                    /* 0x0370B6 move.w d4, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] - 4u));             /* 0x0370B8 subq.w #$4, d5 */
L_0370BA:
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x2Cu) + 1u) >= 0) {          /* 0x0370BA tst.b ([$2c, a3], $1); 0x0370C2 bmi.b $370d0 */
        if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x30u) + 1u) >= 0) return leave(r, 0x0367D6u); /* 0x0370C4 tst.b ([$30, a3], $1); 0x0370CC bpl.w $367d6 */
    }
    push_long(m, r, 0x0370D6u);                                        /* 0x0370D0 jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) return -1;
    if ((int16_t)r->d[0] <= (int16_t)r->d[5]) return leave(r, 0x03707Au); /* 0x0370D6 cmp.w d5, d0; 0x0370D8 ble.b $3707a */
    if ((int16_t)r->d[0] <= (int16_t)r->d[4]) goto L_0370EA;           /* 0x0370DA cmp.w d4, d0; 0x0370DC ble.b $370ea */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x0370DE clr.w $58(a2) */
    push_long(m, r, 0x0370E8u);                                        /* 0x0370E2 jsr $2a8a2.l */
    return leave(r, 0x02A8A2u);
L_0370E8:
    goto L_0370BA;                                                     /* 0x0370E8 bra.b $370ba */
L_0370EA:
    if (rd16(m, r->a[3] + 0x56u) == 0xAu) goto L_037134;               /* 0x0370EA cmpi.w #$a, $56(a3); 0x0370F0 beq.b $37134 */
    wr8(m, r->a[2] + 0x67u, 0xFDu);                                    /* 0x0370F2 move.b #$fd, $67(a2) */
    push_long(m, r, 0x0370FCu);                                        /* 0x0370F8 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = r->d[0] & 3u;                                            /* 0x0370FC andi.l #$3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x21u));          /* 0x037102 addi.w #$21, d0 */
    r->d[0] = r->d[0] | 0x40000u;                                      /* 0x037106 ori.l #$40000, d0 */
    r->d[1] = 0x900030u;                                               /* 0x03710C move.l #$900030, d1 */
    r->d[4] = 0x800050u;                                               /* 0x037112 move.l #$800050, d4 */
    push_long(m, r, 0x03711Eu);                                        /* 0x037118 jsr $2aab8.l */
    return leave(r, 0x02AAB8u);
L_03711E:
    if ((uint16_t)r->d[2] > 0x40u) return leave(r, 0x0367D6u);         /* 0x03711E cmpi.w #$40, d2; 0x037122 bhi.w $367d6 */
    r->d[0] = set_word(r->d[0], 0x33u);                                /* 0x037126 move.w #$33, d0 */
    push_long(m, r, 0x037130u);                                        /* 0x03712A jsr $2a96a.l */
    return leave(r, 0x02A96Au);
L_037130:
    return leave(r, 0x0367D6u);                                        /* 0x037130 bra.w $367d6 */
L_037134:
    r->d[0] = 4u;                                                      /* 0x037134 moveq #$4, d0 */
    push_long(m, r, 0x03713Cu);                                        /* 0x037136 jsr $2aa22.l */
    return leave(r, 0x02AA22u);
L_03713C:
    push_long(m, r, 0x037142u);                                        /* 0x03713C jsr $2a8a2.l */
    return leave(r, 0x02A8A2u);
L_037142:
    if ((int32_t)r->d[7] >= 0) return leave(r, 0x0367D6u);             /* 0x037142 tst.l d7; 0x037144 bpl.w $367d6 */
    if (rd16(m, r->a[3] + 0x5Cu) != 9u) {                              /* 0x037148 cmpi.w #$9, $5c(a3); 0x03714E beq.b $37156 */
        if ((uint16_t)r->d[2] > 0x70u) goto L_03713C;                  /* 0x037150 cmpi.w #$70, d2; 0x037154 bhi.b $3713c */
    }
    r->d[0] = set_word(r->d[0], 0x23u);                                /* 0x037156 move.w #$23, d0 */
    push_long(m, r, 0x037160u);                                        /* 0x03715A jsr $2a9e0.l */
    return leave(r, 0x02A9E0u);
L_037160:
    return leave(r, 0x0367D6u);                                        /* 0x037160 bra.w $367d6 */
}
