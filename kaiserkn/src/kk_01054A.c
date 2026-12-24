/* ROM 0x01054A: run jump/airborne state transition with directional air-jump check (0x010572) and exit via 0x0058CC or 0x005946/0x005960/0x00597A. */
#include "kk_auto.h"

/* ROM 0x0058CC: start back jump (anim 7) or land via 0x005A70 if A2+0 bit 7 is set. */
static int sKk_0058CC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if ((rd8(m, a2) & 0x80u) == 0u) {                              /* 0x0058CC..0x0058D2 btst.b #$7,$0(a2) ; bne.b $5922 */
        uint32_t d0 = (uint32_t)(-(int32_t)rd32(m, a2 + 0x48u));   /* 0x0058DA..0x0058DE move.l $48(a2),d0 ; neg.l d0 */
        wr16(m, a2 + 0x5Au, 0x0007u);                              /* 0x0058D4 move.w #$7,$5a(a2) */
        if ((rd8(m, a2 + 0x0Cu) & 1u) != 0u) {                     /* 0x0058E0..0x0058E6 btst.b #$0,$c(a2) ; beq.b $58ea */
            d0 = (uint32_t)(-(int32_t)d0);                         /* 0x0058E8 neg.l d0 */
        }
        r->d[0] = d0;
        wr32(m, a2 + 0x34u, d0);                                   /* 0x0058EA move.l d0,$34(a2) */
        push_long(m, r, 0x000058F2u);                              /* 0x0058EE jsr $66d0(pc) */
        if (Kk_0066D0(m, r) < 0) {
            return -1;
        }
        wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x02u));      /* 0x0058F2 bclr.b #$1,$3(a2) */
        wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) | 0x04u));       /* 0x0058F8 bset.b #$2,$3(a2) */
        wr32(m, a2 + 0x38u, 0u);                                   /* 0x0058FE clr.l $38(a2) */
        wr32(m, a2 + 0x3Cu, rd32(m, a2 + 0x4Cu));                  /* 0x005902 move.l $4c(a2),$3c(a2) */
        wr32(m, a2 + 0x40u, rd32(m, a2 + 0x50u));                  /* 0x005908 move.l $50(a2),$40(a2) */
        wr16(m, a2 + 0x10u, 0x000Au);                              /* 0x00590E move.w #$a,$10(a2) */
        wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                  /* 0x005914 move.w $20(a2),$1e(a2) */
        wr16(m, a2 + 0xA8u, 0x0030u);                              /* 0x00591A move.w #$30,$a8(a2) */
    } else {
        if ((int32_t)rd32(m, a2 + 8u) <= 0) {                      /* 0x005922..0x005926 tst.l $8(a2) ; bgt.b $5930 */
            wr32(m, a2 + 8u, 0u);                                  /* 0x005928 clr.l $8(a2) */
            return (r->pc = 0x005A70u, Kk_005A74(m, r));                               /* 0x00592C bra.w $5a70 */
        }
    }

    wr16(m, a2 + 0x62u, rd16(m, a2 + 0xA2u));                      /* 0x005930 move.w $a2(a2),$62(a2) */
    push_long(m, r, 0x0000593Au);                                  /* 0x005936 jsr $66de(pc) */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) return 0;                          /* yielded: the task resumes at 0x00593A */
    wr16(m, a2 + 0xA2u, rd16(m, a2 + 0x62u));                      /* 0x00593A move.w $62(a2),$a2(a2) */
    r->a[0] = rd32(m, a2 + 0x78u);                                 /* 0x005940 movea.l $78(a2),a0 */
    { r->pc = r->a[0]; return 0; }                              /* 0x005944 jmp (a0) (stack untouched) */
}

