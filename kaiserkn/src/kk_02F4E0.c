/* ROM 0x02F4E0: CPU fighter decision and action handlers. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_02F4E0(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0002F50Eu: goto L_02F50E;
    default: goto L_02F4E0;
    }

L_02F4E0:
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x2Cu) + 1u) >= 0) {          /* 0x02F4E0 tst.b ([$2c, a3], $1); 0x02F4E8 bmi.b $2f4f6 */
        if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x30u) + 1u) >= 0) return leave(r, 0x0002E88Cu); /* 0x02F4EA tst.b ([$30, a3], $1); 0x02F4F2 bpl.w $2e88c */
    }
    push_long(m, r, 0x0002F4FCu);                                        /* 0x02F4F6 jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) return -1;
    if ((int16_t)r->d[0] <= 0xA0) return leave(r, 0x0002F1E8u);          /* 0x02F4FC cmpi.w #$a0, d0; 0x02F500 ble.w $2f1e8 */
    r->d[0] = set_word(r->d[0], 0x30u);                                /* 0x02F504 move.w #$30, d0 */
    push_long(m, r, 0x0002F50Eu);                                        /* 0x02F508 jsr $2a96a.l */
    return leave(r, 0x0002A96Au);
L_02F50E:
    return leave(r, 0x0002E88Cu);                                        /* 0x02F50E bra.w $2e88c */
}
