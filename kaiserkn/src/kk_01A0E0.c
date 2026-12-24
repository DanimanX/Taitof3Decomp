/* ROM 0x01A0E0: fighter state dispatcher: clear A2+0x1A and bit 2 of A2+1, then dispatch A2+0x58 via PC-relative jump table 0x01A0F8. */
#include "kk_auto.h"

int Kk_01A0E0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t st, disp;
    uint32_t target;

    if (r->pc == 0x01A0EAu) goto L_01A0EA;
    wr16(m, a2 + 0x1Au, 0u);                                       /* 0x01A0E0 clr.w $1a(a2) */
    wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x04u));          /* 0x01A0E4 bclr.b #$2, $1(a2) */
L_01A0EA:
    st = rd16(m, a2 + 0x58u);                                      /* 0x01A0EA move.w $58(a2), d0 */
    disp = rd16(m, 0x0001A0F8u + (uint32_t)(int32_t)(int16_t)(st * 2u)); /* 0x01A0EE..0x01A0F0 add.w d0, d0 ; move.w $1a0f8(pc, d0.w), d0 */
    r->d[0] = set_word(r->d[0], disp);
    target = (uint32_t)(0x0001A0F8 + (int32_t)(int16_t)disp);      /* 0x01A0F4 jmp $1a0f8(pc, d0.w) */

    switch (target) {
    case 0x0001A240u:
        return Kk_01A240(m, r);
    case 0x0001A25Cu:
        return Kk_01A25C(m, r);
    default:
        r->pc = target;                                            /* the other states of the table: their routines go on */
        return 0;
    }
}
