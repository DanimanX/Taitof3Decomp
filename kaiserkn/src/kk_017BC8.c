/* ROM 0x017BC8: fighter move code reached through the jump table at 0x016B4C: one entry per handler: 0x017BC8
 * (animation 0x50), 0x017BDC (animation 0x51), 0x017BF0 (animation 0x52), 0x017C04 (animation 0x53), 0x017C18
 * (animation 0x54/0x55, sound 0x59/0xAE/0xAD). */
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

int Kk_017BC8(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x017BDCu: goto L_017BDC;
    case 0x017BF0u: goto L_017BF0;
    case 0x017C04u: goto L_017C04;
    case 0x017C18u: goto L_017C18;
    case 0x017C8Cu: goto L_017C8C;
    case 0x017D0Cu: goto L_017D0C;
    default: goto L_017BC8;
    }
L_017BC8:
    wr16(m, a2 + 0x5Au, 0x0050u);                                      /* 0x017BC8 move.w #$50, $5a(a2) */
    r->d[6] = 0x30000u;                                                /* 0x017BCE move.l #$30000, d6 */
    r->d[7] = 0x50000u;                                                /* 0x017BD4..0x017BDA move.l #$50000, d7 ; bra.b $17c2a */
    goto L_017C2A;
L_017BDC:
    wr16(m, a2 + 0x5Au, 0x0051u);                                      /* 0x017BDC move.w #$51, $5a(a2) */
    r->d[6] = 0x40000u;                                                /* 0x017BE2 move.l #$40000, d6 */
    r->d[7] = 0x50000u;                                                /* 0x017BE8..0x017BEE move.l #$50000, d7 ; bra.b $17c2a */
    goto L_017C2A;
L_017BF0:
    wr16(m, a2 + 0x5Au, 0x0052u);                                      /* 0x017BF0 move.w #$52, $5a(a2) */
    r->d[6] = 0x50000u;                                                /* 0x017BF6 move.l #$50000, d6 */
    r->d[7] = 0x50000u;                                                /* 0x017BFC..0x017C02 move.l #$50000, d7 ; bra.b $17c2a */
    goto L_017C2A;
L_017C04:
    wr16(m, a2 + 0x5Au, 0x0053u);                                      /* 0x017C04 move.w #$53, $5a(a2) */
    r->d[6] = 0x40000u;                                                /* 0x017C0A move.l #$40000, d6 */
    r->d[7] = 0x60000u;                                                /* 0x017C10..0x017C16 move.l #$60000, d7 ; bra.b $17c2a */
    goto L_017C2A;
L_017C18:
    wr16(m, a2 + 0x5Au, 0x0054u);                                      /* 0x017C18 move.w #$54, $5a(a2) */
    r->d[6] = 0x50000u;                                                /* 0x017C1E move.l #$50000, d6 */
    r->d[7] = 0x60000u;                                                /* 0x017C24 move.l #$60000, d7 */
L_017C2A:
    push_long(m, r, 0x017C2Eu);                                        /* 0x017C2A jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    if (play_sound(m, r, 0x59u, 0x017C3Cu) < 0) return -1;             /* 0x017C2E..0x017C3C jsr $7c16.l, sound 0x59 */
    if (play_sound(m, r, 0xAEu, 0x017C4Eu) < 0) return -1;             /* 0x017C40..0x017C4E jsr $7c16.l, sound 0xAE */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x017C52 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x017C56 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x017C5A clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x017C5E clr.l $40(a2) */
    wr16(m, a2 + 0x5Cu, 0x0008u);                                      /* 0x017C62 move.w #$8, $5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x017C68 clr.w $62(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                           /* 0x017C6C clr.w $9a(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x017C70 move.w #$b, $10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x017C76 clr.w $54(a2) */
    push_long(m, r, 0x017C7Eu);                                        /* 0x017C7A jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
L_017C7E:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_017C92;                      /* 0x017C7E..0x017C82 tst.w $5e(a2) ; bne.b $17c92 */
    push_long(m, r, r->a[1]);                                          /* 0x017C84 movem.l d6/a1, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, 0x017C8Cu);                                        /* 0x017C88 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_017C8C:
    r->d[6] = rd32(m, r->a[7]);                                        /* 0x017C8C movem.l (a7)+, d6/a1 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    goto L_017C7E;                                                     /* 0x017C90 bra.b $17c7e */
L_017C92:
    wr16(m, a2 + 0x5Au, 0x0055u);                                      /* 0x017C92 move.w #$55, $5a(a2) */
    push_long(m, r, 0x017C9Cu);                                        /* 0x017C98 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    if (play_sound(m, r, 0xADu, 0x017CAAu) < 0) return -1;             /* 0x017C9C..0x017CAA jsr $7c16.l, sound 0xAD */
    wr16(m, a2 + 0x08u, (uint16_t)(rd16(m, a2 + 0x08u) + 0x0001u));    /* 0x017CAE addq.w #$1, $8(a2) */
    wr32(m, a2 + 0x34u, r->d[6]);                                      /* 0x017CB2 move.l d6, $34(a2) */
    wr32(m, a2 + 0x3Cu, r->d[7]);                                      /* 0x017CB6 move.l d7, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFC000u);                                  /* 0x017CBA move.l #$ffffc000, $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x017CC2 clr.w $62(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x017CC6 clr.w $54(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x017CCA clr.w $5e(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x22u));                          /* 0x017CCE move.w $22(a2), $1e(a2) */
    wr16(m, a2 + 0xA8u, 0x0030u);                                      /* 0x017CD4 move.w #$30, $a8(a2) */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_017CE6;             /* 0x017CDA..0x017CE0 btst.b #$0, $c(a2) ; beq.b $17ce6 */
    wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));                     /* 0x017CE2 neg.l $34(a2) */
L_017CE6:
    if (rd32(m, a2 + 0x08u) == 0u) goto L_017D0E;                      /* 0x017CE6..0x017CEA tst.l $8(a2) ; beq.b $17d0e */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x62u));                  /* 0x017CEC move.w $62(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x000Fu)); /* 0x017CF0 andi.w #$f, d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_017D08;                        /* 0x017CF4 bne.b $17d08 */
    if (play_sound(m, r, 0xADu, 0x017D04u) < 0) return -1;             /* 0x017CF6..0x017D04 jsr $7c16.l, sound 0xAD */
L_017D08:
    push_long(m, r, 0x017D0Cu);                                        /* 0x017D08 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_017D0C:
    goto L_017CE6;                                                     /* 0x017D0C bra.b $17ce6 */
L_017D0E:
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x017D0E clr.w $5c(a2) */
    wr16(m, a2 + 0x1Cu, rd16(m, a2 + 0xBCu));                          /* 0x017D12..0x017D18 move.w $bc(a2), $1c(a2) ; jmp $5a74.w */
    r->pc = 0x005A74u; return 0;
}
