/* ROM 0x05FCE4: D0.b = 0: any button, 0x05FC5E does the test */
#include "kk_auto.h"



int Kk_05FCE4(const f3mem_t *m, f3regs_t *r)
{

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0x00u;                         /* 0x05FCE4 move.b #$0, d0 */
    { r->pc = 0x0005FC5Eu; return Kk_05FC5E(m, r); }                   /* 0x05FCE8 bra.w $5fc5e */
}
