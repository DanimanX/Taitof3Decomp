/* ROM 0x000668: push $e4 and $ff onto stack, call Ea_00077C twice, clean up stack, and return */
#include "ea_auto.h"

int Ea_000668(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 2u;                                /* 0x000668 move.b #$e4,-(SP) */
    wr8(m, r->a[7], 0xE4u);
    push_long(m, r, 0x000670u);                   /* 0x00066C bsr.w 0x00077C */
    Ea_00077C(m, r);
    r->a[7] += 2u;                                /* 0x000670 addq.l #2,SP */
    r->a[7] -= 2u;                                /* 0x000672 move.b #$ff,-(SP) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x00067Au);                   /* 0x000676 bsr.w 0x00077C */
    Ea_00077C(m, r);
    r->a[7] += 2u;                                /* 0x00067A addq.l #2,SP */
    r->a[7] += 4u;                                /* 0x00067C rts pops the caller's PC */
    return 0;
}
