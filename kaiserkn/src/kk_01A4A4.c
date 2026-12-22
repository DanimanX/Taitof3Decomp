/* ROM 0x01A4A4: fighter code, one entry per move (A2+0x58 = move number, reached with jmp through a word table); table
 * 0x01A0F8: 0x01A4A4 (move E), 0x01A4D6 (move F), 0x01A51A (move 10), 0x01A55E (move 11), 0x01A590 (move 12), 0x01A5CC (move
 * 13), 0x01A5FE (move 14). */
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

int Kk_01A4A4(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01A4D6u: goto L_01A4D6;
    case 0x01A51Au: goto L_01A51A;
    case 0x01A55Eu: goto L_01A55E;
    case 0x01A590u: goto L_01A590;
    case 0x01A5CCu: goto L_01A5CC;
    case 0x01A5FEu: goto L_01A5FE;
    default: goto L_01A4A4;
    }
L_01A4A4:
    push_long(m, r, 0x01A4A8u);                                        /* 0x01A4A4 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01A4BA;             /* 0x01A4A8..0x01A4AE btst.b #$5, $1(a2) ; beq.b $1a4ba */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01A4B0..0x01A4B6 bclr.b #$5, $1(a2) ; bra.w $1a0ea */
    r->pc = 0x01A0EAu; return 0;
L_01A4BA:
    if (play_sound(m, r, 0xB1u, 0x01A4C8u) < 0) return -1;             /* 0x01A4BA..0x01A4C8 jsr $7c16.l, sound 0xB1 */
    wr16(m, a2 + 0x5Au, 0x002Bu);                                      /* 0x01A4CC..0x01A4D2 move.w #$2b, $5a(a2) ; jmp $5b72.w */
    r->pc = 0x005B72u; return 0;
L_01A4D6:
    push_long(m, r, 0x01A4DAu);                                        /* 0x01A4D6 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01A4EC;             /* 0x01A4DA..0x01A4E0 btst.b #$5, $1(a2) ; beq.b $1a4ec */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01A4E2..0x01A4E8 bclr.b #$5, $1(a2) ; bra.w $1a0ea */
    r->pc = 0x01A0EAu; return 0;
L_01A4EC:
    if (play_sound(m, r, 0xB2u, 0x01A4FAu) < 0) return -1;             /* 0x01A4EC..0x01A4FA jsr $7c16.l, sound 0xB2 */
    if (play_sound(m, r, 0x40u, 0x01A50Cu) < 0) return -1;             /* 0x01A4FE..0x01A50C jsr $7c16.l, sound 0x40 */
    wr16(m, a2 + 0x5Au, 0x002Cu);                                      /* 0x01A510..0x01A516 move.w #$2c, $5a(a2) ; jmp $5b76.w */
    r->pc = 0x005B76u; return 0;
L_01A51A:
    push_long(m, r, 0x01A51Eu);                                        /* 0x01A51A jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01A530;             /* 0x01A51E..0x01A524 btst.b #$5, $1(a2) ; beq.b $1a530 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01A526..0x01A52C bclr.b #$5, $1(a2) ; bra.w $1a0ea */
    r->pc = 0x01A0EAu; return 0;
L_01A530:
    if (play_sound(m, r, 0xB2u, 0x01A53Eu) < 0) return -1;             /* 0x01A530..0x01A53E jsr $7c16.l, sound 0xB2 */
    if (play_sound(m, r, 0x41u, 0x01A550u) < 0) return -1;             /* 0x01A542..0x01A550 jsr $7c16.l, sound 0x41 */
    wr16(m, a2 + 0x5Au, 0x002Du);                                      /* 0x01A554..0x01A55A move.w #$2d, $5a(a2) ; jmp $5b7a.w */
    r->pc = 0x005B7Au; return 0;
L_01A55E:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x01A278u; return 0; }      /* 0x01A55E..0x01A560 tst.b (a2) ; bpl.w $1a278 */
    if (play_sound(m, r, 0xAFu, 0x01A572u) < 0) return -1;             /* 0x01A564..0x01A572 jsr $7c16.l, sound 0xAF */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01A586;                      /* 0x01A576..0x01A57A tst.l $34(a2) ; bne.b $1a586 */
    wr16(m, a2 + 0x5Au, 0x0033u);                                      /* 0x01A57C..0x01A582 move.w #$33, $5a(a2) ; jmp $5c9a.w */
    r->pc = 0x005C9Au; return 0;
