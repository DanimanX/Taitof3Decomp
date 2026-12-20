/* ROM 0x00999E: pop saved word arg, clear tilemap rectangle via Kk_009BBE, decrement active timer words via Kk_000C16, clear A5-0x7EA0 and A5-0x7EAC, and stop at 0x0099B2 rts. */
#include "kk_auto.h"

int Kk_00999E(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 2u;                                                 /* 0x00999E addq.l #$2, a7 */
    push_long(m, r, 0x000099A4u);                                  /* 0x0099A0 jsr $9bbe(pc) */
    if (Kk_009BBE(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x000099AAu);                                  /* 0x0099A4 jsr $c16.l */
    if (Kk_000C16(m, r) < 0) {
        return -1;
    }
    wr8(m, r->a[5] - 0x7EA0u, 0u);                                 /* 0x0099AA sf.b -$7ea0(a5) */
    wr32(m, r->a[5] - 0x7EACu, 0u);                                /* 0x0099AE clr.l -$7eac(a5) */
    return 0;                                                      /* exits at 0x0099B2 rts (stack untouched) */
}
