/* ROM 0x0300EA: mask D0.w to 3 bits; if non-zero branch to 0x02FDDE, else set D0.w=0x000E and call Kk_02A96A (yields at 0x000A86; resume at 0x0300FC branches to 0x02FDDE). */
#include "kk_auto.h"

int Kk_0300EA(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)(r->d[0] & 0x0007u);                  /* 0x0300EA andi.w #$7, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w != 0u) {                                               /* 0x0300EE bne.w $2fdde */
        r->pc = 0x0002FDDEu;
        return 0;
    }

    r->d[0] = set_word(r->d[0], 0x000Eu);                          /* 0x0300F2 move.w #$e, d0 */
    push_long(m, r, 0x000300FCu);                                  /* 0x0300F6 jsr $2a96a.l */
    r->pc = 0x0002A96Au;
    return Kk_02A96A(m, r);                                        /* yields at 0x000A86; 0x0300FC bra.w $2fdde (no capture reaches it yet, not counted) */
}
