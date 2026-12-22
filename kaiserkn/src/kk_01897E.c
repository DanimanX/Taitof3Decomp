/* ROM 0x01897E: fighter code, one entry per move (A2+0x58 = move number, reached with jmp through a word table); table
 * 0x0183E2: 0x01897E (move 13). */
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

int Kk_01897E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x018630u; return 0; }      /* 0x01897E..0x018980 tst.b (a2) ; bpl.w $18630 */
    if (play_sound(m, r, 0xADu, 0x018992u) < 0) return -1;             /* 0x018984..0x018992 jsr $7c16.l, sound 0xAD */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_0189A6;                      /* 0x018996..0x01899A tst.l $34(a2) ; bne.b $189a6 */
    wr16(m, a2 + 0x5Au, 0x0035u);                                      /* 0x01899C..0x0189A2 move.w #$35, $5a(a2) ; jmp $5cb4.w */
    r->pc = 0x005CB4u; return 0;
L_0189A6:
    wr16(m, a2 + 0x5Au, 0x003Fu);                                      /* 0x0189A6..0x0189AC move.w #$3f, $5a(a2) ; jmp $5cb4.w */
    r->pc = 0x005CB4u; return 0;
}
