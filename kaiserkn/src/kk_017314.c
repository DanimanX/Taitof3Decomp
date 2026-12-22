/* ROM 0x017314: grounded attack 0x1E/0x28 by distance (limit 0x44) */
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

int Kk_017314(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    push_long(m, r, 0x017318u);                                        /* 0x017314 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01732A;             /* 0x017318..0x01731E btst.b #$5, $1(a2) ; beq.b $1732a */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x017320..0x017326 bclr.b #$5, $1(a2) ; bra.w $16b3e */
    r->pc = 0x016B3Eu; return 0;
L_01732A:
    if (play_sound(m, r, 0xAEu, 0x017338u) < 0) return -1;             /* 0x01732A..0x017338 jsr $7c16.l, sound 0xAE */
    push_long(m, r, 0x017340u);                                        /* 0x01733C jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x017344u);                                        /* 0x017340 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x44) goto L_017368;             /* 0x017344..0x017348 cmpi.w #$44, d0 ; ble.b $17368 */
    if (play_sound(m, r, 0x59u, 0x017358u) < 0) return -1;             /* 0x01734A..0x017358 jsr $7c16.l, sound 0x59 */
    wr16(m, a2 + 0x5Au, 0x0028u);                                      /* 0x01735C..0x017362 move.w #$28, $5a(a2) ; jmp $17490.l */
    r->pc = 0x017490u; return 0;
L_017368:
    if (play_sound(m, r, 0x5Fu, 0x017376u) < 0) return -1;             /* 0x017368..0x017376 jsr $7c16.l, sound 0x5F */
    wr16(m, a2 + 0x5Au, 0x001Eu);                                      /* 0x01737A..0x017380 move.w #$1e, $5a(a2) ; jmp $5b7a.w */
    r->pc = 0x005B7Au; return 0;
}
