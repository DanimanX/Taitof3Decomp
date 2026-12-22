/* ROM 0x018702: fighter code, one entry per move (A2+0x58 = move number, reached with jmp through a word table); table
 * 0x0183E2: 0x018702 (move B), 0x01876A (move C), 0x01879C (move D), 0x0187CE (move E), 0x018800 (move F), 0x018856 (move 10). */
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

int Kk_018702(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01876Au: goto L_01876A;
    case 0x01879Cu: goto L_01879C;
    case 0x0187CEu: goto L_0187CE;
    case 0x018800u: goto L_018800;
    case 0x018856u: goto L_018856;
    default: goto L_018702;
    }
L_018702:
    if ((rd8(m, a2) & 0x80u) != 0u) { r->pc = 0x0189F4u; return 0; }   /* 0x018702..0x018708 btst.b #$7, $0(a2) ; bne.w $189f4 */
    push_long(m, r, 0x018710u);                                        /* 0x01870C jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_018722;             /* 0x018710..0x018716 btst.b #$5, $1(a2) ; beq.b $18722 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x018718..0x01871E bclr.b #$5, $1(a2) ; bra.w $183d4 */
    r->pc = 0x0183D4u; return 0;
L_018722:
    if (play_sound(m, r, 0xAEu, 0x018730u) < 0) return -1;             /* 0x018722..0x018730 jsr $7c16.l, sound 0xAE */
    if (play_sound(m, r, 0x50u, 0x018742u) < 0) return -1;             /* 0x018734..0x018742 jsr $7c16.l, sound 0x50 */
    push_long(m, r, 0x01874Au);                                        /* 0x018746 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x01874Eu);                                        /* 0x01874A jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x5C) goto L_018760;             /* 0x01874E..0x018752 cmpi.w #$5c, d0 ; ble.b $18760 */
    wr16(m, a2 + 0x5Au, 0x0023u);                                      /* 0x018754..0x01875A move.w #$23, $5a(a2) ; jmp $188ac.l */
    goto L_0188AC;
L_018760:
    wr16(m, a2 + 0x5Au, 0x0019u);                                      /* 0x018760..0x018766 move.w #$19, $5a(a2) ; jmp $5b7a.w */
    r->pc = 0x005B7Au; return 0;
L_01876A:
    push_long(m, r, 0x01876Eu);                                        /* 0x01876A jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_018780;             /* 0x01876E..0x018774 btst.b #$5, $1(a2) ; beq.b $18780 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x018776..0x01877C bclr.b #$5, $1(a2) ; bra.w $183d4 */
    r->pc = 0x0183D4u; return 0;
L_018780:
    if (play_sound(m, r, 0xACu, 0x01878Eu) < 0) return -1;             /* 0x018780..0x01878E jsr $7c16.l, sound 0xAC */
    wr16(m, a2 + 0x5Au, 0x0029u);                                      /* 0x018792..0x018798 move.w #$29, $5a(a2) ; jmp $5bf0.w */
    r->pc = 0x005BF0u; return 0;
L_01879C:
    push_long(m, r, 0x0187A0u);                                        /* 0x01879C jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_0187B2;             /* 0x0187A0..0x0187A6 btst.b #$5, $1(a2) ; beq.b $187b2 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x0187A8..0x0187AE bclr.b #$5, $1(a2) ; bra.w $183d4 */
    r->pc = 0x0183D4u; return 0;
L_0187B2:
    if (play_sound(m, r, 0xACu, 0x0187C0u) < 0) return -1;             /* 0x0187B2..0x0187C0 jsr $7c16.l, sound 0xAC */
    wr16(m, a2 + 0x5Au, 0x002Au);                                      /* 0x0187C4..0x0187CA move.w #$2a, $5a(a2) ; jmp $5b6e.w */
    r->pc = 0x005B6Eu; return 0;
L_0187CE:
    push_long(m, r, 0x0187D2u);                                        /* 0x0187CE jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_0187E4;             /* 0x0187D2..0x0187D8 btst.b #$5, $1(a2) ; beq.b $187e4 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x0187DA..0x0187E0 bclr.b #$5, $1(a2) ; bra.w $183d4 */
    r->pc = 0x0183D4u; return 0;
L_0187E4:
    if (play_sound(m, r, 0xADu, 0x0187F2u) < 0) return -1;             /* 0x0187E4..0x0187F2 jsr $7c16.l, sound 0xAD */
    wr16(m, a2 + 0x5Au, 0x002Bu);                                      /* 0x0187F6..0x0187FC move.w #$2b, $5a(a2) ; jmp $5b72.w */
    r->pc = 0x005B72u; return 0;
L_018800:
    push_long(m, r, 0x018804u);                                        /* 0x018800 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_018816;             /* 0x018804..0x01880A btst.b #$5, $1(a2) ; beq.b $18816 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01880C..0x018812 bclr.b #$5, $1(a2) ; bra.w $183d4 */
    r->pc = 0x0183D4u; return 0;
L_018816:
    if (play_sound(m, r, 0xAEu, 0x018824u) < 0) return -1;             /* 0x018816..0x018824 jsr $7c16.l, sound 0xAE */
    if (play_sound(m, r, 0x50u, 0x018836u) < 0) return -1;             /* 0x018828..0x018836 jsr $7c16.l, sound 0x50 */
    wr16(m, a2 + 0x5Au, 0x002Cu);                                      /* 0x01883A move.w #$2c, $5a(a2) */
    wr16(m, a2 + 0x5Cu, 0x000Du);                                      /* 0x018840 move.w #$d, $5c(a2) */
    r->d[6] = 0x40000u;                                                /* 0x018846 move.l #$40000, d6 */
    r->d[7] = 0xFFFFC000u;                                             /* 0x01884C..0x018852 move.l #$ffffc000, d7 ; bra.w $18cbc */
    r->pc = 0x018CBCu; return 0;
L_018856:
    push_long(m, r, 0x01885Au);                                        /* 0x018856 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01886C;             /* 0x01885A..0x018860 btst.b #$5, $1(a2) ; beq.b $1886c */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x018862..0x018868 bclr.b #$5, $1(a2) ; bra.w $183d4 */
    r->pc = 0x0183D4u; return 0;
L_01886C:
    if (play_sound(m, r, 0xAEu, 0x01887Au) < 0) return -1;             /* 0x01886C..0x01887A jsr $7c16.l, sound 0xAE */
    if (play_sound(m, r, 0x50u, 0x01888Cu) < 0) return -1;             /* 0x01887E..0x01888C jsr $7c16.l, sound 0x50 */
    wr16(m, a2 + 0x5Au, 0x002Du);                                      /* 0x018890 move.w #$2d, $5a(a2) */
    wr16(m, a2 + 0x5Cu, 0x000Du);                                      /* 0x018896 move.w #$d, $5c(a2) */
    r->d[6] = 0x50000u;                                                /* 0x01889C move.l #$50000, d6 */
    r->d[7] = 0xFFFFC000u;                                             /* 0x0188A2..0x0188A8 move.l #$ffffc000, d7 ; bra.w $18cbc */
    r->pc = 0x018CBCu; return 0;
L_0188AC:
    push_long(m, r, 0x0188B0u);                                        /* 0x0188AC jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    push_long(m, r, 0x0188B4u);                                        /* 0x0188B0 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x0188B4 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x0188B8 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x0188BC clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x0188C0 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x0188C4 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x0188C8 move.w #$b, $10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x0188CE clr.w $54(a2) */
    r->pc = 0x0188D2u; return 0;
}
