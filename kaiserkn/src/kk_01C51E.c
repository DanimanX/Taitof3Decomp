/* ROM 0x01C51E, 0x01C526: moves 50 of the fighter move table 0x01B8C6. */
#include "kk_auto.h"

int Kk_01C51E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01C526u: goto L_01C526;
    default: goto L_01C51E;
    }
L_01C51E:
    r->d[7] = 0x20000u;                                                /* 0x01C51E..0x01C524 move.l #$20000, d7 ; bra.b $1c532 */
    r->pc = 0x01C532u; return 0;
L_01C526:
    wr16(m, a2 + 0x5Au, 0x004Du);                                      /* 0x01C526 move.w #$4d, $5a(a2) */
    r->d[7] = 0x20000u;                                                /* 0x01C52C move.l #$20000, d7 */
    r->pc = 0x01C532u; return 0;
}
