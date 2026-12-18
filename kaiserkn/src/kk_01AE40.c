/* ROM 0x01AE40: run fighter throw/attack state 0x4A on A2/A3, initializing animation via Kk_0066D0, stopping sound via Kk_007C2E, ticking Kk_0075F8/0x005ED0/Kk_0066DE, and exiting to 0x01A0EA. */
#include "kk_auto.h"

/* ROM 0x005ED0: spawn/update projectile/effect helper when A2+3 bit 0 is clear and 2 <= A4+6 < 4. */
static int sKk_005ED0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a4 = r->a[4];
    int8_t tag;

    if ((rd8(m, a2 + 3u) & 1u) != 0u) {                            /* 0x005ED0..0x005ED6 btst.b #$0,$3(a2) ; bne.w $5fa2 */
        /* 0x005ED6 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;                                             /* 0x005FA2 rts */
        return 0;
    }
    tag = (int8_t)rd8(m, a4 + 6u);                                 /* 0x005EDA..0x005EEA cmpi.b #$2,$6(a4) ; blt.w $5fa2 ; cmpi.b #$4,$6(a4) ; bge.w $5fa2 */
    if (tag < 2 || tag >= 4) {
        r->a[7] += 4u;                                             /* 0x005FA2 rts */
        return 0;
    }
    /* 0x005EEE (no capture reaches it yet, not counted) */
    return -1;
}

