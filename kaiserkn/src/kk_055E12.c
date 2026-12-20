/* ROM 0x055E12: task loop yielding each frame until A5-0x7ED4 (0x40812C) > -0x90, then calling 0x054D1C and exiting via 0x000CFE. */
#include "kk_auto.h"

int Kk_055E12(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00055E12u:
        goto L_055E12;
    case 0x00055E1Au:
        goto L_055E1A;
    default:
        return -1;
    }

L_055E12:
    push_word(m, r, 0x0001u);                                      /* 0x055E12 move.w #$1,-(a7) */
    push_long(m, r, 0x00055E1Au);                                  /* 0x055E16 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_055E1A:
    r->a[7] += 2u;                                                 /* 0x055E1A addq.l #$2,a7 */
    if ((int16_t)rd16(m, a5 - 0x7ED4u) <= (int16_t)0xFF70u) {      /* 0x055E1C..0x055E22 cmpi.w #$ff70,-$7ed4(a5) ; ble.w $55e12 */
        goto L_055E12;
    }
    push_long(m, r, 0x00055E2Cu);                                  /* 0x055E26 jsr $54d1c.l */
    if (Kk_054D1C(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x00055E30u);                                  /* 0x055E2C jsr $cfe.w */
    r->pc = 0x000CFEu;
    return 0;
}
