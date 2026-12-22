/* ROM 0x013D30: grounded attack 0x18/0x22 by distance (limit 0x43); airborne: 0x014016 */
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

int Kk_013D30(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    if ((rd8(m, a2) & 0x80u) != 0u) { r->pc = 0x014016u; return 0; }   /* 0x013D30..0x013D36 btst.b #$7, $0(a2) ; bne.w $14016 */
    push_long(m, r, 0x013D3Eu);                                        /* 0x013D3A jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_013D50;             /* 0x013D3E..0x013D44 btst.b #$5, $1(a2) ; beq.b $13d50 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x013D46..0x013D4C bclr.b #$5, $1(a2) ; bra.w $13a98 */
    r->pc = 0x013A98u; return 0;
L_013D50:
    if (play_sound(m, r, 0xAEu, 0x013D5Eu) < 0) return -1;             /* 0x013D50..0x013D5E jsr $7c16.l, sound 0xAE */
    if (play_sound(m, r, 0x18u, 0x013D70u) < 0) return -1;             /* 0x013D62..0x013D70 jsr $7c16.l, sound 0x18 */
    push_long(m, r, 0x013D78u);                                        /* 0x013D74 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x013D7Cu);                                        /* 0x013D78 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x43) goto L_013D8C;             /* 0x013D7C..0x013D80 cmpi.w #$43, d0 ; ble.b $13d8c */
    wr16(m, a2 + 0x5Au, 0x0022u);                                      /* 0x013D82..0x013D88 move.w #$22, $5a(a2) ; jmp $5b76.w */
    r->pc = 0x005B76u; return 0;
L_013D8C:
    wr16(m, a2 + 0x5Au, 0x0018u);                                      /* 0x013D8C..0x013D92 move.w #$18, $5a(a2) ; jmp $5b76.w */
    r->pc = 0x005B76u; return 0;
}
