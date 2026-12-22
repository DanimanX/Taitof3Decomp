/* ROM 0x01E570: fighter code, one entry per move (A2+0x58 = move number, reached with jmp through a word table); table
 * 0x01E0A2: 0x01E570 (move 1A). */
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

int Kk_01E570(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    if (play_sound(m, r, 0xAEu, 0x01E57Eu) < 0) return -1;             /* 0x01E570..0x01E57E jsr $7c16.l, sound 0xAE */
    if (play_sound(m, r, 0x63u, 0x01E590u) < 0) return -1;             /* 0x01E582..0x01E590 jsr $7c16.l, sound 0x63 */
    wr16(m, a2 + 0x5Au, 0x0027u);                                      /* 0x01E594..0x01E59A move.w #$27, $5a(a2) ; jmp $5b7a.w */
    r->pc = 0x005B7Au; return 0;
}
