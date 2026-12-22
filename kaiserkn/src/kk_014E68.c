/* ROM 0x014E68: dash 0x014CFA, unused variant of its end sound (0x1A) */
#include "kk_auto.h"

/* movem.l d0,-(a7) ; move.w #sound,d0 ; jsr $7c16.l ; movem.l (a7)+,d0 */
static int play_sound(const f3mem_t *m, f3regs_t *r, uint16_t sound, uint32_t ret)
{
    push_long(m, r, r->d[0]);
    r->d[0] = set_word(r->d[0], sound);
    push_long(m, r, ret);
    if (Kk_007C16(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_014E68(const f3mem_t *m, f3regs_t *r)
{

    if (play_sound(m, r, 0x1Au, 0x014E76u) < 0) return -1;             /* 0x014E68..0x014E76 jsr $7c16.l, sound 0x1A */
    r->pc = 0x014E7Au; return 0;
}
