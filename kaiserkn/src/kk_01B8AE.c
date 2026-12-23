/* ROM 0x01B8AE: fighter state dispatcher: clear A2+0x1A and bit 2 of A2+1, then dispatch A2+0x58 via PC-relative jump table 0x01B8C6. */
#include "kk_auto.h"

int Kk_01B8AE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t st, disp;
    uint32_t target;

    if (r->pc == 0x01B8B8u) goto L_01B8B8;                         /* the states come back here (bra/bpl) */

    wr16(m, a2 + 0x1Au, 0u);                                       /* 0x01B8AE clr.w $1a(a2) */
    wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x04u));          /* 0x01B8B2 bclr.b #$2,$1(a2) */
L_01B8B8:
    st = rd16(m, a2 + 0x58u);                                      /* 0x01B8B8 move.w $58(a2),d0 */
    st = (uint16_t)(st + st);                                      /* 0x01B8BC add.w d0,d0 */
    disp = rd16(m, 0x0001B8C6u + (uint32_t)(int32_t)(int16_t)st);  /* 0x01B8BE move.w $1b8c6(pc,d0.w),d0 */
    r->d[0] = set_word(r->d[0], disp);
    target = (uint32_t)(0x0001B8C6 + (int32_t)(int16_t)disp);      /* 0x01B8C2 jmp $1b8c6(pc,d0.w) */

    r->pc = target;                                                /* the actions with several entries look at it */
    switch (target) {
    case 0x0001B952u:
        return Kk_01B952(m, r);                                    /* 0x01B952 jmp $5606.w (it may yield inside 0x0066DE) */
    case 0x0001B956u:
        /* 0x01B956 (not run in this copy, not counted here: validated in another file) */
        return Kk_01B956(m, r);
    case 0x0001B95Au:
        /* 0x01B95A (not run in this copy, not counted here: validated in another file) */
        return Kk_01B95A(m, r);
    case 0x0001B9F8u:
        /* 0x01B9F8 (not run in this copy, not counted here: validated in another file) */
        return Kk_01B9F8(m, r);
    default:
        return 0;                                                  /* the other actions are own routines */
    }
}
