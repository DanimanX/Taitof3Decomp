/* ROM 0x01252C: fighter air-state handler: run AI/input check 0x01243C when bit 7 of A2+0 is clear, test air-turn input at Y > 0x48, and tail-jump to 0x0058CC or 0x005960. */
#include "kk_auto.h"

/* ROM 0x005A76: enter recovery animation state 8 on fighter A2 (caller sets D7) and exit via jmp ($78(A2)). */
static int sKk_005A76(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    wr16(m, a2 + 0x5Au, 0x0008u);                                  /* 0x005A76 move.w #$8,$5a(a2) */
    push_long(m, r, 0x00005A80u);                                  /* 0x005A7C jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x00005A84u);                                  /* 0x005A80 jsr $5b2a(pc) */
    if (Kk_005B2A(m, r) < 0) return -1;

    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x86u));          /* 0x005A84..0x005A90 bclr #1/#2/#7,$3(a2) */
    wr32(m, a2 + 8u, 0u);                                          /* 0x005A96 clr.l $8(a2) */
    wr32(m, a2 + 0x34u, 0u);                                       /* 0x005A9A clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x005A9E clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x005AA2 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x005AA6 clr.l $40(a2) */
    wr16(m, a2 + 0x96u, 0u);                                       /* 0x005AAA clr.w $96(a2) */
    wr16(m, a2 + 0x98u, 0u);                                       /* 0x005AAE clr.w $98(a2) */
    wr16(m, a2 + 0x9Cu, 0u);                                       /* 0x005AB2 clr.w $9c(a2) */
    wr16(m, a2 + 0xA0u, 0u);                                       /* 0x005AB6 clr.w $a0(a2) */
    wr16(m, a2 + 0xA2u, 0u);                                       /* 0x005ABA clr.w $a2(a2) */
    wr16(m, a2 + 0xA4u, 0u);                                       /* 0x005ABE clr.w $a4(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x005AC2 clr.w $62(a2) */
    wr16(m, a2 + 0x58u, 0u);                                       /* 0x005AC6 clr.w $58(a2) */
    wr16(m, a2 + 0x5Cu, 0u);                                       /* 0x005ACA clr.w $5c(a2) */
    wr16(m, a2 + 0x1Cu, rd16(m, a2 + 0xBCu));                      /* 0x005ACE move.w $bc(a2),$1c(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                      /* 0x005AD4 move.w $20(a2),$1e(a2) */
    wr16(m, a2 + 0xA8u, 0u);                                       /* 0x005ADA clr.w $a8(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                  /* 0x005ADE move.w #$a,$10(a2) */

    if (rd16(m, a2 + 0x5Eu) != 0u) {                               /* 0x005AE4..0x005AE8 tst.w $5e(a2) ; beq.b $5b06 */
        wr8(m, a2, (uint8_t)(rd8(m, a2) & ~0x80u));                /* 0x005AF6 bclr.b #$7,$0(a2) */
        wr16(m, a2 + 0x5Eu, 0u);                                   /* 0x005AFC clr.w $5e(a2) */
        r->a[0] = rd32(m, a2 + 0x78u);                             /* 0x005B00 movea.l $78(a2),a0 */
        { r->pc = r->a[0]; return 0; }                          /* 0x005B04 jmp (a0) (stack untouched) */
    }

    wr8(m, a2 + 0x67u, (uint8_t)(rd8(m, a2 + 0x67u) | 0x0Fu));     /* 0x005B06 ori.b #$f, $67(a2) */
    push_long(m, r, 0x00005B10u);                                  /* 0x005B0C jsr $66de(pc) */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                              /* yielded: the task resumes at 0x005B10 */
    r->pc = 0x005B10u;
    return Kk_005A74(m, r);                                        /* its entry 0x005B10 */
}