/* ROM 0x005946/0x005960/0x00597A: directional air-jump handler (kind 0=up, 1=fwd, 2=back). */
static int sKk_005946(const f3mem_t *m, f3regs_t *r, int kind)
{
    uint32_t a2 = r->a[2];

    if ((rd8(m, a2 + 3u) & 0x02u) != 0u) {                         /* 0x005946/0x005960/0x00597A btst.b #$1,$3(a2) ; bne $59e4 */
        if ((int32_t)rd32(m, a2 + 8u) <= 0) {                      /* 0x0059E4..0x0059E8 tst.l $8(a2) ; bgt.b $59f8 */
            wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x02u));  /* 0x0059EA bclr.b #$1,$3(a2) */
            wr32(m, a2 + 8u, 0u);                                  /* 0x0059F0 clr.l $8(a2) */
            return (r->pc = 0x005A70u, Kk_005A74(m, r));                               /* 0x0059F4 bra.w $5a70 */
        }
    } else {
        if (kind == 0) {
            wr16(m, a2 + 0x5Au, 0x0005u);                          /* 0x005950 move.w #$5,$5a(a2) */
            wr32(m, a2 + 0x34u, 0u);                               /* 0x005956 clr.l $34(a2) */
            wr16(m, a2 + 0xA2u, 0u);                               /* 0x00595A clr.w $a2(a2) */
        } else {
            uint32_t d0 = rd32(m, a2 + 0x48u);                     /* 0x005974/0x00598C move.l $48(a2),d0 */
            wr16(m, a2 + 0x5Au, (kind == 1) ? 0x0006u : 0x0007u);  /* 0x00596A/0x005982 */
            wr16(m, a2 + 0xA2u, 0u);                               /* 0x005970/0x005988 clr.w $a2(a2) */
            if (kind == 2) {
                d0 = (uint32_t)(-(int32_t)d0);                     /* 0x005990 neg.l d0 */
            }
            if ((rd8(m, a2 + 0x0Cu) & 1u) != 0u) {                 /* 0x005992..0x005998 btst.b #$0,$c(a2) ; beq.b $599c */
                d0 = (uint32_t)(-(int32_t)d0);                     /* 0x00599A neg.l d0 */
            }
            r->d[0] = d0;
            wr32(m, a2 + 0x34u, d0);                               /* 0x00599C move.l d0,$34(a2) */
        }

        push_long(m, r, 0x000059A4u);                              /* 0x0059A0 jsr $66d0(pc) */
        if (Kk_0066D0(m, r) < 0) {
            return -1;
        }
        wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) | 0x02u));       /* 0x0059A4 bset.b #$1,$3(a2) */
        push_long(m, r, r->d[0]);                                  /* 0x0059AA movem.l d0,-(a7) */
        r->d[0] = set_word(r->d[0], 0x0091u);                      /* 0x0059AE move.w #$91,d0 */
        push_long(m, r, 0x000059B8u);                              /* 0x0059B2 jsr $7c16.l */
        if (Kk_007C16(m, r) < 0) {
            return -1;
        }
        r->d[0] = rd32(m, r->a[7]);                                /* 0x0059B8 movem.l (a7)+,d0 */
        r->a[7] += 4u;
        wr32(m, a2 + 0x38u, 0u);                                   /* 0x0059BC clr.l $38(a2) */
        wr32(m, a2 + 0x3Cu, rd32(m, a2 + 0x4Cu));                  /* 0x0059C0 move.l $4c(a2),$3c(a2) */
        wr16(m, a2 + 0x3Cu, (uint16_t)(rd16(m, a2 + 0x3Cu) - 1u)); /* 0x0059C6 subq.w #$1,$3c(a2) */
        wr32(m, a2 + 0x40u, rd32(m, a2 + 0x50u));                  /* 0x0059CA move.l $50(a2),$40(a2) */
        wr16(m, a2 + 0x10u, 0x000Au);                              /* 0x0059D0 move.w #$a,$10(a2) */
        wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                  /* 0x0059D6 move.w $20(a2),$1e(a2) */
        wr16(m, a2 + 0xA8u, 0x0030u);                              /* 0x0059DC move.w #$30,$a8(a2) */
    }

    wr16(m, a2 + 0x62u, rd16(m, a2 + 0xA2u));                      /* 0x0059F8 move.w $a2(a2),$62(a2) */
    push_long(m, r, 0x00005A02u);                                  /* 0x0059FE jsr $66de(pc) */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) return 0;                          /* yielded: the task resumes at 0x005A02 */
    wr16(m, a2 + 0xA2u, rd16(m, a2 + 0x62u));                      /* 0x005A02 move.w $62(a2),$a2(a2) */
    r->a[0] = rd32(m, a2 + 0x78u);                                 /* 0x005A08 movea.l $78(a2),a0 */
    { r->pc = r->a[0]; return 0; }                              /* 0x005A0C jmp (a0) (stack untouched) */
}

