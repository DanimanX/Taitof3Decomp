/* ROM 0x013D96: grounded attack 0x19/0x23 by distance (limit 0x45); airborne: 0x014070 */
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

int Kk_013D96(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    if ((rd8(m, a2) & 0x80u) != 0u) { r->pc = 0x014070u; return 0; }   /* 0x013D96..0x013D9C btst.b #$7, $0(a2) ; bne.w $14070 */
    push_long(m, r, 0x013DA4u);                                        /* 0x013DA0 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_013DB6;             /* 0x013DA4..0x013DAA btst.b #$5, $1(a2) ; beq.b $13db6 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x013DAC..0x013DB2 bclr.b #$5, $1(a2) ; bra.w $13a98 */
    r->pc = 0x013A98u; return 0;
L_013DB6:
    if (play_sound(m, r, 0xAEu, 0x013DC4u) < 0) return -1;             /* 0x013DB6..0x013DC4 jsr $7c16.l, sound 0xAE */
    if (play_sound(m, r, 0x19u, 0x013DD6u) < 0) return -1;             /* 0x013DC8..0x013DD6 jsr $7c16.l, sound 0x19 */
    push_long(m, r, 0x013DDEu);                                        /* 0x013DDA jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x013DE2u);                                        /* 0x013DDE jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x45) goto L_013DF2;             /* 0x013DE2..0x013DE6 cmpi.w #$45, d0 ; ble.b $13df2 */
    wr16(m, a2 + 0x5Au, 0x0023u);                                      /* 0x013DE8..0x013DEE move.w #$23, $5a(a2) ; jmp $5b7a.w */
    r->pc = 0x005B7Au; return 0;
L_013DF2:
    wr16(m, a2 + 0x5Au, 0x0019u);                                      /* 0x013DF2..0x013DF8 move.w #$19, $5a(a2) ; jmp $5b7a.w */
    r->pc = 0x005B7Au; return 0;
}