/* ROM 0x0058CC: run backward jump / air-fall state 7 or land to recovery 0x005A70. */
static int sKk_0058CC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    int32_t d0l;

    if ((rd8(m, a2) & 0x80u) == 0u) {                              /* 0x0058CC..0x0058D2 btst.b #$7,$0(a2) ; bne.b $5922 */
        wr16(m, a2 + 0x5Au, 7u);                                   /* 0x0058D4 move.w #$7,$5a(a2) */
        d0l = -(int32_t)rd32(m, a2 + 0x48u);                       /* 0x0058DA..0x0058DE move.l $48(a2),d0 ; neg.l d0 */
        if ((rd8(m, a2 + 0x0Cu) & 1u) != 0u) {                     /* 0x0058E0..0x0058E6 btst.b #$0,$c(a2) ; beq.b $58ea */
            d0l = -d0l;                                            /* 0x0058E8 neg.l d0 */
        }
        r->d[0] = (uint32_t)d0l;
        wr32(m, a2 + 0x34u, (uint32_t)d0l);                        /* 0x0058EA move.l d0,$34(a2) */
        push_long(m, r, 0x000058F2u);                              /* 0x0058EE jsr $66d0(pc) */
        if (Kk_0066D0(m, r) < 0) {
            return -1;
        }
        wr8(m, a2 + 3u, (uint8_t)((rd8(m, a2 + 3u) & ~0x02u) | 0x04u)); /* 0x0058F2..0x0058F8 */
        wr32(m, a2 + 0x38u, 0u);                                   /* 0x0058FE clr.l $38(a2) */
        wr32(m, a2 + 0x3Cu, rd32(m, a2 + 0x4Cu));                  /* 0x005902 move.l $4c(a2),$3c(a2) */
        wr32(m, a2 + 0x40u, rd32(m, a2 + 0x50u));                  /* 0x005908 move.l $50(a2),$40(a2) */
        wr16(m, a2 + 0x10u, 0x000Au);                              /* 0x00590E move.w #$a,$10(a2) */
        wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                  /* 0x005914 move.w $20(a2),$1e(a2) */
        wr16(m, a2 + 0xA8u, 0x0030u);                              /* 0x00591A move.w #$30,$a8(a2) */
    } else if ((int32_t)rd32(m, a2 + 8u) <= 0) {                   /* 0x005922..0x005926 tst.l $8(a2) ; bgt.b $5930 */
        wr32(m, a2 + 8u, 0u);                                      /* 0x005928 clr.l $8(a2) */
        r->d[7] = 0u;                                              /* 0x00592C bra.w $5a70 -> moveq #$0,d7 */
        return sKk_005A76(m, r);
    }

    wr16(m, a2 + 0x62u, rd16(m, a2 + 0xA2u));                      /* 0x005930 move.w $a2(a2),$62(a2) */
    push_long(m, r, 0x0000593Au);                                  /* 0x005936 jsr $66de(pc) */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* yielded */
    wr16(m, a2 + 0xA2u, rd16(m, a2 + 0x62u));                      /* 0x00593A move.w $62(a2),$a2(a2) */
    r->a[0] = rd32(m, a2 + 0x78u);                                 /* 0x005940 movea.l $78(a2),a0 */
    { r->pc = r->a[0]; return 0; }                              /* 0x005944 jmp (a0) (stack untouched) */
}

