/* ROM 0x01BB6E: grounded attack 0x18/0x22 by distance (limit 0x48); airborne: 0x01BE1E */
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

int Kk_01BB6E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    if ((rd8(m, a2) & 0x80u) != 0u) { r->pc = 0x01BE1Eu; return 0; }   /* 0x01BB6E..0x01BB74 btst.b #$7, $0(a2) ; bne.w $1be1e */
    push_long(m, r, 0x01BB7Cu);                                        /* 0x01BB78 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01BB8E;             /* 0x01BB7C..0x01BB82 btst.b #$5, $1(a2) ; beq.b $1bb8e */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01BB84..0x01BB8A bclr.b #$5, $1(a2) ; bra.w $1b8b8 */
    r->pc = 0x01B8B8u; return 0;
L_01BB8E:
    if (play_sound(m, r, 0x6Au, 0x01BB9Cu) < 0) return -1;             /* 0x01BB8E..0x01BB9C jsr $7c16.l, sound 0x6A */
    if (play_sound(m, r, 0xAEu, 0x01BBAEu) < 0) return -1;             /* 0x01BBA0..0x01BBAE jsr $7c16.l, sound 0xAE */
    push_long(m, r, 0x01BBB6u);                                        /* 0x01BBB2 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x01BBBAu);                                        /* 0x01BBB6 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x48) goto L_01BBCA;             /* 0x01BBBA..0x01BBBE cmpi.w #$48, d0 ; ble.b $1bbca */
    wr16(m, a2 + 0x5Au, 0x0022u);                                      /* 0x01BBC0..0x01BBC6 move.w #$22, $5a(a2) ; jmp $5b76.w */
    r->pc = 0x005B76u; return 0;
L_01BBCA:
    wr16(m, a2 + 0x5Au, 0x0018u);                                      /* 0x01BBCA..0x01BBD0 move.w #$18, $5a(a2) ; jmp $5b76.w */
    r->pc = 0x005B76u; return 0;
}
