/* ROM 0x01BCCA: early return of the 0x01BC70 palette-setup routine — the
 * requested palette index (D1.w) is already mapped in A5+0x32B[], so its value
 * D2.w is written back into the caller's argument slot at A7+0x14, the
 * d0-d2/a0 frame is restored and the routine returns:
 *
 *   01BCCA  move.w d2,$14(a7)
 *   01BCCE  bra.b $1bcd6
 *   01BCD6  movem.l (a7)+,d0-d2/a0
 *   01BCDA  rts
 *
 * The capture (F3_INJECT_ABORT, exit 0x01BCDA) takes its post state at the
 * rts, so the draft stops with the SP the ROM has there (entry + 0x10) and
 * does not model the rts pop. */
#include "bb_auto.h"

int Bb_01BCCA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    wr16(m, sp + 0x14u, (uint16_t)r->d[2]);    /* 0x01BCCA move.w d2,$14(a7) */
    /* 0x01BCCE bra.b $1bcd6 ; 0x01BCD6 movem.l (a7)+,d0-d2/a0 */
    r->d[0] = rd32(m, sp + 0u);
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->a[0] = rd32(m, sp + 12u);
    r->a[7] = sp + 0x10u;
    return 0;                                  /* 0x01BCDA rts (captured exit) */
}
