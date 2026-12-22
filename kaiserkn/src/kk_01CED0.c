/* ROM 0x01CED0: fighter code reached from the code before it. */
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

int Kk_01CED0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    push_long(m, r, 0x01CED4u);                                        /* 0x01CED0 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01CEE6;             /* 0x01CED4..0x01CEDA btst.b #$5, $1(a2) ; beq.b $1cee6 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01CEDC..0x01CEE2 bclr.b #$5, $1(a2) ; bra.w $1cc12 */
    r->pc = 0x01CC12u; return 0;
L_01CEE6:
    if (play_sound(m, r, 0xADu, 0x01CEF4u) < 0) return -1;             /* 0x01CEE6..0x01CEF4 jsr $7c16.l, sound 0xAD */
    push_long(m, r, 0x01CEFCu);                                        /* 0x01CEF8 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x01CF00u);                                        /* 0x01CEFC jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x45) goto L_01CF10;             /* 0x01CF00..0x01CF04 cmpi.w #$45, d0 ; ble.b $1cf10 */
    wr16(m, a2 + 0x5Au, 0x0023u);                                      /* 0x01CF06..0x01CF0C move.w #$23, $5a(a2) ; jmp $5b7a.w */
    r->pc = 0x005B7Au; return 0;
L_01CF10:
    wr16(m, a2 + 0x5Au, 0x0019u);                                      /* 0x01CF10..0x01CF16 move.w #$19, $5a(a2) ; jmp $5b7a.w */
    r->pc = 0x005B7Au; return 0;
}
