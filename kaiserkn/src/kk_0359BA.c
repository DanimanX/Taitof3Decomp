/* ROM 0x0359BA: branch to Kk_0358B6 if D2.w > 0x85 (unsigned) or A3+0x62 > 4 (signed); else set D0.w=9 and call Kk_02A96A (yields at 0x000A86). */
#include "kk_auto.h"

int Kk_0359BA(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2w = (uint16_t)r->d[2];
    uint32_t a3 = r->a[3];

    if (d2w > 0x0085u) {                                           /* 0x0359BA..0x0359BE cmpi.w #$85,d2 ; bhi.w $358b6 */
        r->pc = 0x000358B6u;
        return Kk_0358B6(m, r);
    }

    if ((int16_t)rd16(m, a3 + 0x62u) > 4) {                        /* 0x0359C2..0x0359C8 cmpi.w #$4,$62(a3) ; bgt.w $358b6 */
        r->pc = 0x000358B6u;
        return Kk_0358B6(m, r);
    }

    r->d[0] = set_word(r->d[0], 0x0009u);                          /* 0x0359CC move.w #$9,d0 */
    push_long(m, r, 0x000359D6u);                                  /* 0x0359D0 jsr $2a96a.l */
    r->pc = 0x0002A96Au;
    return Kk_02A96A(m, r);

    /* 0x0359D6 bra.w $337c8 (no capture reaches it yet, not counted) */
}
