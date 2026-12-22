/* ROM 0x00F2BC: move of the character with the table at 0x00EE64, number 0x10: strong attack (animation 0x2D), when no special move (0x006A32) starts. */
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

int Kk_00F2BC(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    push_long(m, r, 0x00F2C0u);                                        /* 0x00F2BC jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_00F2D2;             /* 0x00F2C0..0x00F2C6 btst.b #$5, $1(a2) ; beq.b $f2d2 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x00F2C8..0x00F2CE bclr.b #$5, $1(a2) ; bra.w $ee56 */
    r->pc = 0x00EE56u; return 0;
L_00F2D2:
    if (play_sound(m, r, 0xAEu, 0x00F2E0u) < 0) return -1;             /* 0x00F2D2..0x00F2E0 jsr $7c16.l, sound 0xAE */
    if (play_sound(m, r, 0x84u, 0x00F2F2u) < 0) return -1;             /* 0x00F2E4..0x00F2F2 jsr $7c16.l, sound 0x84 */
    wr16(m, a2 + 0x5Au, 0x002Du);                                      /* 0x00F2F6..0x00F2FC move.w #$2d, $5a(a2) ; jmp $5b7a.w */
    r->pc = 0x005B7Au; return 0;
}
