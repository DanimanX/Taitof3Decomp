/* ROM 0x02DEA6: CPU fighter decision and action handlers. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_02DEA6(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0002DF0Eu: goto L_02DF0E;   /* other entry of this span */
    case 0x0002DEE2u: goto L_02DEE2;
    case 0x0002DF0Au: goto L_02DF0A;
    case 0x0002DF18u: goto L_02DF18;
    case 0x0002DF1Eu: goto L_02DF1E;
    default: goto L_02DEA6;
    }

L_02DEA6:
    push_long(m, r, 0x0002DEACu);                                        /* 0x02DEA6 jsr $2add8.l */
    if (Kk_02ADD8(m, r) < 0) return -1;
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[0]);                    /* 0x02DEAC move.w d0, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + 0x10u));          /* 0x02DEAE addi.w #$10, d4 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[4]);                    /* 0x02DEB2 move.w d4, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] - 4u));             /* 0x02DEB4 subq.w #$4, d5 */
L_02DEB6:
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x2Cu) + 1u) >= 0) {          /* 0x02DEB6 tst.b ([$2c, a3], $1); 0x02DEBE bmi.b $2decc */
        if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x30u) + 1u) >= 0) return leave(r, 0x0002D4D8u); /* 0x02DEC0 tst.b ([$30, a3], $1); 0x02DEC8 bpl.w $2d4d8 */
    }
    push_long(m, r, 0x0002DED2u);                                        /* 0x02DECC jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) return -1;
    if ((int16_t)r->d[0] <= (int16_t)r->d[5]) return leave(r, 0x0002DDBEu); /* 0x02DED2 cmp.w d5, d0; 0x02DED4 ble.w $2ddbe */
    if ((int16_t)r->d[0] <= (int16_t)r->d[4]) goto L_02DEE4;           /* 0x02DED8 cmp.w d4, d0; 0x02DEDA ble.b $2dee4 */
    push_long(m, r, 0x0002DEE2u);                                        /* 0x02DEDC jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02DEE2:
    goto L_02DEB6;                                                     /* 0x02DEE2 bra.b $2deb6 */
L_02DEE4:
    push_long(m, r, 0x0002DEE8u);                                        /* 0x02DEE4 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = r->d[0] & 1u;                                            /* 0x02DEE8 andi.l #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x23u));          /* 0x02DEEE addi.w #$23, d0 */
    r->d[0] = r->d[0] | 0x50000u;                                      /* 0x02DEF2 ori.l #$50000, d0 */
    r->d[1] = 0x00900048u;                                               /* 0x02DEF8 move.l #$900048, d1 */
    r->d[4] = 0x00900058u;                                               /* 0x02DEFE move.l #$900058, d4 */
    push_long(m, r, 0x0002DF0Au);                                        /* 0x02DF04 jsr $2aab8.l */
    return leave(r, 0x0002AAB8u);
L_02DF0A:
    return leave(r, 0x0002D4D8u);                                        /* 0x02DF0A bra.w $2d4d8 */
L_02DF0E:
    r->d[0] = set_word(r->d[0], 0x38u);                                /* 0x02DF0E move.w #$38, d0 */
    push_long(m, r, 0x0002DF18u);                                        /* 0x02DF12 jsr $2a96a.l */
    return leave(r, 0x0002A96Au);
L_02DF18:
    push_long(m, r, 0x0002DF1Eu);                                        /* 0x02DF18 jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02DF1E:
    if ((int32_t)r->d[7] < 0) goto L_02DF18;                           /* 0x02DF1E tst.l d7; 0x02DF20 bmi.b $2df18 */
    return leave(r, 0x0002D4D8u);                                        /* 0x02DF22 bra.w $2d4d8 */
}
