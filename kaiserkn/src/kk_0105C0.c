/* ROM 0x0105C0: grounded attack 0x15/0x1F by distance (limit 0x36); airborne: 0x0108A2 */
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

int Kk_0105C0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    if ((rd8(m, a2) & 0x80u) != 0u) { r->pc = 0x0108A2u; return 0; }   /* 0x0105C0..0x0105C6 btst.b #$7, $0(a2) ; bne.w $108a2 */
    push_long(m, r, 0x0105CEu);                                        /* 0x0105CA jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_0105E0;             /* 0x0105CE..0x0105D4 btst.b #$5, $1(a2) ; beq.b $105e0 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x0105D6..0x0105DC bclr.b #$5, $1(a2) ; bra.w $103d4 */
    r->pc = 0x0103D4u; return 0;
L_0105E0:
    if (play_sound(m, r, 0xAFu, 0x0105EEu) < 0) return -1;             /* 0x0105E0..0x0105EE jsr $7c16.l, sound 0xAF */
    push_long(m, r, 0x0105F6u);                                        /* 0x0105F2 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x0105FAu);                                        /* 0x0105F6 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x36) goto L_01060A;             /* 0x0105FA..0x0105FE cmpi.w #$36, d0 ; ble.b $1060a */
    wr16(m, a2 + 0x5Au, 0x001Fu);                                      /* 0x010600..0x010606 move.w #$1f, $5a(a2) ; jmp $5bf0.w */
    r->pc = 0x005BF0u; return 0;
L_01060A:
    wr16(m, a2 + 0x5Au, 0x0015u);                                      /* 0x01060A..0x010610 move.w #$15, $5a(a2) ; jmp $5bf0.w */
    r->pc = 0x005BF0u; return 0;
}
