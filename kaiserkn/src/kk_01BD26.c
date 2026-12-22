/* ROM 0x01BD26: fighter code, one entry per move (A2+0x58 = move number, reached with jmp through a word table); table
 * 0x01B8C6: 0x01BD26 (move 10). */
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

int Kk_01BD26(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    push_long(m, r, 0x01BD2Au);                                        /* 0x01BD26 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01BD3C;             /* 0x01BD2A..0x01BD30 btst.b #$5, $1(a2) ; beq.b $1bd3c */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01BD32..0x01BD38 bclr.b #$5, $1(a2) ; bra.w $1b8b8 */
    r->pc = 0x01B8B8u; return 0;
L_01BD3C:
    if (play_sound(m, r, 0x6Au, 0x01BD4Au) < 0) return -1;             /* 0x01BD3C..0x01BD4A jsr $7c16.l, sound 0x6A */
    if (play_sound(m, r, 0xAEu, 0x01BD5Cu) < 0) return -1;             /* 0x01BD4E..0x01BD5C jsr $7c16.l, sound 0xAE */
    wr16(m, a2 + 0x5Au, 0x002Du);                                      /* 0x01BD60..0x01BD66 move.w #$2d, $5a(a2) ; jmp $5b7a.w */
    r->pc = 0x005B7Au; return 0;
}
