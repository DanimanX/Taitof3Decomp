/* ROM 0x02D032: CPU fighter decision and action handlers. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_02D032(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0002D052u: goto L_02D052;
    case 0x0002D076u: goto L_02D076;
    case 0x0002D094u: goto L_02D094;
    case 0x0002D0B0u: goto L_02D0B0;
    case 0x0002D0D8u: goto L_02D0D8;
    case 0x0002D0F2u: goto L_02D0F2;
    case 0x0002D0FEu: goto L_02D0FE;
    default: goto L_02D032;
    }

L_02D032:
    push_long(m, r, 0x0002D038u);                                        /* 0x02D032 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0002D48Au);           /* 0x02D038 beq.w $2d48a */
    if ((uint16_t)r->d[2] <= 0x70u) goto L_02D098;                     /* 0x02D03C cmpi.w #$70, d2; 0x02D040 bls.b $2d098 */
    if ((uint16_t)r->d[2] <= 0x90u) {                                  /* 0x02D042 cmpi.w #$90, d2; 0x02D046 bhi.b $2d052 */
        r->d[0] = set_word(r->d[0], 6u);                               /* 0x02D048 move.w #$6, d0 */
        push_long(m, r, 0x0002D052u);                                    /* 0x02D04C jsr $2aa3c.l */
        return leave(r, 0x0002AA3Cu);
    }
L_02D052:
    if (rd16(m, r->a[3] + 0x5Cu) != 5u) return leave(r, 0x0002C068u);    /* 0x02D052 cmpi.w #$5, $5c(a3); 0x02D058 bne.w $2c068 */
    push_long(m, r, 0x0002D060u);                                        /* 0x02D05C jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) goto L_02D07A;                           /* 0x02D060 bmi.b $2d07a */
    if ((int8_t)rd8(m, rd32(m, r->a[2] + 0x2Cu) + 1u) < 0) goto L_02D07A; /* 0x02D062 tst.b ([$2c, a2], $1); 0x02D06A bmi.b $2d07a */
    r->d[0] = set_word(r->d[0], 0x30u);                                /* 0x02D06C move.w #$30, d0 */
    push_long(m, r, 0x0002D076u);                                        /* 0x02D070 jsr $2a96a.l */
    return leave(r, 0x0002A96Au);
L_02D076:
    return leave(r, 0x0002C068u);                                        /* 0x02D076 bra.w $2c068 */
L_02D07A:
    if (rd16(m, r->a[3] + 0x56u) == 4u) {                              /* 0x02D07A cmpi.w #$4, $56(a3); 0x02D080 bne.b $2d08a */
        if ((int16_t)rd16(m, r->a[3] + 0x5Au) >= 0x5D) goto L_02D0B4;  /* 0x02D082 cmpi.w #$5d, $5a(a3); 0x02D088 bge.b $2d0b4 */
    }
    r->d[0] = set_word(r->d[0], 0x3Cu);                                /* 0x02D08A move.w #$3c, d0 */
    push_long(m, r, 0x0002D094u);                                        /* 0x02D08E jsr $2a96a.l */
    return leave(r, 0x0002A96Au);
L_02D094:
    return leave(r, 0x0002C068u);                                        /* 0x02D094 bra.w $2c068 */
L_02D098:
    if (rd16(m, r->a[3] + 0x56u) == 4u) goto L_02D0B4;                 /* 0x02D098 cmpi.w #$4, $56(a3); 0x02D09E beq.b $2d0b4 */
    push_long(m, r, 0x0002D0A4u);                                        /* 0x02D0A0 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) goto L_02D07A;                           /* 0x02D0A4 bmi.b $2d07a */
    r->d[0] = set_word(r->d[0], 0x1Du);                                /* 0x02D0A6 move.w #$1d, d0 */
    push_long(m, r, 0x0002D0B0u);                                        /* 0x02D0AA jsr $2a96a.l */
    return leave(r, 0x0002A96Au);
L_02D0B0:
    return leave(r, 0x0002C068u);                                        /* 0x02D0B0 bra.w $2c068 */
L_02D0B4:
    if (rd16(m, r->a[3] + 0x5Cu) != 5u) return leave(r, 0x0002C068u);    /* 0x02D0B4 cmpi.w #$5, $5c(a3); 0x02D0BA bne.w $2c068 */
    if ((uint16_t)r->d[2] <= 0x7Eu) goto L_02D0DA;                     /* 0x02D0BE cmpi.w #$7e, d2; 0x02D0C2 bls.w $2d0da */
    push_long(m, r, 0x0002D0CCu);                                        /* 0x02D0C6 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 1u);                                      /* 0x02D0CC move.w #$1, $58(a2) */
    push_long(m, r, 0x0002D0D8u);                                        /* 0x02D0D2 jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02D0D8:
    goto L_02D0B4;                                                     /* 0x02D0D8 bra.b $2d0b4 */
L_02D0DA:
    if (rd16(m, r->a[3] + 0x5Cu) != 5u) goto L_02D0F4;                 /* 0x02D0DA cmpi.w #$5, $5c(a3); 0x02D0E0 bne.b $2d0f4 */
    push_long(m, r, 0x0002D0E8u);                                        /* 0x02D0E2 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x02D0E8 clr.w $58(a2) */
    push_long(m, r, 0x0002D0F2u);                                        /* 0x02D0EC jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02D0F2:
    goto L_02D0DA;                                                     /* 0x02D0F2 bra.b $2d0da */
L_02D0F4:
    r->d[0] = set_word(r->d[0], 0x1Du);                                /* 0x02D0F4 move.w #$1d, d0 */
    push_long(m, r, 0x0002D0FEu);                                        /* 0x02D0F8 jsr $2a96a.l */
    return leave(r, 0x0002A96Au);
L_02D0FE:
    return leave(r, 0x0002C068u);                                        /* 0x02D0FE bra.w $2c068 */
}
