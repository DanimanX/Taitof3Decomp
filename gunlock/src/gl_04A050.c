/* ROM 0x04A050: second-half dispatch of 0x04A038: test $4(a0) sign to set bit 1
 * of D0, then jump through the 4-entry long table at 0x04A060. */
#include "gl_auto.h"

int Gl_04A050(const f3mem_t *m, f3regs_t *r)
{
    /* 0x04A050 tst.w $4(a0) ; 0x04A054 bpl.b $4a05a ; 0x04A056 bset.b #$1, d0 */
    if ((int16_t)rd16(m, r->a[0] + 4u) < 0) {
        /* 0x04A056 (no capture reaches it yet, not counted) */
        r->d[0] |= 2u;
    }

    /* 0x04A05A jmp ([$4a060, pc, d0.w * 4]) */
    switch ((int16_t)(r->d[0] & 0xFFFFu)) {
    case 0:
        return Gl_04A0C4(m, r);
    case 1:
        /* 0x04A070 (no capture reaches it yet, not counted) */
        return Gl_04A070(m, r);
    case 2:
        /* 0x04A094 (no capture reaches it yet, not counted) */
        return Gl_04A094(m, r);
    case 3:
        /* 0x04A0AC (no capture reaches it yet, not counted) */
        return Gl_04A0AC(m, r);
    default:
        return -1;
    }
}
