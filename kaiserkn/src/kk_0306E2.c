/* ROM 0x0306E2: compute projectile range threshold via 0x02ADD8 into D4/D5 (D4=D0+0x20, D5=D4-0x10) and exit to 0x02FDDE if neither projectile A3+0x2C nor A3+0x30 is active. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_0306E2(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x030724u: goto L_030724;
    case 0x03072Eu: goto L_03072E;
    default: goto L_0306E2;
    }

L_0306E2:
    push_long(m, r, 0x0306E8u);                                        /* 0x0306E2 jsr $2add8.l */
    if (Kk_02ADD8(m, r) < 0) return -1;
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[0]);                    /* 0x0306E8 move.w d0, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + 0x20u));          /* 0x0306EA addi.w #$20, d4 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[4]);                    /* 0x0306EE move.w d4, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] - 0x10u));          /* 0x0306F0 subi.w #$10, d5 */
L_0306F4:
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x2Cu) + 1u) >= 0) {          /* 0x0306F4 tst.b ([$2c, a3], $1); 0x0306FC bmi.b $3070a */
        if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x30u) + 1u) >= 0) return leave(r, 0x02FDDEu); /* 0x0306FE tst.b ([$30, a3], $1); 0x030706 bpl.w $2fdde */
    }
    push_long(m, r, 0x030710u);                                        /* 0x03070A jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) return -1;
    if ((int16_t)r->d[0] <= (int16_t)r->d[5]) return leave(r, 0x030632u); /* 0x030710 cmp.w d5, d0; 0x030712 ble.w $30632 */
    if ((int16_t)r->d[0] <= (int16_t)r->d[4]) goto L_030726;           /* 0x030716 cmp.w d4, d0; 0x030718 ble.b $30726 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03071A clr.w $58(a2) */
    push_long(m, r, 0x030724u);                                        /* 0x03071E jsr $2a8a2.l */
    return leave(r, 0x02A8A2u);
L_030724:
    goto L_0306F4;                                                     /* 0x030724 bra.b $306f4 */
L_030726:
    r->d[0] = 5u;                                                      /* 0x030726 moveq #$5, d0 */
    push_long(m, r, 0x03072Eu);                                        /* 0x030728 jsr $2aa22.l */
    return leave(r, 0x02AA22u);
L_03072E:
    return leave(r, 0x0306AAu);                                        /* 0x03072E bra.w $306aa */
}
