/* ROM 0x01539A: fighter state dispatcher: clear A2+0x1A and bit 2 of A2+1, then dispatch A2+0x58 via PC-relative jump table 0x0153B2. */
#include "kk_auto.h"

int Kk_01539A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t st, disp;
    uint32_t target;

    if (r->pc == 0x0153A4u) goto L_0153A4;                         /* the states come back here (bra/bpl) */

    wr16(m, a2 + 0x1Au, 0u);                                       /* 0x01539A clr.w $1a(a2) */
    wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x04u));          /* 0x01539E bclr.b #$2, $1(a2) */
L_0153A4:
    st = rd16(m, a2 + 0x58u);                                      /* 0x0153A4 move.w $58(a2), d0 */
    disp = rd16(m, 0x000153B2u + (uint32_t)(int32_t)(int16_t)(st * 2u)); /* 0x0153A8..0x0153AA add.w d0, d0 ; move.w $153b2(pc, d0.w), d0 */
    r->d[0] = set_word(r->d[0], disp);
    target = (uint32_t)(0x000153B2 + (int32_t)(int16_t)disp);      /* 0x0153AE jmp $153b2(pc, d0.w) */

    switch (target) {
    case 0x000154FEu:
        return Kk_0154FE(m, r);
    case 0x0001551Au:
        return Kk_01551A(m, r);
    default:
        r->pc = target;                                            /* the other states of the table: their routines go on */
        return 0;
    }
}
