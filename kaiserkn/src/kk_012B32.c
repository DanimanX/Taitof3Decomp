/* ROM 0x012B32: grounded attack 0x1D/0x27 by distance (limit 0x4D) */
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

int Kk_012B32(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    push_long(m, r, 0x012B36u);                                        /* 0x012B32 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_012B48;             /* 0x012B36..0x012B3C btst.b #$5, $1(a2) ; beq.b $12b48 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x012B3E..0x012B44 bclr.b #$5, $1(a2) ; bra.w $12384 */
    r->pc = 0x012384u; return 0;
L_012B48:
    if (play_sound(m, r, 0xB2u, 0x012B56u) < 0) return -1;             /* 0x012B48..0x012B56 jsr $7c16.l, sound 0xB2 */
    if (play_sound(m, r, 0x04u, 0x012B68u) < 0) return -1;             /* 0x012B5A..0x012B68 jsr $7c16.l, sound 0x04 */
    push_long(m, r, 0x012B70u);                                        /* 0x012B6C jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x012B74u);                                        /* 0x012B70 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x4D) goto L_012B84;             /* 0x012B74..0x012B78 cmpi.w #$4d, d0 ; ble.b $12b84 */
    wr16(m, a2 + 0x5Au, 0x0027u);                                      /* 0x012B7A..0x012B80 move.w #$27, $5a(a2) ; jmp $5b76.w */
    r->pc = 0x005B76u; return 0;
L_012B84:
    wr16(m, a2 + 0x5Au, 0x001Du);                                      /* 0x012B84..0x012B8A move.w #$1d, $5a(a2) ; jmp $5b76.w */
    r->pc = 0x005B76u; return 0;
}