int Kk_01252C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    int32_t d0l;

    if (r->pc == 0x012538u) goto L_012538;                           /* back from the call, which yielded */
    if ((rd8(m, a2) & 0x80u) == 0u) {                              /* 0x01252C..0x012532 btst.b #$7,$0(a2) ; bne.b $12544 */
        push_long(m, r, 0x00012538u);                              /* 0x012534 jsr $1243c(pc) */
        if ((r->pc = 0x01243Cu, Kk_01243C(m, r)) < 0) return -1;
        if (r->pc == 0x000A86u) return 0;                          /* yielded inside */
L_012538:
        if ((int16_t)(uint16_t)r->d[0] >= 0) {                     /* 0x012538..0x01253A tst.w d0 ; bpl.w $12384 */
            { r->pc = 0x012384u; return 0; }                                              /* exits to 0x012384 (stack untouched) */
        }
        wr16(m, a2 + 0x58u, 6u);                                   /* 0x01253E move.w #$6,$58(a2) */
    }

    if ((int16_t)rd16(m, a2 + 8u) <= 0x0048) {                     /* 0x012544..0x01254A cmpi.w #$48,$8(a2) ; ble.b $12568 */
        return sKk_0058CC(m, r);                                   /* 0x012568 jmp $58cc.w */
    }

    {
        uint8_t d0b = (uint8_t)(rd8(m, a2 + 1u) & 3u);             /* 0x01254C..0x012550 move.b $1(a2),d0 ; andi.b #$3,d0 */
        uint8_t d1b;
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
        if (d0b == 0u) {                                           /* 0x012554 beq.b $12568 */
            return sKk_0058CC(m, r);
        }
        d1b = (uint8_t)(((int8_t)(uint8_t)(~rd8(m, a2 + 0x67u)) >> 2) & 3); /* 0x012556..0x01255E */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
        if (d1b == 0u) {                                           /* 0x012562 beq.b $12568 */
            return sKk_0058CC(m, r);
        }
        d1b &= d0b;                                                /* 0x012564 and.b d0,d1 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
        if (d1b == 0u) {                                           /* 0x012566 bne.b $12572 */
            return sKk_0058CC(m, r);
        }
    }

    if ((rd8(m, a2 + 3u) & 2u) != 0u) {                            /* 0x012572..0x012578 btst.b #$1,$3(a2) ; bne.b $125ec */
        return (r->pc = 0x005960u, Kk_005946(m, r));                                   /* 0x0125EC jmp $5960.w */
    }

    wr16(m, a2 + 0x58u, 0x0048u);                                  /* 0x01257A move.w #$48,$58(a2) */
    wr16(m, a2 + 0x5Au, 0x0063u);                                  /* 0x012580 move.w #$63,$5a(a2) */
    push_long(m, r, 0x0001258Au);                                  /* 0x012586 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    wr32(m, a2 + 0x34u, 0u);                                       /* 0x01258A clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x01258E clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x012592 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x012596 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x01259A clr.w $62(a2) */

    while (rd8(m, r->a[4] + 6u) == 0u) {                           /* 0x01259E..0x0125A2 tst.b $6(a4) ; bne.b $125aa */
        /* 0x0125A4 (not run in this copy, not counted here: validated in another file) */
        push_long(m, r, 0x000125A8u);
        r->pc = 0x0066DEu;
        if (Kk_0066DE(m, r) < 0) return -1;
        if (r->pc == 0x000A86u) return 0;                          /* yielded */
    }

    wr16(m, a2 + 0xA2u, 0u);                                       /* 0x0125AA clr.w $a2(a2) */
    d0l = (int32_t)rd32(m, a2 + 0x48u);                            /* 0x0125AE move.l $48(a2),d0 */
    if ((rd8(m, a2 + 0x0Cu) & 1u) != 0u) {                         /* 0x0125B2..0x0125B8 btst.b #$0,$c(a2) ; beq.b $125bc */
        d0l = -d0l;                                                /* 0x0125BA neg.l d0 */
    }
    r->d[0] = (uint32_t)d0l;
    wr32(m, a2 + 0x34u, (uint32_t)d0l);                            /* 0x0125BC move.l d0,$34(a2) */
    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) | 0x02u));           /* 0x0125C0 bset.b #$1,$3(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x0125C6 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, rd32(m, a2 + 0x4Cu));                      /* 0x0125CA move.l $4c(a2),$3c(a2) */
    wr16(m, a2 + 0x3Cu, (uint16_t)(rd16(m, a2 + 0x3Cu) - 1u));     /* 0x0125D0 subq.w #$1,$3c(a2) */
    wr32(m, a2 + 0x40u, rd32(m, a2 + 0x50u));                      /* 0x0125D4 move.l $50(a2),$40(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                  /* 0x0125DA move.w #$a,$10(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                      /* 0x0125E0 move.w $20(a2),$1e(a2) */
    wr16(m, a2 + 0xA8u, 0x0030u);                                  /* 0x0125E6 move.w #$30,$a8(a2) */
    return (r->pc = 0x005960u, Kk_005946(m, r));                                       /* 0x0125EC jmp $5960.w */
}
