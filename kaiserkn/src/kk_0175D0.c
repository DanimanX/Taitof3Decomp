/* ROM 0x0175D0: fighter move code reached through the jump table at 0x016B4C: one entry per handler: 0x0175D0
 * (animation 0x38/0x42, sound 0xAB), 0x017602 (animation 0x39/0x43, sound 0xAC), 0x017676 (animation 0x3A/0x44, sound
 * 0xAD), 0x0176EA (animation 0x3B/0x45, sound 0xAE/0x5B), 0x01772E (animation 0x3C/0x46, sound 0xAE/0x59). */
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

int Kk_0175D0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x017602u: goto L_017602;
    case 0x017676u: goto L_017676;
    case 0x0176EAu: goto L_0176EA;
    case 0x01772Eu: goto L_01772E;
    default: goto L_0175D0;
    }
L_0175D0:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x0171AAu; return 0; }      /* 0x0175D0..0x0175D2 tst.b (a2) ; bpl.w $171aa */
    if (play_sound(m, r, 0xABu, 0x0175E4u) < 0) return -1;             /* 0x0175D6..0x0175E4 jsr $7c16.l, sound 0xAB */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_0175F8;                      /* 0x0175E8..0x0175EC tst.l $34(a2) ; bne.b $175f8 */
    wr16(m, a2 + 0x5Au, 0x0038u);                                      /* 0x0175EE..0x0175F4 move.w #$38, $5a(a2) ; jmp $5c9a.w */
    r->pc = 0x005C9Au; return 0;
L_0175F8:
    wr16(m, a2 + 0x5Au, 0x0042u);                                      /* 0x0175F8..0x0175FE move.w #$42, $5a(a2) ; jmp $5c9a.w */
    r->pc = 0x005C9Au; return 0;
L_017602:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x0171F4u; return 0; }      /* 0x017602..0x017604 tst.b (a2) ; bpl.w $171f4 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0x67u);            /* 0x017608 move.b $67(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)~(uint8_t)r->d[0];    /* 0x01760C not.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & 0x0Fu); /* 0x01760E andi.b #$f, d0 */
    if ((uint8_t)r->d[0] == 0u) goto L_01764A;                         /* 0x017612 beq.b $1764a */
    if ((uint8_t)r->d[0] == 0x01u) goto L_01764A;                      /* 0x017614..0x017618 cmpi.b #$1, d0 ; beq.b $1764a */
    push_long(m, r, 0x01761Eu);                                        /* 0x01761A jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] > 0x48) goto L_01764A;              /* 0x01761E..0x017622 cmpi.w #$48, d0 ; bgt.b $1764a */
    r->d[0] = set_word(r->d[0], rd16(m, rd32(m, a2 + 0x6Cu) + 0x08u)); /* 0x017624 move.w ([$6c, a2], $8), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a2 + 0x08u))); /* 0x01762C sub.w $8(a2), d0 */
    if ((int16_t)(uint16_t)r->d[0] < -0x20) goto L_01764A;             /* 0x017630..0x017634 cmpi.w #$ffe0, d0 ; blt.b $1764a */
    if ((int16_t)(uint16_t)r->d[0] > 0x20) goto L_01764A;              /* 0x017636..0x01763A cmpi.w #$20, d0 ; bgt.b $1764a */
    r->d[0] = 0x14u;                                                   /* 0x01763C moveq #$14, d0 */
    r->d[1] = 0x2u;                                                    /* 0x01763E moveq #$2, d1 */
    push_long(m, r, 0x017644u);                                        /* 0x017640 jsr $7b0c.w */
    if (Kk_007B0C(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] >= 0) { r->pc = 0x017FC0u; return 0; } /* 0x017644..0x017646 tst.w d0 ; bpl.w $17fc0 */
L_01764A:
    if (play_sound(m, r, 0xACu, 0x017658u) < 0) return -1;             /* 0x01764A..0x017658 jsr $7c16.l, sound 0xAC */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01766C;                      /* 0x01765C..0x017660 tst.l $34(a2) ; bne.b $1766c */
    wr16(m, a2 + 0x5Au, 0x0039u);                                      /* 0x017662..0x017668 move.w #$39, $5a(a2) ; jmp $5ca8.w */
    r->pc = 0x005CA8u; return 0;
L_01766C:
    wr16(m, a2 + 0x5Au, 0x0043u);                                      /* 0x01766C..0x017672 move.w #$43, $5a(a2) ; jmp $5ca8.w */
    r->pc = 0x005CA8u; return 0;
