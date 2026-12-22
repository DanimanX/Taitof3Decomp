/* ROM 0x017122: aerial attack 0x36/0x40 */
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

int Kk_017122(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x016E90u; return 0; }      /* 0x017122..0x017124 tst.b (a2) ; bpl.w $16e90 */
    if (play_sound(m, r, 0xAEu, 0x017136u) < 0) return -1;             /* 0x017128..0x017136 jsr $7c16.l, sound 0xAE */
    if (play_sound(m, r, 0x5Bu, 0x017148u) < 0) return -1;             /* 0x01713A..0x017148 jsr $7c16.l, sound 0x5B */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01715C;                      /* 0x01714C..0x017150 tst.l $34(a2) ; bne.b $1715c */
    wr16(m, a2 + 0x5Au, 0x0036u);                                      /* 0x017152..0x017158 move.w #$36, $5a(a2) ; jmp $5cc0.w */
    r->pc = 0x005CC0u; return 0;
L_01715C:
    wr16(m, a2 + 0x5Au, 0x0040u);                                      /* 0x01715C..0x017162 move.w #$40, $5a(a2) ; jmp $5cc0.w */
    r->pc = 0x005CC0u; return 0;
}
