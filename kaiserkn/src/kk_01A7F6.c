/* ROM 0x01A7F6: fighter code, one entry per move (A2+0x58 = move number, reached with jmp through a word table); table
 * 0x01A0F8: 0x01A7F6 (move 1B). */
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

int Kk_01A7F6(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    if (play_sound(m, r, 0xAFu, 0x01A804u) < 0) return -1;             /* 0x01A7F6..0x01A804 jsr $7c16.l, sound 0xAF */
    wr16(m, a2 + 0x5Au, 0x002Eu);                                      /* 0x01A808..0x01A80E move.w #$2e, $5a(a2) ; jmp $5bf0.w */
    r->pc = 0x005BF0u; return 0;
}
