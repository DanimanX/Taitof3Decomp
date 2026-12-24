/* ROM 0x062298: advance and draw animation slot 3 descriptor 0x11 (d4=4, caller D1) via 0x05FB8A. */
#include "kk_auto.h"

/* The callee refused: the ROM writes an error code and hangs at 0x003E26 (D0 not a sprite code) or 0x003E30 (list full) */
static int sprite_error(const f3mem_t *m, f3regs_t *r)
{
    r->pc = (uint16_t)r->d[0] >= 0x1527u ? 0x003E1Eu : 0x003E28u;
    return Kk_003E1E(m, r);
}

int Kk_062298(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x00030011u;                                      /* 0x062298 move.l #$30011,d0 */
    r->d[4] = 0x00000004u;                                      /* 0x06229E moveq #$4,d4 */
    push_long(m, r, 0x0622A6u);                                 /* 0x0622A0 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) { sprite_error(m, r); return 0; }   /* hung in the sprite routine */
    r->a[7] += 4u;                                              /* 0x0622A6 rts */
    return 0;
}
