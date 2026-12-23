/* ROM 0x0514E8: set up D0=0x12B0, D5=0x0A, D4=0x400007 and call Kk_003E3C */
#include "kk_auto.h"

/* The callee refused: the ROM writes an error code and hangs at 0x003E26 (D0 not a sprite code) or 0x003E30 (list full) */
static int sprite_error(const f3mem_t *m, f3regs_t *r)
{
    r->pc = (uint16_t)r->d[0] >= 0x1527u ? 0x003E1Eu : 0x003E28u;
    return Kk_003E1E(m, r);
}

int Kk_0514E8(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0514E8  move.w #$12b0, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x12B0u;

    /* 0x0514EC  move.b #$a, d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | 0x0Au;

    /* 0x0514F0  move.l #$400007, d4 */
    r->d[4] = 0x00400007u;

    /* 0x0514F6  jsr $3e3c.l */
    push_long(m, r, 0x0514FCu);
    if (Kk_003E3C(m, r) < 0) return sprite_error(m, r);

    /* 0x0514FC  rts */
    r->a[7] += 4u;
    return 0;
}