/* ROM 0x01AF26: initialize shared throw/attack loop for A2/A3, run frame checks, and exit to 0x01A0EA when A2+0x5E is set. */
static int sKk_01AF26(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t a5 = r->a[5];

    push_long(m, r, 0x0001AF2Au);                                  /* 0x01AF26 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    push_long(m, r, r->d[0]);                                      /* 0x01AF2A movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], rd16(m, a3 + 0x14u));              /* 0x01AF2E move.w $14(a3),d0 */
    push_long(m, r, 0x0001AF38u);                                  /* 0x01AF32 jsr $7c2e.l */
    if (Kk_007C2E(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x01AF38 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    wr8(m, a3 + 0u, (uint8_t)(rd8(m, a3 + 0u) | 0x04u));           /* 0x01AF3C bset.b #$2,$0(a3) */
    wr8(m, a3 + 0u, (uint8_t)(rd8(m, a3 + 0u) | 0x01u));           /* 0x01AF42 bset.b #$0,$0(a3) */
    wr8(m, a2 + 2u, (uint8_t)(rd8(m, a2 + 2u) | 0x04u));           /* 0x01AF48 bset.b #$2,$2(a2) */
    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x01u));          /* 0x01AF4E bclr.b #$0,$3(a2) */
    wr32(m, a3 + 4u, rd32(m, a2 + 4u));                            /* 0x01AF54 move.l $4(a2),$4(a3) */
    wr32(m, a2 + 0x34u, 0u);                                       /* 0x01AF5A clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x01AF5E clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x01AF62 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x01AF66 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x01AF6A clr.w $62(a2) */
    wr16(m, a2 + 0xA8u, 0x0030u);                                  /* 0x01AF6E move.w #$30,$a8(a2) */
    r->d[5] = 0u;                                                  /* 0x01AF74 moveq #$0,d5 */
    wr16(m, a2 + 0x1Eu, 0u);                                       /* 0x01AF76 clr.w $1e(a2) */
    r->d[7] = 0u;                                                  /* 0x01AF7A moveq #$0,d7 */

    for (;;) {
        uint16_t d0w;
        int16_t dx;

        if (rd16(m, a2 + 0x5Eu) != 0u) {                           /* 0x01AF7C..0x01AF80 tst.w $5e(a2) ; beq.b $1af94 */
            wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x01u));  /* 0x01AF82 bclr.b #$0,$3(a2) */
            wr16(m, a2 + 0x5Eu, 0u);                               /* 0x01AF88 clr.w $5e(a2) */
            wr16(m, a2 + 0xA8u, 0u);                               /* 0x01AF8C clr.w $a8(a2) */
            return 0;                                              /* 0x01AF90 bra.w $1a0ea (dispatcher) */
        }

        if ((uint16_t)r->d[5] == 0u) {                             /* 0x01AF94..0x01AF96 tst.w d5 ; bne.b $1afee */
            if (rd8(m, r->a[4] + 6u) == 4u) {                      /* 0x01AF98..0x01AF9E cmpi.b #$4,$6(a4) ; bne.w $1b0a2 */
                wr32(m, a2 + 0x34u, rd32(m, r->a[7]));             /* 0x01AFA2 move.l (a7)+,$34(a2) */
                r->a[7] += 4u;
                wr32(m, a2 + 0x3Cu, 0x00060000u);                  /* 0x01AFA6 move.l #$60000,$3c(a2) */
                wr32(m, a2 + 0x40u, 0xFFFFC000u);                  /* 0x01AFAE move.l #$ffffc000,$40(a2) */
                r->d[5] = 0xFFFFFFFFu;                             /* 0x01AFB6 moveq #$ff,d5 */

                push_long(m, r, r->d[0]);                          /* 0x01AFB8 movem.l d0,-(a7) */
                r->d[0] = set_word(r->d[0], 0x0044u);              /* 0x01AFBC move.w #$44,d0 */
                push_long(m, r, 0x0001AFC6u);                      /* 0x01AFC0 jsr $7c16.l */
                if (Kk_007C16(m, r) < 0) {
                    return -1;
                }
                r->d[0] = rd32(m, r->a[7]);                        /* 0x01AFC6 movem.l (a7)+,d0 */
                r->a[7] += 4u;

                push_long(m, r, r->d[0]);                          /* 0x01AFCA movem.l d0,-(a7) */
                r->d[0] = set_word(r->d[0], 0x00B2u);              /* 0x01AFCE move.w #$b2,d0 */
                push_long(m, r, 0x0001AFD8u);                      /* 0x01AFD2 jsr $7c16.l */
                if (Kk_007C16(m, r) < 0) {
                    return -1;
                }
                r->d[0] = rd32(m, r->a[7]);                        /* 0x01AFD8 movem.l (a7)+,d0 */
                r->a[7] += 4u;

                if ((rd8(m, a2 + 0x0Cu) & 1u) == 0u) {             /* 0x01AFDC..0x01AFE2 btst.b #$0,$c(a2) ; bne.w $1b0a2 */
                    wr32(m, a2 + 0x34u, (uint32_t)(-(int32_t)rd32(m, a2 + 0x34u))); /* 0x01AFE6 neg.l $34(a2) */
                }
            }
        } else {
            /* 0x01AFEE (no capture reaches it yet, not counted) */
            return -1;
        }

        d0w = rd16(m, r->a[4]);                                    /* 0x01B0A2 move.w $0(a4),d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w == rd16(m, a2 + 0x62u)) {                          /* 0x01B0A6..0x01B0AA cmp.w $62(a2),d0 ; bne.b $1b0b0 */
            /* 0x01B0AC (no capture reaches it yet, not counted) */
            r->a[1] += 0x0Cu;                                      /* 0x01B0AC lea.l $c(a1),a1 */
        }
        r->a[0] = rd32(m, a2 + 0xAAu);                             /* 0x01B0B0 movea.l $aa(a2),a0 */
        d0w = (uint16_t)(rd16(m, a5 + 0x615Eu) + 0x00A0u - rd16(m, a2 + 4u)); /* 0x01B0B4..0x01B0BC */
        r->d[0] = set_word(r->d[0], d0w);
        dx = (int16_t)d0w;
        if (dx > 0x40) {                                           /* 0x01B0C0..0x01B0C4 cmpi.w #$40,d0 ; bgt.b $1b0d6 */
            if ((rd8(m, a2 + 0x0Cu) & 1u) != 0u) {                 /* 0x01B0D6..0x01B0DC btst.b #$0,$c(a2) ; bne.b $1b0e6 */
                wr16(m, a2 + 0x1Cu, rd16(m, r->a[1] + 0x0Au));     /* 0x01B0E6 move.w $a(a1),$1c(a2) */
            } else {
                /* 0x01B0DE (no capture reaches it yet, not counted) */
                wr16(m, a2 + 0x1Cu, rd16(m, r->a[1] + 8u));        /* 0x01B0DE move.w $8(a1),$1c(a2) */
            }
        } else if (dx < -0x40) {                                   /* 0x01B0C6..0x01B0CA cmpi.w #$ffc0,d0 ; bge.b $1b0ec */
            /* 0x01B0CC (no capture reaches it yet, not counted) */
            if ((rd8(m, a2 + 0x0Cu) & 1u) != 0u) {                 /* 0x01B0CC..0x01B0D2 */
                wr16(m, a2 + 0x1Cu, rd16(m, r->a[1] + 8u));        /* 0x01B0DE move.w $8(a1),$1c(a2) */
            } else {
                wr16(m, a2 + 0x1Cu, rd16(m, r->a[1] + 0x0Au));     /* 0x01B0E6 move.w $a(a1),$1c(a2) */
            }
        }

        push_long(m, r, r->d[5]);                                  /* 0x01B0EC movem.l d5,-(a7) */
        push_long(m, r, 0x0001B0F4u);                              /* 0x01B0F0 jsr $75f8.w */
        if (Kk_0075F8(m, r) < 0) {
            return -1;
        }
        r->d[5] = rd32(m, r->a[7]);                                /* 0x01B0F4 movem.l (a7)+,d5 */
        r->a[7] += 4u;

        if ((uint16_t)r->d[7] != 0u) {                             /* 0x01B0F8..0x01B0FA tst.w d7 ; beq.b $1b102 */
            /* 0x01B0FC (no capture reaches it yet, not counted) */
            wr16(m, a2 + 0x1Cu, rd16(m, a2 + 0xBCu));              /* 0x01B0FC move.w $bc(a2),$1c(a2) */
        }

        if (rd8(m, r->a[4] + 6u) == 5u) {                          /* 0x01B102..0x01B108 cmpi.b #$5,$6(a4) ; bne.b $1b11c */
            /* 0x01B10A (no capture reaches it yet, not counted) */
            push_long(m, r, r->d[0]);
            r->d[0] = set_word(r->d[0], 0x00B2u);
            push_long(m, r, 0x0001B118u);
            if (Kk_007C16(m, r) < 0) {
                return -1;
            }
            r->d[0] = rd32(m, r->a[7]);
            r->a[7] += 4u;
        }

        push_long(m, r, 0x0001B120u);                              /* 0x01B11C jsr $5ed0.w */
        if (sKk_005ED0(m, r) < 0) {
            return -1;
        }

        r->a[7] -= 16u;                                            /* 0x01B120 movem.l d5-d6/a1/a3,-(a7) */
        wr32(m, r->a[7] + 0u, r->d[5]);
        wr32(m, r->a[7] + 4u, r->d[6]);
        wr32(m, r->a[7] + 8u, r->a[1]);
        wr32(m, r->a[7] + 12u, r->a[3]);
        push_long(m, r, 0x0001B128u);                              /* 0x01B124 jsr $66de.w */
        if (Kk_0066DE(m, r) < 0) {
            return -1;
        }
        r->d[5] = rd32(m, r->a[7] + 0u);                           /* 0x01B128 movem.l (a7)+,d5-d6/a1/a3 */
        r->d[6] = rd32(m, r->a[7] + 4u);
        r->a[1] = rd32(m, r->a[7] + 8u);
        r->a[3] = rd32(m, r->a[7] + 12u);
        r->a[7] += 16u;

        if ((uint16_t)r->d[7] == 0xFFFFu) {                        /* 0x01B12C..0x01B130 cmpi.w #$ffff,d7 ; bne.w $1af7c */
            /* 0x01B134 (no capture reaches it yet, not counted) */
            return -1;
        }
    }
}

