/* ROM 0x0171AA: grounded attack 0x1A/0x24 by distance (limit 0x4A) */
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

int Kk_0171AA(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    push_long(m, r, 0x0171AEu);                                        /* 0x0171AA jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_0171C0;             /* 0x0171AE..0x0171B4 btst.b #$5, $1(a2) ; beq.b $171c0 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x0171B6..0x0171BC bclr.b #$5, $1(a2) ; bra.w $16b3e */
    r->pc = 0x016B3Eu; return 0;
L_0171C0:
    if (play_sound(m, r, 0xABu, 0x0171CEu) < 0) return -1;             /* 0x0171C0..0x0171CE jsr $7c16.l, sound 0xAB */
    push_long(m, r, 0x0171D6u);                                        /* 0x0171D2 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x0171DAu);                                        /* 0x0171D6 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x4A) goto L_0171EA;             /* 0x0171DA..0x0171DE cmpi.w #$4a, d0 ; ble.b $171ea */
    wr16(m, a2 + 0x5Au, 0x0024u);                                      /* 0x0171E0..0x0171E6 move.w #$24, $5a(a2) ; jmp $5bf0.w */
    r->pc = 0x005BF0u; return 0;
L_0171EA:
    wr16(m, a2 + 0x5Au, 0x001Au);                                      /* 0x0171EA..0x0171F0 move.w #$1a, $5a(a2) ; jmp $5bf0.w */
    r->pc = 0x005BF0u; return 0;
}
