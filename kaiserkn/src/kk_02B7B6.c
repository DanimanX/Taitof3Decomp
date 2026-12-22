/* ROM 0x02B7B6: CPU fighter decision and action handlers. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_02B7B6(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0002B7F2u: goto L_02B7F2;
    case 0x0002B81Au: goto L_02B81A;
    default: goto L_02B7B6;
    }

L_02B7B6:
    push_long(m, r, 0x0002B7BCu);                                        /* 0x02B7B6 jsr $2add8.l */
    if (Kk_02ADD8(m, r) < 0) return -1;
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[0]);                    /* 0x02B7BC move.w d0, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + 0x18u));          /* 0x02B7BE addi.w #$18, d4 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[4]);                    /* 0x02B7C2 move.w d4, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] - 4u));             /* 0x02B7C4 subq.w #$4, d5 */
L_02B7C6:
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x2Cu) + 1u) >= 0) {          /* 0x02B7C6 tst.b ([$2c, a3], $1); 0x02B7CE bmi.b $2b7dc */
        if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x30u) + 1u) >= 0) return leave(r, 0x0002AE64u); /* 0x02B7D0 tst.b ([$30, a3], $1); 0x02B7D8 bpl.w $2ae64 */
    }
    push_long(m, r, 0x0002B7E2u);                                        /* 0x02B7DC jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) return -1;
    if ((int16_t)r->d[0] <= (int16_t)r->d[5]) return leave(r, 0x0002B71Au); /* 0x02B7E2 cmp.w d5, d0; 0x02B7E4 ble.w $2b71a */
    if ((int16_t)r->d[0] <= (int16_t)r->d[4]) goto L_02B7F4;           /* 0x02B7E8 cmp.w d4, d0; 0x02B7EA ble.b $2b7f4 */
    push_long(m, r, 0x0002B7F2u);                                        /* 0x02B7EC jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02B7F2:
    goto L_02B7C6;                                                     /* 0x02B7F2 bra.b $2b7c6 */
L_02B7F4:
    push_long(m, r, 0x0002B7F8u);                                        /* 0x02B7F4 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = r->d[0] & 1u;                                            /* 0x02B7F8 andi.l #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x22u));          /* 0x02B7FE addi.w #$22, d0 */
    r->d[0] = r->d[0] | 0x50000u;                                      /* 0x02B802 ori.l #$50000, d0 */
    r->d[1] = 0x00900030u;                                               /* 0x02B808 move.l #$900030, d1 */
    r->d[4] = 0x00900048u;                                               /* 0x02B80E move.l #$900048, d4 */
    push_long(m, r, 0x0002B81Au);                                        /* 0x02B814 jsr $2aab8.l */
    return leave(r, 0x0002AAB8u);
L_02B81A:
    return leave(r, 0x0002AE64u);                                        /* 0x02B81A bra.w $2ae64 */
}
