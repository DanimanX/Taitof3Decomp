/* ROM 0x06184C: advance and draw animation slot 0 descriptor 0x3D (limit 0xFF, d4=2) via 0x05FB8A. */
#include "kk_auto.h"

/* The callee refused: the ROM writes an error code and hangs at 0x003E26 (D0 not a sprite code) or 0x003E30 (list full) */
static int sprite_error(const f3mem_t *m, f3regs_t *r)
{
    r->pc = (uint16_t)r->d[0] >= 0x1527u ? 0x003E1Eu : 0x003E28u;
    return Kk_003E1E(m, r);
}

int Kk_06184C(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x0000003Du;                                      /* 0x06184C moveq #$3d,d0 */
    r->d[4] = 0x00000002u;                                      /* 0x06184E moveq #$2,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;                  /* 0x061850 move.b #$ff,d1 */
    push_long(m, r, 0x06185Au);                                 /* 0x061854 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) { sprite_error(m, r); return 0; }   /* hung in the sprite routine */
    r->a[7] += 4u;                                              /* 0x06185A rts */
    return 0;
}
