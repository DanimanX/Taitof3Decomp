/* ROM 0x0183D4: fighter state dispatcher; read state index A2+0x58, index PC-relative word table 0x0183E2, store displacement in D0.w, and jump to 0x0183E2 + (int16_t)D0.w. */
#include "kk_auto.h"

int Kk_0183D4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t st, idx, disp;
    uint32_t target;

    st = rd16(m, a2 + 0x58u);                                      /* 0x0183D4 move.w $58(a2), d0 */
    idx = (uint16_t)(st + st);                                     /* 0x0183D8 add.w d0, d0 */
    disp = rd16(m, 0x000183E2u + (uint32_t)(int32_t)(int16_t)idx); /* 0x0183DA move.w $183e2(pc, d0.w), d0 */
    r->d[0] = set_word(r->d[0], disp);
    target = 0x000183E2u + (uint32_t)(int32_t)(int16_t)disp;       /* 0x0183DE jmp $183e2(pc, d0.w) */
    r->pc = target;
    return 0;
}
