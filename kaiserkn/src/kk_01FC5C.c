/* ROM 0x01FC5C, 0x01FCA6, 0x01FCAA, 0x01FD4A: moves 43, 44, 45 of the fighter move table 0x01F236. */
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

int Kk_01FC5C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01FCA6u: goto L_01FCA6;
    case 0x01FCAAu: goto L_01FCAA;
    case 0x01FD4Au: goto L_01FD4A;
    case 0x01FC9Cu: goto L_01FC9C;
    case 0x01FD40u: goto L_01FD40;
    default: goto L_01FC5C;
    }
L_01FC5C:
    wr16(m, a2 + 0x5Au, 0x0014u);                                      /* 0x01FC5C move.w #$14, $5a(a2) */
    push_long(m, r, 0x01FC66u);                                        /* 0x01FC62 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01FC66 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01FC6A clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x01FC6E clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x01FC72 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01FC76 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x01FC7A move.w #$b, $10(a2) */
L_01FC80:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_01FC9E;                      /* 0x01FC80..0x01FC84 tst.w $5e(a2) ; bne.b $1fc9e */
    if (rd8(m, r->a[4] + 0x06u) == 0u) goto L_01FC98;                  /* 0x01FC86..0x01FC8A tst.b $6(a4) ; beq.b $1fc98 */
    push_long(m, r, a2);                                               /* 0x01FC8C move.l a2, -(a7) */
    push_word(m, r, 0x002Cu);                                          /* 0x01FC8E move.w #$2c, -(a7) */
    push_long(m, r, 0x01FC96u);                                        /* 0x01FC92 jsr $c3e.w */
    if (Kk_000C3E(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x01FC96 addq.l #$6, a7 */
L_01FC98:
    push_long(m, r, 0x01FC9Cu);                                        /* 0x01FC98 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01FC9C:
    goto L_01FC80;                                                     /* 0x01FC9C bra.b $1fc80 */
L_01FC9E:
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x01FC9E..0x01FCA2 clr.w $5e(a2) ; bra.w $1f228 */
    r->pc = 0x01F228u; return 0;
L_01FCA6:
    r->pc = 0x00609Cu; return 0;                                       /* 0x01FCA6 jmp $609c.w */
L_01FCAA:
    wr16(m, a2 + 0x5Au, 0x0048u);                                      /* 0x01FCAA move.w #$48, $5a(a2) */
    push_long(m, r, 0x01FCB4u);                                        /* 0x01FCB0 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFBu));         /* 0x01FCB4 bclr.b #$2, $3(a2) */
    wr16(m, a2 + 0x08u, 0x0058u);                                      /* 0x01FCBA move.w #$58, $8(a2) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01FCC0 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01FCC4 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x01FCC8 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x01FCCC clr.l $40(a2) */
    wr16(m, a2 + 0x5Cu, 0x0006u);                                      /* 0x01FCD0 move.w #$6, $5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01FCD6 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x01FCDA move.w #$b, $10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x01FCE0 clr.w $54(a2) */
L_01FCE4:
    if (rd16(m, a2 + 0x54u) != 0u) goto L_01FD42;                      /* 0x01FCE4..0x01FCE8 tst.w $54(a2) ; bne.b $1fd42 */
    if (rd32(m, a2 + 0x08u) == 0u) goto L_01FD46;                      /* 0x01FCEA..0x01FCEE tst.l $8(a2) ; beq.b $1fd46 */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01FD3C;                      /* 0x01FCF0..0x01FCF4 tst.l $34(a2) ; bne.b $1fd3c */
    if (rd8(m, r->a[4] + 0x06u) == 0u) goto L_01FD3C;                  /* 0x01FCF6..0x01FCFA tst.b $6(a4) ; beq.b $1fd3c */
    wr32(m, a2 + 0x34u, 0x80000u);                                     /* 0x01FCFC move.l #$80000, $34(a2) */
    wr32(m, a2 + 0x3Cu, 0xFFFA0000u);                                  /* 0x01FD04 move.l #$fffa0000, $3c(a2) */
    if (play_sound(m, r, 0x7Eu, 0x01FD1Au) < 0) return -1;             /* 0x01FD0C..0x01FD1A jsr $7c16.l, sound 0x7E */
    if (play_sound(m, r, 0xAEu, 0x01FD2Cu) < 0) return -1;             /* 0x01FD1E..0x01FD2C jsr $7c16.l, sound 0xAE */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_01FD3C;             /* 0x01FD30..0x01FD36 btst.b #$0, $c(a2) ; beq.b $1fd3c */
    wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));                     /* 0x01FD38 neg.l $34(a2) */
L_01FD3C:
    push_long(m, r, 0x01FD40u);                                        /* 0x01FD3C jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01FD40:
    goto L_01FCE4;                                                     /* 0x01FD40 bra.b $1fce4 */
L_01FD42:
    r->pc = 0x005D4Au; return 0;                                       /* 0x01FD42 jmp $5d4a.w */
L_01FD46:
    r->pc = 0x005A74u; return 0;                                       /* 0x01FD46 jmp $5a74.w */
L_01FD4A:
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xF7u));         /* 0x01FD4A bclr.b #$3, $3(a2) */
    wr16(m, r->a[3] + 0x0Cu, rd16(m, a2 + 0x0Cu));                     /* 0x01FD50 move.w $c(a2), $c(a3) */
    wr16(m, a2 + 0x0Cu, (uint16_t)(rd16(m, a2 + 0x0Cu) ^ 0x0100u));    /* 0x01FD56 eori.w #$100, $c(a2) */
    wr16(m, r->a[3] + 0x1Au, 0x0023u);                                 /* 0x01FD5C move.w #$23, $1a(a3) */
    wr16(m, a2 + 0x5Au, 0x0049u);                                      /* 0x01FD62 move.w #$49, $5a(a2) */
    wr16(m, r->a[3] + 0x5Au, 0u);                                      /* 0x01FD68 clr.w $5a(a3) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x01FD6C move.w #$b, $10(a2) */
    wr16(m, r->a[3] + 0x10u, 0x000Au);                                 /* 0x01FD72 move.w #$a, $10(a3) */
    wr16(m, a2 + 0xB0u, 0u);                                           /* 0x01FD78 clr.w $b0(a2) */
    wr16(m, a2 + 0xB2u, 0u);                                           /* 0x01FD7C clr.w $b2(a2) */
    wr32(m, a2 + 0xB8u, 0x1FD8Cu);                                     /* 0x01FD80..0x01FD88 move.l #$1fd8c, $b8(a2) ; jmp $5d7a.w */
    r->pc = 0x005D7Au; return 0;
}
