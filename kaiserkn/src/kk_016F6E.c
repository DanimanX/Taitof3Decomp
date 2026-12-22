/* ROM 0x016F6E: fighter move code reached through the jump table at 0x016B4C: one entry per handler: 0x016F6E
 * (animation 0x29, sound 0xAB), 0x016FA0 (animation 0x2A, sound 0xAC), 0x016FD2 (animation 0x2B, sound 0xAD),
 * 0x017004 (animation 0x2C, sound 0xAE/0x5B), 0x017048 (animation 0x2D, sound 0xAE/0x59). */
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

int Kk_016F6E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x016FA0u: goto L_016FA0;
    case 0x016FD2u: goto L_016FD2;
    case 0x017004u: goto L_017004;
    case 0x017048u: goto L_017048;
    default: goto L_016F6E;
    }
L_016F6E:
    push_long(m, r, 0x016F72u);                                        /* 0x016F6E jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_016F84;             /* 0x016F72..0x016F78 btst.b #$5, $1(a2) ; beq.b $16f84 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x016F7A..0x016F80 bclr.b #$5, $1(a2) ; bra.w $16b3e */
    r->pc = 0x016B3Eu; return 0;
L_016F84:
    if (play_sound(m, r, 0xABu, 0x016F92u) < 0) return -1;             /* 0x016F84..0x016F92 jsr $7c16.l, sound 0xAB */
    wr16(m, a2 + 0x5Au, 0x0029u);                                      /* 0x016F96..0x016F9C move.w #$29, $5a(a2) ; jmp $5bf0.w */
    r->pc = 0x005BF0u; return 0;
L_016FA0:
    push_long(m, r, 0x016FA4u);                                        /* 0x016FA0 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_016FB6;             /* 0x016FA4..0x016FAA btst.b #$5, $1(a2) ; beq.b $16fb6 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x016FAC..0x016FB2 bclr.b #$5, $1(a2) ; bra.w $16b3e */
    r->pc = 0x016B3Eu; return 0;
L_016FB6:
    if (play_sound(m, r, 0xACu, 0x016FC4u) < 0) return -1;             /* 0x016FB6..0x016FC4 jsr $7c16.l, sound 0xAC */
    wr16(m, a2 + 0x5Au, 0x002Au);                                      /* 0x016FC8..0x016FCE move.w #$2a, $5a(a2) ; jmp $5b6e.w */
    r->pc = 0x005B6Eu; return 0;
L_016FD2:
    push_long(m, r, 0x016FD6u);                                        /* 0x016FD2 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_016FE8;             /* 0x016FD6..0x016FDC btst.b #$5, $1(a2) ; beq.b $16fe8 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x016FDE..0x016FE4 bclr.b #$5, $1(a2) ; bra.w $16b3e */
    r->pc = 0x016B3Eu; return 0;
L_016FE8:
    if (play_sound(m, r, 0xADu, 0x016FF6u) < 0) return -1;             /* 0x016FE8..0x016FF6 jsr $7c16.l, sound 0xAD */
    wr16(m, a2 + 0x5Au, 0x002Bu);                                      /* 0x016FFA..0x017000 move.w #$2b, $5a(a2) ; jmp $5b72.w */
    r->pc = 0x005B72u; return 0;
L_017004:
    push_long(m, r, 0x017008u);                                        /* 0x017004 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01701A;             /* 0x017008..0x01700E btst.b #$5, $1(a2) ; beq.b $1701a */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x017010..0x017016 bclr.b #$5, $1(a2) ; bra.w $16b3e */
    r->pc = 0x016B3Eu; return 0;
L_01701A:
    if (play_sound(m, r, 0xAEu, 0x017028u) < 0) return -1;             /* 0x01701A..0x017028 jsr $7c16.l, sound 0xAE */
    if (play_sound(m, r, 0x5Bu, 0x01703Au) < 0) return -1;             /* 0x01702C..0x01703A jsr $7c16.l, sound 0x5B */
    wr16(m, a2 + 0x5Au, 0x002Cu);                                      /* 0x01703E..0x017044 move.w #$2c, $5a(a2) ; jmp $5b76.w */
    r->pc = 0x005B76u; return 0;
L_017048:
    push_long(m, r, 0x01704Cu);                                        /* 0x017048 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01705E;             /* 0x01704C..0x017052 btst.b #$5, $1(a2) ; beq.b $1705e */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x017054..0x01705A bclr.b #$5, $1(a2) ; bra.w $16b3e */
    r->pc = 0x016B3Eu; return 0;
L_01705E:
    if (play_sound(m, r, 0xAEu, 0x01706Cu) < 0) return -1;             /* 0x01705E..0x01706C jsr $7c16.l, sound 0xAE */
    if (play_sound(m, r, 0x59u, 0x01707Eu) < 0) return -1;             /* 0x017070..0x01707E jsr $7c16.l, sound 0x59 */
    wr16(m, a2 + 0x5Au, 0x002Du);                                      /* 0x017082..0x017088 move.w #$2d, $5a(a2) ; jmp $5b7a.w */
    r->pc = 0x005B7Au; return 0;
}
