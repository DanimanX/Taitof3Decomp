/* ROM 0x01E5A8: fighter code, one entry per move (A2+0x58 = move number, reached with jmp through a word table); table
 * 0x01E0A2: 0x01E5A8 (move 1B/1C), 0x01E5C4 (move 1D/1E/1F), 0x01E5F2 (move 20/21/22), 0x01E636 (move 23), 0x01E67A (move 24),
 * 0x01E6B0 (move 29), 0x01E6B4 (move 2A). */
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

int Kk_01E5A8(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01E5C4u: goto L_01E5C4;
    case 0x01E5F2u: goto L_01E5F2;
    case 0x01E636u: goto L_01E636;
    case 0x01E67Au: goto L_01E67A;
    case 0x01E6B0u: goto L_01E6B0;
    case 0x01E6B4u: goto L_01E6B4;
    default: goto L_01E5A8;
    }
L_01E5A8:
    if (play_sound(m, r, 0xACu, 0x01E5B6u) < 0) return -1;             /* 0x01E5A8..0x01E5B6 jsr $7c16.l, sound 0xAC */
    wr16(m, a2 + 0x5Au, 0x002Eu);                                      /* 0x01E5BA..0x01E5C0 move.w #$2e, $5a(a2) ; jmp $5b6e.w */
    r->pc = 0x005B6Eu; return 0;
L_01E5C4:
    if (play_sound(m, r, 0xADu, 0x01E5D2u) < 0) return -1;             /* 0x01E5C4..0x01E5D2 jsr $7c16.l, sound 0xAD */
    if (play_sound(m, r, 0x62u, 0x01E5E4u) < 0) return -1;             /* 0x01E5D6..0x01E5E4 jsr $7c16.l, sound 0x62 */
    wr16(m, a2 + 0x5Au, 0x002Fu);                                      /* 0x01E5E8..0x01E5EE move.w #$2f, $5a(a2) ; jmp $5b76.w */
    r->pc = 0x005B76u; return 0;
L_01E5F2:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x01E4F0u; return 0; }      /* 0x01E5F2..0x01E5F4 tst.b (a2) ; bpl.w $1e4f0 */
    if (play_sound(m, r, 0xADu, 0x01E606u) < 0) return -1;             /* 0x01E5F8..0x01E606 jsr $7c16.l, sound 0xAD */
    if (play_sound(m, r, 0x62u, 0x01E618u) < 0) return -1;             /* 0x01E60A..0x01E618 jsr $7c16.l, sound 0x62 */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01E62C;                      /* 0x01E61C..0x01E620 tst.l $34(a2) ; bne.b $1e62c */
    wr16(m, a2 + 0x5Au, 0x0038u);                                      /* 0x01E622..0x01E628 move.w #$38, $5a(a2) ; jmp $5cb4.w */
    r->pc = 0x005CB4u; return 0;
L_01E62C:
    wr16(m, a2 + 0x5Au, 0x0042u);                                      /* 0x01E62C..0x01E632 move.w #$42, $5a(a2) ; jmp $5cb4.w */
    r->pc = 0x005CB4u; return 0;
L_01E636:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x01E538u; return 0; }      /* 0x01E636..0x01E638 tst.b (a2) ; bpl.w $1e538 */
L_01E63C:
    if (play_sound(m, r, 0xAEu, 0x01E64Au) < 0) return -1;             /* 0x01E63C..0x01E64A jsr $7c16.l, sound 0xAE */
    if (play_sound(m, r, 0x63u, 0x01E65Cu) < 0) return -1;             /* 0x01E64E..0x01E65C jsr $7c16.l, sound 0x63 */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01E670;                      /* 0x01E660..0x01E664 tst.l $34(a2) ; bne.b $1e670 */
    wr16(m, a2 + 0x5Au, 0x0039u);                                      /* 0x01E666..0x01E66C move.w #$39, $5a(a2) ; jmp $5ccc.w */
    r->pc = 0x005CCCu; return 0;
L_01E670:
    wr16(m, a2 + 0x5Au, 0x0043u);                                      /* 0x01E670..0x01E676 move.w #$43, $5a(a2) ; jmp $5ccc.w */
    r->pc = 0x005CCCu; return 0;
L_01E67A:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x01E570u; return 0; }      /* 0x01E67A..0x01E67C tst.b (a2) ; bpl.w $1e570 */
    if ((int32_t)rd32(m, a2 + 0x08u) < 0x430000) goto L_01E6AE;        /* 0x01E680..0x01E688 cmpi.l #$430000, $8(a2) ; blt.b $1e6ae */
    if ((rd8(m, a2 + 0x03u) & 0x02u) != 0u) goto L_01E6AE;             /* 0x01E68A..0x01E690 btst.b #$1, $3(a2) ; bne.b $1e6ae */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0x69u);            /* 0x01E692 move.b $69(a2), d0 */
    if ((r->d[0] & 0x01u) != 0u) goto L_01E6AE;                        /* 0x01E696..0x01E69A btst.b #$0, d0 ; bne.b $1e6ae */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0x67u);            /* 0x01E69C move.b $67(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)~(uint8_t)r->d[0];    /* 0x01E6A0 not.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & 0x0Fu); /* 0x01E6A2 andi.b #$f, d0 */
    if ((r->d[0] & 0x02u) != 0u) { r->pc = 0x01E874u; return 0; }      /* 0x01E6A6..0x01E6AA btst.b #$1, d0 ; bne.w $1e874 */
L_01E6AE:
    goto L_01E63C;                                                     /* 0x01E6AE bra.b $1e63c */
L_01E6B0:
    r->pc = 0x005FA4u; return 0;                                       /* 0x01E6B0 jmp $5fa4.w */
L_01E6B4:
    r->pc = 0x005FA4u; return 0;                                       /* 0x01E6B4 jmp $5fa4.w */
}
