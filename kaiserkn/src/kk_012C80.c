/* ROM 0x012C80: fighter move code reached through the jump table at 0x012392: one entry per handler: 0x012C80
 * (animation 0x31, sound 0xB2/0x04), 0x012CC4 (animation 0x32, sound 0xB2/0x06), 0x012D08 (animation 0x38/0x42, sound
 * 0xAF), 0x012D3A (animation 0x39/0x43, sound 0xB0), 0x012D6C (animation 0x3A/0x44, sound 0xB1). */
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

int Kk_012C80(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x012CC4u: goto L_012CC4;
    case 0x012D08u: goto L_012D08;
    case 0x012D3Au: goto L_012D3A;
    case 0x012D6Cu: goto L_012D6C;
    default: goto L_012C80;
    }
L_012C80:
    push_long(m, r, 0x012C84u);                                        /* 0x012C80 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_012C96;             /* 0x012C84..0x012C8A btst.b #$5, $1(a2) ; beq.b $12c96 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x012C8C..0x012C92 bclr.b #$5, $1(a2) ; bra.w $12384 */
    r->pc = 0x012384u; return 0;
L_012C96:
    if (play_sound(m, r, 0xB2u, 0x012CA4u) < 0) return -1;             /* 0x012C96..0x012CA4 jsr $7c16.l, sound 0xB2 */
    if (play_sound(m, r, 0x04u, 0x012CB6u) < 0) return -1;             /* 0x012CA8..0x012CB6 jsr $7c16.l, sound 0x04 */
    wr16(m, a2 + 0x5Au, 0x0031u);                                      /* 0x012CBA..0x012CC0 move.w #$31, $5a(a2) ; jmp $5b76.w */
    r->pc = 0x005B76u; return 0;
L_012CC4:
    push_long(m, r, 0x012CC8u);                                        /* 0x012CC4 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_012CDA;             /* 0x012CC8..0x012CCE btst.b #$5, $1(a2) ; beq.b $12cda */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x012CD0..0x012CD6 bclr.b #$5, $1(a2) ; bra.w $12384 */
    r->pc = 0x012384u; return 0;
L_012CDA:
    if (play_sound(m, r, 0xB2u, 0x012CE8u) < 0) return -1;             /* 0x012CDA..0x012CE8 jsr $7c16.l, sound 0xB2 */
    if (play_sound(m, r, 0x06u, 0x012CFAu) < 0) return -1;             /* 0x012CEC..0x012CFA jsr $7c16.l, sound 0x06 */
    wr16(m, a2 + 0x5Au, 0x0032u);                                      /* 0x012CFE..0x012D04 move.w #$32, $5a(a2) ; jmp $5b7a.w */
    r->pc = 0x005B7Au; return 0;
L_012D08:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x012A24u; return 0; }      /* 0x012D08..0x012D0A tst.b (a2) ; bpl.w $12a24 */
    if (play_sound(m, r, 0xAFu, 0x012D1Cu) < 0) return -1;             /* 0x012D0E..0x012D1C jsr $7c16.l, sound 0xAF */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_012D30;                      /* 0x012D20..0x012D24 tst.l $34(a2) ; bne.b $12d30 */
    wr16(m, a2 + 0x5Au, 0x0038u);                                      /* 0x012D26..0x012D2C move.w #$38, $5a(a2) ; jmp $5c9a.w */
    r->pc = 0x005C9Au; return 0;
L_012D30:
    wr16(m, a2 + 0x5Au, 0x0042u);                                      /* 0x012D30..0x012D36 move.w #$42, $5a(a2) ; jmp $5c9a.w */
    r->pc = 0x005C9Au; return 0;
L_012D3A:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x012A6Eu; return 0; }      /* 0x012D3A..0x012D3C tst.b (a2) ; bpl.w $12a6e */
    if (play_sound(m, r, 0xB0u, 0x012D4Eu) < 0) return -1;             /* 0x012D40..0x012D4E jsr $7c16.l, sound 0xB0 */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_012D62;                      /* 0x012D52..0x012D56 tst.l $34(a2) ; bne.b $12d62 */
    wr16(m, a2 + 0x5Au, 0x0039u);                                      /* 0x012D58..0x012D5E move.w #$39, $5a(a2) ; jmp $5ca8.w */
    r->pc = 0x005CA8u; return 0;
L_012D62:
    wr16(m, a2 + 0x5Au, 0x0043u);                                      /* 0x012D62..0x012D68 move.w #$43, $5a(a2) ; jmp $5ca8.w */
    r->pc = 0x005CA8u; return 0;
L_012D6C:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x012AD0u; return 0; }      /* 0x012D6C..0x012D6E tst.b (a2) ; bpl.w $12ad0 */
    if (play_sound(m, r, 0xB1u, 0x012D80u) < 0) return -1;             /* 0x012D72..0x012D80 jsr $7c16.l, sound 0xB1 */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_012D94;                      /* 0x012D84..0x012D88 tst.l $34(a2) ; bne.b $12d94 */
    wr16(m, a2 + 0x5Au, 0x003Au);                                      /* 0x012D8A..0x012D90 move.w #$3a, $5a(a2) ; jmp $5cb4.w */
    r->pc = 0x005CB4u; return 0;
L_012D94:
    wr16(m, a2 + 0x5Au, 0x0044u);                                      /* 0x012D94..0x012D9A move.w #$44, $5a(a2) ; jmp $5cb4.w */
    r->pc = 0x005CB4u; return 0;
}
