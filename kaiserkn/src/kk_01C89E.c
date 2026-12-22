/* ROM 0x01C89E: special actions 0x53-0x57 (one entry each: 0x01C89E, 0x01C8A8, 0x01C8B2, 0x01C8BC, 0x01C8C6): leap driven by script events, then on contact the rebound 0x5F, and the fall 0x60 */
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

int Kk_01C89E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01C8A8u: goto L_01C8A8;
    case 0x01C8B2u: goto L_01C8B2;
    case 0x01C8BCu: goto L_01C8BC;
    case 0x01C8C6u: goto L_01C8C6;
    case 0x01C9B0u: goto L_01C9B0;
    case 0x01CA16u: goto L_01CA16;
    case 0x01CA5Eu: goto L_01CA5E;
    default: goto L_01C89E;
    }
L_01C89E:
    wr16(m, a2 + 0x5Au, 0x0053u);                                      /* 0x01C89E move.w #$53, $5a(a2) */
    r->d[6] = 0x0u;                                                    /* 0x01C8A4..0x01C8A6 moveq #$0, d6 ; bra.b $1c8ce */
    goto L_01C8CE;
L_01C8A8:
    wr16(m, a2 + 0x5Au, 0x0054u);                                      /* 0x01C8A8 move.w #$54, $5a(a2) */
    r->d[6] = 0x0u;                                                    /* 0x01C8AE..0x01C8B0 moveq #$0, d6 ; bra.b $1c8ce */
    goto L_01C8CE;
L_01C8B2:
    wr16(m, a2 + 0x5Au, 0x0055u);                                      /* 0x01C8B2 move.w #$55, $5a(a2) */
    r->d[6] = 0x0u;                                                    /* 0x01C8B8..0x01C8BA moveq #$0, d6 ; bra.b $1c8ce */
    goto L_01C8CE;
L_01C8BC:
    wr16(m, a2 + 0x5Au, 0x0056u);                                      /* 0x01C8BC move.w #$56, $5a(a2) */
    r->d[6] = 0x1u;                                                    /* 0x01C8C2..0x01C8C4 moveq #$1, d6 ; bra.b $1c8ce */
    goto L_01C8CE;
L_01C8C6:
    wr16(m, a2 + 0x5Au, 0x0057u);                                      /* 0x01C8C6 move.w #$57, $5a(a2) */
    r->d[6] = 0x1u;                                                    /* 0x01C8CC moveq #$1, d6 */
L_01C8CE:
    push_long(m, r, 0x01C8D2u);                                        /* 0x01C8CE jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    push_long(m, r, 0x01C8D6u);                                        /* 0x01C8D2 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01C8D6 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01C8DA clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x01C8DE clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x01C8E2 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01C8E6 clr.w $62(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x01C8EA clr.w $54(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x01C8EE move.w #$b, $10(a2) */
    wr16(m, a2 + 0x6Au, 0x00CBu);                                      /* 0x01C8F4 move.w #$cb, $6a(a2) */
    r->d[7] = 0x0u;                                                    /* 0x01C8FA moveq #$0, d7 */
L_01C8FC:
    if ((uint16_t)r->d[7] != 0u) goto L_01C93A;                        /* 0x01C8FC..0x01C8FE tst.w d7 ; bne.b $1c93a */
    if (rd8(m, r->a[4] + 0x06u) == 0u) goto L_01C9A8;                  /* 0x01C900..0x01C904 tst.b $6(a4) ; beq.w $1c9a8 */
    wr32(m, a2 + 0x3Cu, 0x70000u);                                     /* 0x01C908 move.l #$70000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFC000u);                                  /* 0x01C910 move.l #$ffffc000, $40(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x22u));                          /* 0x01C918 move.w $22(a2), $1e(a2) */
    wr16(m, a2 + 0xA8u, 0x0030u);                                      /* 0x01C91E move.w #$30, $a8(a2) */
    r->d[7] = 0xFFFFFFFFu;                                             /* 0x01C924 moveq #$ff, d7 */
    if (play_sound(m, r, 0xAEu, 0x01C934u) < 0) return -1;             /* 0x01C926..0x01C934 jsr $7c16.l, sound 0xAE */
    goto L_01C9A8;                                                     /* 0x01C938 bra.b $1c9a8 */
L_01C93A:
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_01C954;                   /* 0x01C93A..0x01C93E cmpi.w #$ffff, d7 ; bne.b $1c954 */
    if (rd8(m, r->a[4] + 0x06u) != 0x02u) goto L_01C9A8;               /* 0x01C940..0x01C946 cmpi.b #$2, $6(a4) ; bne.b $1c9a8 */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x01C948 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x01C94C clr.l $40(a2) */
    r->d[7] = 0xFFFFFFFEu;                                             /* 0x01C950..0x01C952 moveq #$fe, d7 ; bra.b $1c9a8 */
    goto L_01C9A8;
L_01C954:
    if ((uint16_t)r->d[7] != 0xFFFEu) goto L_01C99C;                   /* 0x01C954..0x01C958 cmpi.w #$fffe, d7 ; bne.b $1c99c */
    if (rd8(m, r->a[4] + 0x06u) != 0x03u) goto L_01C9A8;               /* 0x01C95A..0x01C960 cmpi.b #$3, $6(a4) ; bne.b $1c9a8 */
    wr32(m, a2 + 0x34u, 0x60000u);                                     /* 0x01C962 move.l #$60000, $34(a2) */
    wr32(m, a2 + 0x3Cu, 0xFFFD0000u);                                  /* 0x01C96A move.l #$fffd0000, $3c(a2) */
    if ((uint16_t)r->d[6] == 0u) goto L_01C986;                        /* 0x01C972..0x01C974 tst.w d6 ; beq.b $1c986 */
    wr32(m, a2 + 0x34u, 0x80000u);                                     /* 0x01C976 move.l #$80000, $34(a2) */
    wr32(m, a2 + 0x3Cu, 0xFFFC0000u);                                  /* 0x01C97E move.l #$fffc0000, $3c(a2) */
