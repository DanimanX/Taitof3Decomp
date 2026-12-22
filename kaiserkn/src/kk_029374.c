/* ROM 0x029374: fill dual-layer elliptical/perspective line scroll tables in 0x624400/0x625000 from A6-0x20/0x1C radii and A6-0x14/0x12 offsets. */
#include "kk_auto.h"

int Kk_029374(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    uint32_t a0, a1, a2, a3, a4;
    uint32_t d1 = r->d[1];
    uint16_t d0w, d3w, d4w, d6w, d7w;
    uint8_t b;
    int i;

    a0 = 0x00624400u;                                              /* 0x029374 lea.l $624400.l,a0 */
    if (rd8(m, a5 + 0x40EFu) != 0u) {                              /* 0x02937A..0x02937E tst.b $40ef(a5) ; beq.b $29384 */
        /* 0x029380 (no capture reaches it yet, not counted) */
        a0 += 0x0800u;                                             /* 0x029380 lea.l $800(a0),a0 */
    }
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u);       /* 0x029384 adda.w -$7ef8(a5),a0 */
    wr32(m, a6 - 8u, a0);                                          /* 0x029388 move.l a0,-$8(a6) */
    a0 += 0x01C0u;                                                 /* 0x02938C lea.l $1c0(a0),a0 */
    wr32(m, a6 - 4u, a0);                                          /* 0x029390 move.l a0,-$4(a6) */
    r->a[0] = a0;

    push_long(m, r, r->a[4]);                                      /* 0x029394 movem.l d0-d7/a0-a4,-(a7) */
    push_long(m, r, r->a[3]);
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    for (i = 7; i >= 0; i--) {
        push_long(m, r, r->d[i]);
    }

    if (rd16(m, a6 - 0x20u) >= 0x0280u) {                          /* 0x029398..0x02939E cmpi.w #$280,-$20(a6) ; bcs.b $293a6 */
        wr16(m, a6 - 0x20u, 0x0280u);                              /* 0x0293A0 move.w #$280,-$20(a6) */
    }
    if (rd16(m, a6 - 0x1Cu) >= 0x0280u) {                          /* 0x0293A6..0x0293AC cmpi.w #$280,-$1c(a6) ; bcs.b $293b4 */
        /* 0x0293AE (no capture reaches it yet, not counted) */
        wr16(m, a6 - 0x1Cu, 0x0280u);                              /* 0x0293AE move.w #$280,-$1c(a6) */
    }
    d0w = rd16(m, a6 - 0x14u);                                     /* 0x0293B4 move.w -$14(a6),d0 */
    if ((int16_t)d0w < (int16_t)0xFF90u) {                         /* 0x0293B8..0x0293BC cmpi.w #$ff90,d0 ; bge.b $293c2 */
        d0w = 0xFF90u;                                             /* 0x0293BE move.w #$ff90,d0 */
    } else if ((int16_t)d0w > 0x006F) {                            /* 0x0293C2..0x0293C6 cmpi.w #$6f,d0 ; ble.b $293cc */
        d0w = 0x006Fu;                                             /* 0x0293C8 move.w #$6f,d0 */
    }
    wr16(m, a6 - 0x14u, d0w);                                      /* 0x0293CC move.w d0,-$14(a6) */
    wr16(m, a6 - 0x0Au, 0u);                                       /* 0x0293D0 clr.w -$a(a6) */

    a0 = 0x00624400u;                                              /* 0x0293D4 lea.l $624400.l,a0 */
    a1 = 0x00625000u;                                              /* 0x0293DA lea.l $625000.l,a1 */
    if (rd8(m, a5 + 0x40EFu) != 0u) {                              /* 0x0293E0..0x0293E4 tst.b $40ef(a5) ; beq.b $293ee */
        a0 += 0x0800u;                                             /* 0x0293E6 lea.l $800(a0),a0 */
        a1 += 0x0800u;                                             /* 0x0293EA lea.l $800(a1),a1 */
    }
    d0w = rd16(m, a5 - 0x7EF8u);                                   /* 0x0293EE move.w -$7ef8(a5),d0 */
    a0 += (uint32_t)(int32_t)(int16_t)d0w;                         /* 0x0293F2 adda.w d0,a0 */
    a1 += (uint32_t)(int32_t)(int16_t)d0w;                         /* 0x0293F4 adda.w d0,a1 */

    d0w = (uint16_t)((rd16(m, a6 - 0x14u) + 0x0070u) * 2u);        /* 0x0293F6..0x0293FE move.w -$14(a6),d0 ; addi.w #$70,d0 ; add.w d0,d0 */
    a0 += (uint32_t)(int32_t)(int16_t)d0w;                         /* 0x029400 adda.w d0,a0 */
    a1 += (uint32_t)(int32_t)(int16_t)d0w;                         /* 0x029402 adda.w d0,a1 */
    a2 = a0;                                                       /* 0x029404 lea.l (a0),a2 */
    a3 = a1;                                                       /* 0x029406 lea.l (a1),a3 */

    d7w = 0x0101u;                                                 /* 0x029408 move.w #$101,d7 */
    d6w = 0u;                                                      /* 0x02940C moveq #$0,d6 */
    d3w = (uint16_t)(rd16(m, a6 - 0x1Cu) * 4u);                    /* 0x02940E..0x029414 move.w -$1c(a6),d3 ; add*4 */
    d4w = (uint16_t)(rd16(m, a6 - 0x20u) * 4u);                    /* 0x029416..0x02941C move.w -$20(a6),d4 ; add*4 */

    b = (uint8_t)(rd8(m, a5 + 0x40E8u) & ~0x20u);                  /* 0x02941E bclr.b #$5,$40e8(a5) */
    {
        uint8_t flip = (uint8_t)((rd8(m, a6 - 0x0Bu) + 1u) & 1u);  /* 0x029424..0x029428 addq.b #1,-$b(a6) ; andi.b #1,-$b(a6) */
        wr8(m, a6 - 0x0Bu, flip);
        if (flip != 0u) {                                          /* 0x02942E beq.b $29436 */
            b |= 0x20u;                                            /* 0x029430 bset.b #$5,$40e8(a5) */
        }
    }
    wr8(m, a5 + 0x40E8u, b);

    for (;;) {
        int32_t prod;
        uint16_t d1w, d2w, d5w;
        int16_t off12;

        d7w = (uint16_t)(d7w - 1u);                                /* 0x029436 subq.w #$1,d7 */
        if ((int16_t)d7w < 0) {                                    /* 0x029438 bmi.w $294e0 */
            break;
        }
        push_long(m, r, a0);                                       /* 0x02943C move.l a0,-(a7) */
        r->d[0] = set_word(r->d[0], d7w);                          /* 0x02943E move.w d7,d0 */
        push_long(m, r, 0x00029446u);                              /* 0x029440 jsr $2a1e0.l */
        if (Kk_02A1E0(m, r) < 0) {
            return -1;
        }
        d1w = (uint16_t)r->d[0];                                   /* 0x029446 move.w d0,d1 */
        a0 = rd32(m, r->a[7]);                                     /* 0x029448 movea.l (a7)+,a0 */
        r->a[7] += 4u;

        prod = (int32_t)(int16_t)d1w * (int32_t)(int16_t)d4w;      /* 0x02944A muls.w d4,d1 */
        d1 = (((uint32_t)prod & 0xFFFFu) << 16) | ((uint32_t)prod >> 16); /* 0x02944C swap d1 */
        if ((uint16_t)d1 == d6w) {                                 /* 0x02944E..0x029450 cmp.w d1,d6 ; beq.b $29436 */
            continue;
        }
        d5w = (uint16_t)((uint16_t)d1 - d6w - 1u);                 /* 0x029452..0x029456 move.w d1,d5 ; sub.w d6,d5 ; subq.w #1,d5 */
        d6w = (uint16_t)d1;                                        /* 0x029458 move.w d1,d6 */

        push_long(m, r, a0);                                       /* 0x02945A move.l a0,-(a7) */
        r->d[0] = set_word(r->d[0], d7w);                          /* 0x02945C move.w d7,d0 */
        push_long(m, r, 0x00029464u);                              /* 0x02945E jsr $2a182.l */
        if (Kk_02A182(m, r) < 0) {
            return -1;
        }
        d1w = (uint16_t)r->d[0];                                   /* 0x029464 move.w d0,d1 */
        a0 = rd32(m, r->a[7]);                                     /* 0x029466 movea.l (a7)+,a0 */
        r->a[7] += 4u;

        prod = (int32_t)(int16_t)d1w * (int32_t)(int16_t)d3w;      /* 0x029468 muls.w d3,d1 */
        d1 = (((uint32_t)prod & 0xFFFFu) << 16) | ((uint32_t)prod >> 16); /* 0x02946A swap d1 */
        d1w = (uint16_t)d1;

        d0w = (uint16_t)(-(int16_t)d1w);                           /* 0x02946C..0x02946E move.w d1,d0 ; neg.w d0 */
        d2w = 0u;                                                  /* 0x029470 moveq #$0,d2 */
        off12 = (int16_t)rd16(m, a6 - 0x12u);
        d0w = (uint16_t)(d0w + (uint16_t)off12 + 0x00CFu);         /* 0x029472..0x029476 add.w -$12(a6),d0 ; addi.w #$cf,d0 */
        if ((int16_t)d0w < 0) {                                    /* 0x02947A bpl.b $29480 */
            d0w = 0u;                                              /* 0x02947C..0x02947E moveq #$0,d0 ; bra.b $29492 */
        } else if (d0w > 0x00FFu) {                                /* 0x029480..0x029484 cmpi.w #$ff,d0 ; bls.b $29492 */
            if (d0w > 0x01FFu) {                                   /* 0x029486..0x02948A cmpi.w #$1ff,d0 ; bls.b $2948e */
                d0w = 0x00FFu;                                     /* 0x02948C moveq #$ff,d0 */
            }
            d2w |= 0x1000u;                                        /* 0x02948E ori.w #$1000,d2 */
        }

        d1w = (uint16_t)(d1w + (uint16_t)off12 + 0x00CFu);         /* 0x029492..0x029496 add.w -$12(a6),d1 ; addi.w #$cf,d1 */
        if ((int16_t)d1w < 0) {                                    /* 0x02949A bpl.b $294a0 */
            d1w = 0u;                                              /* 0x02949C..0x02949E moveq #$0,d1 ; bra.b $294b2 */
        } else if (d1w > 0x00FFu) {                                /* 0x0294A0..0x0294A4 cmpi.w #$ff,d1 ; bls.b $294b2 */
            if (d1w > 0x01FFu) {                                   /* 0x0294A6..0x0294AA cmpi.w #$1ff,d1 ; bls.b $294ae */
                d1w = 0x00FFu;                                     /* 0x0294AC moveq #$ff,d1 */
            }
            d2w |= 0x2000u;                                        /* 0x0294AE ori.w #$2000,d2 */
        }

        d1w = (uint16_t)((d1w << 8) | (d0w & 0x00FFu));            /* 0x0294B2..0x0294B4 lsl.w #$8,d1 ; move.b d0,d1 */

        for (;;) {
            uint16_t cnt = (uint16_t)(rd16(m, a6 - 0x0Au) + 1u);   /* 0x0294B6 addq.w #1,-$a(a6) */
            wr16(m, a6 - 0x0Au, cnt);
            if ((cnt & 7u) == 0u && a0 > rd32(m, a6 - 8u)) {       /* 0x0294BA..0x0294C8 */
                a1 -= 2u;                                          /* 0x0294CA move.w d1,-(a1) */
                wr16(m, a1, d1w);
                a0 -= 2u;                                          /* 0x0294CC move.w d2,-(a0) */
                wr16(m, a0, d2w);
            }
            if (a2 < rd32(m, a6 - 4u)) {                           /* 0x0294CE..0x0294D2 cmpa.l -$4(a6),a2 ; bcc.b $294d8 */
                wr16(m, a3, d1w);                                  /* 0x0294D4 move.w d1,(a3)+ */
                a3 += 2u;
                wr16(m, a2, d2w);                                  /* 0x0294D6 move.w d2,(a2)+ */
                a2 += 2u;
            }
            d5w = (uint16_t)(d5w - 1u);                            /* 0x0294D8 dbra d5,$294b6 */
            if (d5w == 0xFFFFu) {
                break;                                             /* 0x0294DC bra.w $29436 */
            }
        }
    }

    a4 = rd32(m, a6 - 8u);                                         /* 0x0294E0..0x0294E2 moveq #$0,d0 (the zero stored below) ; movea.l -$8(a6),a4 */
    while (a0 > a4) {                                              /* 0x0294E6..0x0294EE cmpa.l a4,a0 ; bls.b $294f0 */
        a1 -= 2u;                                                  /* 0x0294EA move.w d0,-(a1) */
        wr16(m, a1, 0u);
        a0 -= 2u;                                                  /* 0x0294EC move.w d0,-(a0) */
        wr16(m, a0, 0u);
    }
    a4 = rd32(m, a6 - 4u);                                         /* 0x0294F0 movea.l -$4(a6),a4 */
    while (a2 < a4) {                                              /* 0x0294F4..0x0294FC cmpa.l a4,a2 ; bcc.b $294fe */
        wr16(m, a3, 0u);                                           /* 0x0294F8 move.w d0,(a3)+ */
        a3 += 2u;
        wr16(m, a2, 0u);                                           /* 0x0294FA move.w d0,(a2)+ */
        a2 += 2u;
    }

    wr16(m, a6 - 0x10u, (uint16_t)(rd16(m, a6 - 0x10u) + 1u));     /* 0x0294FE addq.w #1,-$10(a6) */

    for (i = 0; i < 8; i++) {                                      /* 0x029502 movem.l (a7)+,d0-d7/a0-a4 */
        r->d[i] = rd32(m, r->a[7] + (uint32_t)i * 4u);
    }
    for (i = 0; i < 5; i++) {
        r->a[i] = rd32(m, r->a[7] + 32u + (uint32_t)i * 4u);
    }
    r->a[7] += 52u;
    r->a[7] += 4u;                                                 /* 0x029506 rts */
    return 0;
}
