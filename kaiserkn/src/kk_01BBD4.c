/* ROM 0x01BBD4: grounded attack 0x19/0x23 by distance (limit 0x48); airborne: 0x01BE62 */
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

int Kk_01BBD4(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    if ((rd8(m, a2) & 0x80u) != 0u) { r->pc = 0x01BE62u; return 0; }   /* 0x01BBD4..0x01BBDA btst.b #$7, $0(a2) ; bne.w $1be62 */
    push_long(m, r, 0x01BBE2u);                                        /* 0x01BBDE jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01BBF4;             /* 0x01BBE2..0x01BBE8 btst.b #$5, $1(a2) ; beq.b $1bbf4 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01BBEA..0x01BBF0 bclr.b #$5, $1(a2) ; bra.w $1b8b8 */
    r->pc = 0x01B8B8u; return 0;
L_01BBF4:
    if (play_sound(m, r, 0x6Au, 0x01BC02u) < 0) return -1;             /* 0x01BBF4..0x01BC02 jsr $7c16.l, sound 0x6A */
    if (play_sound(m, r, 0xAEu, 0x01BC14u) < 0) return -1;             /* 0x01BC06..0x01BC14 jsr $7c16.l, sound 0xAE */
    push_long(m, r, 0x01BC1Cu);                                        /* 0x01BC18 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x01BC20u);                                        /* 0x01BC1C jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x48) goto L_01BC30;             /* 0x01BC20..0x01BC24 cmpi.w #$48, d0 ; ble.b $1bc30 */
    wr16(m, a2 + 0x5Au, 0x0023u);                                      /* 0x01BC26..0x01BC2C move.w #$23, $5a(a2) ; jmp $5b7a.w */
    r->pc = 0x005B7Au; return 0;
L_01BC30:
    wr16(m, a2 + 0x5Au, 0x0019u);                                      /* 0x01BC30..0x01BC36 move.w #$19, $5a(a2) ; jmp $5b7a.w */
    r->pc = 0x005B7Au; return 0;
}
