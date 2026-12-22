/* ROM 0x01D606, 0x01D60A: moves 43, 44 of the fighter move table 0x01CC20. */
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

int Kk_01D606(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01D60Au: goto L_01D60A;
    case 0x01D6D6u: goto L_01D6D6;
    default: goto L_01D606;
    }
L_01D606:
    r->pc = 0x00609Cu; return 0;                                       /* 0x01D606 jmp $609c.w */
L_01D60A:
    wr16(m, a2 + 0x5Au, 0x0048u);                                      /* 0x01D60A move.w #$48, $5a(a2) */
    push_long(m, r, 0x01D614u);                                        /* 0x01D610 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFBu));         /* 0x01D614 bclr.b #$2, $3(a2) */
    wr16(m, a2 + 0x08u, 0x0058u);                                      /* 0x01D61A move.w #$58, $8(a2) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01D620 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01D624 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x01D628 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x01D62C clr.l $40(a2) */
    wr16(m, a2 + 0x5Cu, 0x0006u);                                      /* 0x01D630 move.w #$6, $5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01D636 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x01D63A move.w #$b, $10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x01D640 clr.w $54(a2) */
    r->a[1] = 0x01D6EEu;                                               /* 0x01D644 lea.l $1d6ee(pc), a1 */
L_01D648:
    if (rd16(m, a2 + 0x54u) != 0u) goto L_01D6E6;                      /* 0x01D648..0x01D64C tst.w $54(a2) ; bne.w $1d6e6 */
    if ((int32_t)rd32(m, a2 + 0x08u) <= 0) goto L_01D6DE;              /* 0x01D650..0x01D654 tst.l $8(a2) ; ble.w $1d6de */
    if (rd16(m, a2 + 0x3Cu) != 0u) goto L_01D6CE;                      /* 0x01D658..0x01D65C tst.w $3c(a2) ; bne.b $1d6ce */
    if (rd8(m, r->a[4] + 0x06u) == 0u) goto L_01D6B2;                  /* 0x01D65E..0x01D662 tst.b $6(a4) ; beq.b $1d6b2 */
    if (play_sound(m, r, 0x73u, 0x01D672u) < 0) return -1;             /* 0x01D664..0x01D672 jsr $7c16.l, sound 0x73 */
    if (play_sound(m, r, 0xAEu, 0x01D684u) < 0) return -1;             /* 0x01D676..0x01D684 jsr $7c16.l, sound 0xAE */
    wr32(m, a2 + 0x08u, 0x600000u);                                    /* 0x01D688 move.l #$600000, $8(a2) */
    wr32(m, a2 + 0x3Cu, 0xFFFB0000u);                                  /* 0x01D690 move.l #$fffb0000, $3c(a2) */
    wr32(m, a2 + 0x34u, 0xFFFC0000u);                                  /* 0x01D698 move.l #$fffc0000, $34(a2) */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_01D6CE;             /* 0x01D6A0..0x01D6A6 btst.b #$0, $c(a2) ; bne.b $1d6ce */
    wr32(m, a2 + 0x34u, 0x40000u);                                     /* 0x01D6A8..0x01D6B0 move.l #$40000, $34(a2) ; bra.b $1d6ce */
    goto L_01D6CE;
L_01D6B2:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4]));                     /* 0x01D6B2 move.w $0(a4), d0 */
    if ((uint16_t)r->d[0] != rd16(m, a2 + 0x62u)) goto L_01D6CE;       /* 0x01D6B6..0x01D6BA cmp.w $62(a2), d0 ; bne.b $1d6ce */
    r->a[1] += 0x0002u;                                                /* 0x01D6BC addq.w #$2, a1 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1]));                     /* 0x01D6BE move.w (a1), d0 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_01D6CA;             /* 0x01D6C0..0x01D6C6 btst.b #$0, $c(a2) ; bne.b $1d6ca */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));   /* 0x01D6C8 neg.w d0 */
L_01D6CA:
    wr16(m, a2 + 0x04u, (uint16_t)(rd16(m, a2 + 0x04u) + (uint16_t)r->d[0])); /* 0x01D6CA add.w d0, $4(a2) */
L_01D6CE:
    push_long(m, r, r->a[1]);                                          /* 0x01D6CE movem.l a1, -(a7) */
    push_long(m, r, 0x01D6D6u);                                        /* 0x01D6D2 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01D6D6:
    r->a[1] = rd32(m, r->a[7]);                                        /* 0x01D6D6 movem.l (a7)+, a1 */
    r->a[7] += 4u;
    goto L_01D648;                                                     /* 0x01D6DA bra.w $1d648 */
L_01D6DE:
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x01D6DE..0x01D6E2 clr.w $5c(a2) ; jmp $5a70.w */
    r->pc = 0x005A70u; return 0;
L_01D6E6:
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x01D6E6..0x01D6EA clr.w $5c(a2) ; jmp $5d4a.w */
    r->pc = 0x005D4Au; return 0;
}
