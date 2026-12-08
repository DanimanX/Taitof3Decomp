/* ROM 0x028D14: negate the long at A5-0x2954 (0x4056AC) into A5-0x294C (0x4056B4),
 * then store the low word of ((long at A5-0x2960 (0x4056A0) >> 8) - 0x100) at
 * A5-0x295C (0x4056A4).  The subi.w only touches the LOW word of D0, so the high
 * word of D0 keeps the shifted source value. */
#include "gl_auto.h"

int Gl_028D14(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0, s;
    uint16_t lw;

    /* 0x028D14 move.l -$2954(a5),d0 ; 0x028D18 neg.l d0 ; 0x028D1A move.l d0,-$294c(a5) */
    d0 = (uint32_t)(-(int32_t)rd32(m, a5 - 0x2954u));
    wr32(m, a5 - 0x294Cu, d0);

    /* 0x028D1E move.l -$2960(a5),d0 ; 0x028D22 asr.l #$8,d0 */
    s = (uint32_t)((int32_t)rd32(m, a5 - 0x2960u) >> 8);

    /* 0x028D24 subi.w #$100,d0 : word op -> only bits 0..15 change */
    lw = (uint16_t)((uint16_t)(s & 0xFFFFu) - (uint16_t)0x0100u);
    d0 = (s & 0xFFFF0000u) | (uint32_t)lw;

    /* 0x028D28 move.w d0,-$295c(a5) ; 0x028D2C rts */
    wr16(m, a5 - 0x295Cu, lw);

    r->d[0] = d0;
    r->a[7] = r->a[7] + 4u;   /* the rts pops the caller's PC */
    return 0;
}
