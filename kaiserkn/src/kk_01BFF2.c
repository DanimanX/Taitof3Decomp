/* ROM 0x01BFF2: fighter code, one entry per move (A2+0x58 = move number, reached with jmp through a word table); table
 * 0x01B8C6: 0x01BFF2 (move 1A). */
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

int Kk_01BFF2(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    push_long(m, r, 0x01BFF6u);                                        /* 0x01BFF2 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01C008;             /* 0x01BFF6..0x01BFFC btst.b #$5, $1(a2) ; beq.b $1c008 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01BFFE..0x01C004 bclr.b #$5, $1(a2) ; bra.w $1b8b8 */
    r->pc = 0x01B8B8u; return 0;
L_01C008:
    if (play_sound(m, r, 0x6Au, 0x01C016u) < 0) return -1;             /* 0x01C008..0x01C016 jsr $7c16.l, sound 0x6A */
    if (play_sound(m, r, 0xAEu, 0x01C028u) < 0) return -1;             /* 0x01C01A..0x01C028 jsr $7c16.l, sound 0xAE */
    push_long(m, r, 0x01C030u);                                        /* 0x01C02C jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x01C034u);                                        /* 0x01C030 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x36) goto L_01C044;             /* 0x01C034..0x01C038 cmpi.w #$36, d0 ; ble.b $1c044 */
    wr16(m, a2 + 0x5Au, 0x0028u);                                      /* 0x01C03A..0x01C040 move.w #$28, $5a(a2) ; jmp $5b7a.w */
    r->pc = 0x005B7Au; return 0;
L_01C044:
    wr16(m, a2 + 0x5Au, 0x001Eu);                                      /* 0x01C044..0x01C04A move.w #$1e, $5a(a2) ; jmp $5b7a.w */
    r->pc = 0x005B7Au; return 0;
}