L_01C986:
    wr16(m, a2 + 0x5Cu, 0x0006u);                                      /* 0x01C986 move.w #$6, $5c(a2) */
    r->d[7] = 0xFFFFFFFDu;                                             /* 0x01C98C moveq #$fd, d7 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_01C9A8;             /* 0x01C98E..0x01C994 btst.b #$0, $c(a2) ; beq.b $1c9a8 */
    wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));                     /* 0x01C996..0x01C99A neg.l $34(a2) ; bra.b $1c9a8 */
    goto L_01C9A8;
L_01C99C:
    if (rd16(m, a2 + 0x54u) != 0u) goto L_01C9C0;                      /* 0x01C99C..0x01C9A0 tst.w $54(a2) ; bne.b $1c9c0 */
    if (rd32(m, a2 + 0x08u) == 0u) goto L_01C9B8;                      /* 0x01C9A2..0x01C9A6 tst.l $8(a2) ; beq.b $1c9b8 */
L_01C9A8:
    push_long(m, r, r->d[6]);                                          /* 0x01C9A8 movem.l d6, -(a7) */
    push_long(m, r, 0x01C9B0u);                                        /* 0x01C9AC jsr $66de.w (yields inside) */
    r->pc = 0x0066DEu;
    return 0;
L_01C9B0:
    r->d[6] = rd32(m, r->a[7]);                                        /* 0x01C9B0 movem.l (a7)+, d6 */
    r->a[7] += 4u;
    goto L_01C8FC;                                                     /* 0x01C9B4 bra.w $1c8fc */
L_01C9B8:
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x01C9B8..0x01C9BC clr.w $5c(a2) ; jmp $5a74.w */
    r->pc = 0x005A74u; return 0;
L_01C9C0:
    if ((rd8(m, rd32(m, a2 + 0x6Cu)) & 0x10u) != 0u) goto L_01CA1C;    /* 0x01C9C0..0x01C9CA btst.b #$4, ([$6c, a2]) ; bne.b $1ca1c */
    wr16(m, a2 + 0x5Au, 0x005Fu);                                      /* 0x01C9CC move.w #$5f, $5a(a2) */
    push_long(m, r, 0x01C9D6u);                                        /* 0x01C9D2 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    if (play_sound(m, r, 0x70u, 0x01C9E4u) < 0) return -1;             /* 0x01C9D6..0x01C9E4 jsr $7c16.l, sound 0x70 */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01C9E8 clr.l $34(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x01C9EC clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x01C9F0 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01C9F4 clr.w $62(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x01C9F8 clr.w $54(a2) */
L_01C9FC:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_01CA18;                      /* 0x01C9FC..0x01CA00 tst.w $5e(a2) ; bne.b $1ca18 */
    wr16(m, a2 + 0x6Au, 0x00CBu);                                      /* 0x01CA02 move.w #$cb, $6a(a2) */
    r->d[0] = 0x0u;                                                    /* 0x01CA08 moveq #$0, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[4] + 0x06u);       /* 0x01CA0A move.b $6(a4), d0 */
    wr16(m, a2 + 0x6Au, (uint16_t)(rd16(m, a2 + 0x6Au) + (uint16_t)r->d[0])); /* 0x01CA0E add.w d0, $6a(a2) */
    push_long(m, r, 0x01CA16u);                                        /* 0x01CA12 jsr $66de.w (yields inside) */
    r->pc = 0x0066DEu;
    return 0;
L_01CA16:
    goto L_01C9FC;                                                     /* 0x01CA16 bra.b $1c9fc */
L_01CA18:
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x01CA18 clr.w $5e(a2) */
L_01CA1C:
    wr16(m, a2 + 0x5Au, 0x0060u);                                      /* 0x01CA1C move.w #$60, $5a(a2) */
    push_long(m, r, 0x01CA26u);                                        /* 0x01CA22 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr32(m, a2 + 0x34u, 0xFFFE0000u);                                  /* 0x01CA26 move.l #$fffe0000, $34(a2) */
    wr32(m, a2 + 0x3Cu, 0x50000u);                                     /* 0x01CA2E move.l #$50000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFC000u);                                  /* 0x01CA36 move.l #$ffffc000, $40(a2) */
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x01CA3E clr.w $5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01CA42 clr.w $62(a2) */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_01CA5A;             /* 0x01CA46..0x01CA4C btst.b #$0, $c(a2) ; beq.b $1ca5a */
    wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));                     /* 0x01CA4E..0x01CA52 neg.l $34(a2) ; bra.b $1ca5a */
    goto L_01CA5A;
L_01CA54:
    if (rd32(m, a2 + 0x08u) == 0u) goto L_01CA60;                      /* 0x01CA54..0x01CA58 tst.l $8(a2) ; beq.b $1ca60 */
L_01CA5A:
    push_long(m, r, 0x01CA5Eu);                                        /* 0x01CA5A jsr $66de.w (yields inside) */
    r->pc = 0x0066DEu;
    return 0;
L_01CA5E:
    goto L_01CA54;                                                     /* 0x01CA5E bra.b $1ca54 */
L_01CA60:
    r->pc = 0x005A74u; return 0;                                       /* 0x01CA60 jmp $5a74.w */
}