L_01A586:
    wr16(m, a2 + 0x5Au, 0x003Du);                                      /* 0x01A586..0x01A58C move.w #$3d, $5a(a2) ; jmp $5c9a.w */
    r->pc = 0x005C9Au; return 0;
L_01A590:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x01A2B4u; return 0; }      /* 0x01A590..0x01A592 tst.b (a2) ; bpl.w $1a2b4 */
    if ((rd8(m, a2 + 0x67u) & 0x02u) == 0u) { r->pc = 0x01B7C2u; return 0; } /* 0x01A596..0x01A59C btst.b #$1, $67(a2) ; beq.w $1b7c2 */
    if (play_sound(m, r, 0xB0u, 0x01A5AEu) < 0) return -1;             /* 0x01A5A0..0x01A5AE jsr $7c16.l, sound 0xB0 */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01A5C2;                      /* 0x01A5B2..0x01A5B6 tst.l $34(a2) ; bne.b $1a5c2 */
    wr16(m, a2 + 0x5Au, 0x0034u);                                      /* 0x01A5B8..0x01A5BE move.w #$34, $5a(a2) ; jmp $5ca8.w */
    r->pc = 0x005CA8u; return 0;
L_01A5C2:
    wr16(m, a2 + 0x5Au, 0x003Eu);                                      /* 0x01A5C2..0x01A5C8 move.w #$3e, $5a(a2) ; jmp $5ca8.w */
    r->pc = 0x005CA8u; return 0;
L_01A5CC:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x01A320u; return 0; }      /* 0x01A5CC..0x01A5CE tst.b (a2) ; bpl.w $1a320 */
    if (play_sound(m, r, 0xB1u, 0x01A5E0u) < 0) return -1;             /* 0x01A5D2..0x01A5E0 jsr $7c16.l, sound 0xB1 */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01A5F4;                      /* 0x01A5E4..0x01A5E8 tst.l $34(a2) ; bne.b $1a5f4 */
    wr16(m, a2 + 0x5Au, 0x0035u);                                      /* 0x01A5EA..0x01A5F0 move.w #$35, $5a(a2) ; jmp $5cb4.w */
    r->pc = 0x005CB4u; return 0;
L_01A5F4:
    wr16(m, a2 + 0x5Au, 0x003Fu);                                      /* 0x01A5F4..0x01A5FA move.w #$3f, $5a(a2) ; jmp $5cb4.w */
    r->pc = 0x005CB4u; return 0;
L_01A5FE:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x01A38Cu; return 0; }      /* 0x01A5FE..0x01A600 tst.b (a2) ; bpl.w $1a38c */
    if (play_sound(m, r, 0xB2u, 0x01A612u) < 0) return -1;             /* 0x01A604..0x01A612 jsr $7c16.l, sound 0xB2 */
    if (play_sound(m, r, 0x40u, 0x01A624u) < 0) return -1;             /* 0x01A616..0x01A624 jsr $7c16.l, sound 0x40 */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01A63E;                      /* 0x01A628..0x01A62C tst.l $34(a2) ; bne.b $1a63e */
    wr16(m, a2 + 0x5Au, 0x0036u);                                      /* 0x01A62E move.w #$36, $5a(a2) */
    wr16(m, a2 + 0x5Cu, 0x000Bu);                                      /* 0x01A634..0x01A63A move.w #$b, $5c(a2) ; jmp $5cc0.w */
    r->pc = 0x005CC0u; return 0;
L_01A63E:
    wr16(m, a2 + 0x5Au, 0x0040u);                                      /* 0x01A63E move.w #$40, $5a(a2) */
    wr16(m, a2 + 0x5Cu, 0x000Bu);                                      /* 0x01A644..0x01A64A move.w #$b, $5c(a2) ; jmp $5cc0.w */
    r->pc = 0x005CC0u; return 0;
}