int Kk_01054A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint8_t b;

    if (r->pc == 0x0058CCu) return sKk_0058CC(m, r);
    if (r->pc == 0x010556u) goto L_010556;                           /* back from the call, which yielded */
    if ((rd8(m, a2) & 0x80u) == 0u) {                              /* 0x01054A..0x010550 btst.b #$7,$0(a2) ; bne.b $10556 */
        push_long(m, r, 0x00010556u);                              /* 0x010552 jsr $10490(pc) */
        if ((r->pc = 0x010490u, Kk_010490(m, r)) < 0) {
            return -1;
        }
        if (r->pc == 0x000A86u) return 0;                      /* yielded inside the callee */
    }

L_010556:
    b = (uint8_t)((uint8_t)~rd8(m, a2 + 0x66u) & 1u);              /* 0x010556..0x01055C move.b $66(a2),d0 ; not.b d0 ; andi.b #$1,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    if (b != 0u) {                                                 /* 0x010560 bne.b $1056e */
        return sKk_0058CC(m, r);                                   /* 0x01056E jmp $58cc.w */
    }

    b = (uint8_t)((uint8_t)~rd8(m, a2 + 0x67u) & 1u);              /* 0x010562..0x010568 move.b $67(a2),d0 ; not.b d0 ; andi.b #$1,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    if (b == 0u) {                                                 /* 0x01056C bne.b $10572 */
        return sKk_0058CC(m, r);                                   /* 0x01056E jmp $58cc.w */
    }

    if ((rd8(m, a2 + 0x0Cu) & 1u) != 0u) {                         /* 0x010572..0x010578 btst.b #$0,$c(a2) ; beq.b $1058c */
        if ((rd8(m, a2 + 0x67u) & 0x04u) == 0u) {                  /* 0x01057A..0x010580 btst.b #$2,$67(a2) ; beq.b $105ac */
            wr16(m, a2 + 0x58u, 0x0035u);                          /* 0x0105AC move.w #$35,$58(a2) */
            return sKk_005946(m, r, 2);                            /* 0x0105BC jmp $597a.w */
        }
        if ((rd8(m, a2 + 0x67u) & 0x08u) == 0u) {                  /* 0x010582..0x010588 btst.b #$3,$67(a2) ; beq.b $105a4 */
            wr16(m, a2 + 0x58u, 0x0034u);                          /* 0x0105A4 move.w #$34,$58(a2) */
            return sKk_005946(m, r, 1);                            /* 0x0105B8 jmp $5960.w */
        }
    } else {
        if ((rd8(m, a2 + 0x67u) & 0x04u) == 0u) {                  /* 0x01058C..0x010592 btst.b #$2,$67(a2) ; beq.b $105a4 */
            wr16(m, a2 + 0x58u, 0x0034u);                          /* 0x0105A4 move.w #$34,$58(a2) */
            return sKk_005946(m, r, 1);                            /* 0x0105B8 jmp $5960.w */
        }
        if ((rd8(m, a2 + 0x67u) & 0x08u) == 0u) {                  /* 0x010594..0x01059A btst.b #$3,$67(a2) ; beq.b $105ac */
            wr16(m, a2 + 0x58u, 0x0035u);                          /* 0x0105AC move.w #$35,$58(a2) */
            return sKk_005946(m, r, 2);                            /* 0x0105BC jmp $597a.w */
        }
    }
    wr16(m, a2 + 0x58u, 0x0033u);                                  /* 0x01059C move.w #$33,$58(a2) */
    return sKk_005946(m, r, 0);                                    /* 0x0105B4 jmp $5946.w */
}
