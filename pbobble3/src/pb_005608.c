/* ROM 0x005608: set D2=0, D3.w=2, D4.w=0x80 and return. */
#include "pb_auto.h"

int Pb_005608(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->d[2] = 0u;                                   /* 0x005608 moveq #$0, d2 */
    r->d[3] = set_word(r->d[3], 0x0002u);           /* 0x00560A move.w #$2, d3 */
    r->d[4] = set_word(r->d[4], 0x0080u);           /* 0x00560E move.w #$80, d4 */
    r->a[7] += 4u;                                  /* 0x005612 rts */
    return 0;
}