L_017676:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x017256u; return 0; }      /* 0x017676..0x017678 tst.b (a2) ; bpl.w $17256 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0x67u);            /* 0x01767C move.b $67(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)~(uint8_t)r->d[0];    /* 0x017680 not.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & 0x0Fu); /* 0x017682 andi.b #$f, d0 */
    if ((uint8_t)r->d[0] == 0u) goto L_0176BE;                         /* 0x017686 beq.b $176be */
    if ((uint8_t)r->d[0] == 0x01u) goto L_0176BE;                      /* 0x017688..0x01768C cmpi.b #$1, d0 ; beq.b $176be */
    push_long(m, r, 0x017692u);                                        /* 0x01768E jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] > 0x48) goto L_0176BE;              /* 0x017692..0x017696 cmpi.w #$48, d0 ; bgt.b $176be */
    r->d[0] = set_word(r->d[0], rd16(m, rd32(m, a2 + 0x6Cu) + 0x08u)); /* 0x017698 move.w ([$6c, a2], $8), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a2 + 0x08u))); /* 0x0176A0 sub.w $8(a2), d0 */
    if ((int16_t)(uint16_t)r->d[0] < -0x20) goto L_0176BE;             /* 0x0176A4..0x0176A8 cmpi.w #$ffe0, d0 ; blt.b $176be */
    if ((int16_t)(uint16_t)r->d[0] > 0x20) goto L_0176BE;              /* 0x0176AA..0x0176AE cmpi.w #$20, d0 ; bgt.b $176be */
    r->d[0] = 0x14u;                                                   /* 0x0176B0 moveq #$14, d0 */
    r->d[1] = 0x2u;                                                    /* 0x0176B2 moveq #$2, d1 */
    push_long(m, r, 0x0176B8u);                                        /* 0x0176B4 jsr $7b0c.w */
    if (Kk_007B0C(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] >= 0) { r->pc = 0x017FC0u; return 0; } /* 0x0176B8..0x0176BA tst.w d0 ; bpl.w $17fc0 */
L_0176BE:
    if (play_sound(m, r, 0xADu, 0x0176CCu) < 0) return -1;             /* 0x0176BE..0x0176CC jsr $7c16.l, sound 0xAD */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_0176E0;                      /* 0x0176D0..0x0176D4 tst.l $34(a2) ; bne.b $176e0 */
    wr16(m, a2 + 0x5Au, 0x003Au);                                      /* 0x0176D6..0x0176DC move.w #$3a, $5a(a2) ; jmp $5cb4.w */
    r->pc = 0x005CB4u; return 0;
L_0176E0:
    wr16(m, a2 + 0x5Au, 0x0044u);                                      /* 0x0176E0..0x0176E6 move.w #$44, $5a(a2) ; jmp $5cb4.w */
    r->pc = 0x005CB4u; return 0;
L_0176EA:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x0172B8u; return 0; }      /* 0x0176EA..0x0176EC tst.b (a2) ; bpl.w $172b8 */
    if (play_sound(m, r, 0xAEu, 0x0176FEu) < 0) return -1;             /* 0x0176F0..0x0176FE jsr $7c16.l, sound 0xAE */
    if (play_sound(m, r, 0x5Bu, 0x017710u) < 0) return -1;             /* 0x017702..0x017710 jsr $7c16.l, sound 0x5B */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_017724;                      /* 0x017714..0x017718 tst.l $34(a2) ; bne.b $17724 */
    wr16(m, a2 + 0x5Au, 0x003Bu);                                      /* 0x01771A..0x017720 move.w #$3b, $5a(a2) ; jmp $5cc0.w */
    r->pc = 0x005CC0u; return 0;
L_017724:
    wr16(m, a2 + 0x5Au, 0x0045u);                                      /* 0x017724..0x01772A move.w #$45, $5a(a2) ; jmp $5cc0.w */
    r->pc = 0x005CC0u; return 0;
L_01772E:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x017314u; return 0; }      /* 0x01772E..0x017730 tst.b (a2) ; bpl.w $17314 */
    if ((int32_t)rd32(m, a2 + 0x08u) < 0x4C0000) goto L_017762;        /* 0x017734..0x01773C cmpi.l #$4c0000, $8(a2) ; blt.b $17762 */
    if ((rd8(m, a2 + 0x03u) & 0x02u) != 0u) goto L_017762;             /* 0x01773E..0x017744 btst.b #$1, $3(a2) ; bne.b $17762 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0x69u);            /* 0x017746 move.b $69(a2), d0 */
    if ((r->d[0] & 0x01u) != 0u) goto L_017762;                        /* 0x01774A..0x01774E btst.b #$0, d0 ; bne.b $17762 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0x67u);            /* 0x017750 move.b $67(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)~(uint8_t)r->d[0];    /* 0x017754 not.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & 0x0Fu); /* 0x017756 andi.b #$f, d0 */
    if ((r->d[0] & 0x02u) != 0u) { r->pc = 0x017868u; return 0; }      /* 0x01775A..0x01775E btst.b #$1, d0 ; bne.w $17868 */
L_017762:
    if (play_sound(m, r, 0xAEu, 0x017770u) < 0) return -1;             /* 0x017762..0x017770 jsr $7c16.l, sound 0xAE */
    if (play_sound(m, r, 0x59u, 0x017782u) < 0) return -1;             /* 0x017774..0x017782 jsr $7c16.l, sound 0x59 */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_017796;                      /* 0x017786..0x01778A tst.l $34(a2) ; bne.b $17796 */
    wr16(m, a2 + 0x5Au, 0x003Cu);                                      /* 0x01778C..0x017792 move.w #$3c, $5a(a2) ; jmp $5ccc.w */
    r->pc = 0x005CCCu; return 0;
L_017796:
    wr16(m, a2 + 0x5Au, 0x0046u);                                      /* 0x017796..0x01779C move.w #$46, $5a(a2) ; jmp $5ccc.w */
    r->pc = 0x005CCCu; return 0;
}
