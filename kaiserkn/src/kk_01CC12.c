/* ROM 0x01CC12: fighter state dispatcher; read state index A2+0x58, index PC-relative word table 0x01CC20, store displacement in D0.w, and jump to 0x01CC20 + (int16_t)D0.w. */
#include "kk_auto.h"

int Kk_01CC12(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t st, idx, disp;
    uint32_t target;

    st = rd16(m, a2 + 0x58u);                                      /* 0x01CC12 move.w $58(a2), d0 */
    idx = (uint16_t)(st + st);                                     /* 0x01CC16 add.w d0, d0 */
    disp = rd16(m, 0x0001CC20u + (uint32_t)(int32_t)(int16_t)idx); /* 0x01CC18 move.w $1cc20(pc, d0.w), d0 */
    r->d[0] = set_word(r->d[0], disp);
    target = 0x0001CC20u + (uint32_t)(int32_t)(int16_t)disp;       /* 0x01CC1C jmp $1cc20(pc, d0.w) */
    r->pc = target;
    return 0;
}
