/* ROM 0x01A69E: fighter code, one entry per move (A2+0x58 = move number, reached with jmp through a word table); table
 * 0x01A0F8: 0x01A69E (move 16). */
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

int Kk_01A69E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    if (play_sound(m, r, 0xAFu, 0x01A6ACu) < 0) return -1;             /* 0x01A69E..0x01A6AC jsr $7c16.l, sound 0xAF */
    push_long(m, r, 0x01A6B4u);                                        /* 0x01A6B0 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x01A6B8u);                                        /* 0x01A6B4 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x34) goto L_01A6C8;             /* 0x01A6B8..0x01A6BC cmpi.w #$34, d0 ; ble.b $1a6c8 */
    wr16(m, a2 + 0x5Au, 0x0024u);                                      /* 0x01A6BE..0x01A6C4 move.w #$24, $5a(a2) ; jmp $5bf0.w */
    r->pc = 0x005BF0u; return 0;
L_01A6C8:
    wr16(m, a2 + 0x5Au, 0x001Au);                                      /* 0x01A6C8..0x01A6CE move.w #$1a, $5a(a2) ; jmp $5bf0.w */
    r->pc = 0x005BF0u; return 0;
}