int Kk_01AE40(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];

    wr16(m, a3 + 0x0Cu, rd16(m, a2 + 0x0Cu));                      /* 0x01AE40 move.w $c(a2),$c(a3) */
    wr16(m, a2 + 0x0Cu, (uint16_t)(rd16(m, a2 + 0x0Cu) ^ 0x0100u));/* 0x01AE46 eori.w #$100,$c(a2) */
    wr16(m, a3 + 0x1Au, 0x0028u);                                  /* 0x01AE4C move.w #$28,$1a(a3) */
    wr16(m, a2 + 0x5Au, 0x004Au);                                  /* 0x01AE52 move.w #$4a,$5a(a2) */
    wr16(m, a3 + 0x5Au, 0u);                                       /* 0x01AE58 clr.w $5a(a3) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x01AE5C move.w #$b,$10(a2) */
    wr16(m, a3 + 0x10u, 0x000Au);                                  /* 0x01AE62 move.w #$a,$10(a3) */
    wr16(m, a2 + 0xB0u, 0xFFF4u);                                  /* 0x01AE68 move.w #$fff4,$b0(a2) */
    wr16(m, a2 + 0xB2u, 0x000Cu);                                  /* 0x01AE6E move.w #$c,$b2(a2) */
    wr32(m, a2 + 0xB8u, 0u);                                       /* 0x01AE74 clr.l $b8(a2) */
    wr16(m, a3 + 0x1Eu, 0u);                                       /* 0x01AE78 clr.w $1e(a3) */
    push_long(m, r, 0u);                                           /* 0x01AE7C move.l #$0,-(a7) */
    wr32(m, a2 + 0xB8u, 0u);                                       /* 0x01AE82 clr.l $b8(a2) */
    return sKk_01AF26(m, r);                                       /* 0x01AE86 bra.w $1af26 */
}
