/* ROM 0x012AD0: run AI check via Kk_006A32, cancel to 0x012384 if A2+1 bit 5 is set, else try close throw via 0x007A58 (to 0x0131F6/0x005D7A), or play sound 0xB1 and launch anim 0x26/0x1C via 0x005B72. */
#include "kk_auto.h"

/* ROM 0x007A58: check throw eligibility against opponent A2+0x6C and directional input (D0=throw ID, D1=mode). */
static int sKk_007A58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = rd32(m, a2 + 0x6Cu);                             /* 0x007A58 movea.l $6c(a2), a3 */
    uint8_t f0 = rd8(m, a3);
    uint8_t dir;
    uint32_t a1;
    uint16_t d0w;

    r->a[3] = a3;
    if ((f0 & 0x80u) != 0u ||                                      /* 0x007A5C btst.b #$7, $0(a3) */
        ((f0 & 0x10u) != 0u && rd16(m, a3 + 0x1Au) != 0u) ||       /* 0x007A64..0x007A70 */
        ((uint16_t)r->d[1] != 3u && (rd8(m, a3 + 1u) & 0x04u) != 0u) || /* 0x007A72..0x007A7E */
        (f0 & 0x04u) != 0u ||                                      /* 0x007A80 btst.b #$2, $0(a3) */
        rd16(m, a3 + 0xA6u) != 0u) {                               /* 0x007A88 tst.w $a6(a3) */
        /* 0x007A54 (no capture reaches it yet, not counted) */
        r->d[0] = 0xFFFFFFFFu;
        r->a[7] += 4u;
        return 0;
    }

    if ((uint16_t)r->d[1] == 0u) {                                 /* 0x007A8E..0x007A90 tst.w d1 ; bne.b $7ac8 */
        dir = (uint8_t)((~rd8(m, a2 + 0x67u)) & 0x0Fu);            /* 0x007A92..0x007A98 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | dir;
        if (dir == 4u) {                                           /* 0x007A9C..0x007AA0 cmpi.b #$4, d1 ; beq.b $7ab8 */
            wr8(m, a2 + 0x0Cu, (uint8_t)(rd8(m, a2 + 0x0Cu) & ~0x01u)); /* 0x007AB8 bclr.b #$0, $c(a2) */
            wr8(m, a3 + 0x84u, (uint8_t)(rd8(m, a3 + 0x84u) | 0x01u));  /* 0x007ABE bset.b #$0, $84(a3) */
        } else if (dir == 8u) {                                    /* 0x007AA2..0x007AA6 cmpi.b #$8, d1 ; bne.b $7a54 */
            wr8(m, a2 + 0x0Cu, (uint8_t)(rd8(m, a2 + 0x0Cu) | 0x01u));  /* 0x007AA8 bset.b #$0, $c(a2) */
            wr8(m, a3 + 0x84u, (uint8_t)(rd8(m, a3 + 0x84u) & ~0x01u)); /* 0x007AAE bclr.b #$0, $84(a3) */
        } else {
            /* 0x007A54 (no capture reaches it yet, not counted) */
            r->d[0] = 0xFFFFFFFFu;
            r->a[7] += 4u;
            return 0;
        }
    } else {
        /* 0x007AC8 (no capture reaches it yet, not counted) */
        return -1;
    }

    push_word(m, r, rd16(m, a3 + 0x14u));                          /* 0x007B4A move.w $14(a3), -(a7) */
    push_long(m, r, 0x00007B52u);                                  /* 0x007B4E jsr $b98.w */
    if (Kk_000B98(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x007B52 addq.l #$2, a7 */

    push_word(m, r, 0x0010u);                                      /* 0x007B54 move.w #$10, -(a7) */
    push_long(m, r, 0x00007B5Cu);                                  /* 0x007B58 jsr $b56.w */
    if (Kk_000B56(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x007B5C addq.l #$2, a7 */

    wr8(m, a2 + 2u, (uint8_t)(rd8(m, a2 + 2u) & ~0x10u));          /* 0x007B5E bclr.b #$4, $2(a2) */
    wr16(m, a3 + 0x12u, 0x0010u);                                  /* 0x007B64 move.w #$10, $12(a3) */
    if (rd16(m, a3 + 0x14u) != 6u) {                               /* 0x007B6A..0x007B70 cmpi.w #$6, $14(a3) ; beq.b $7b76 */
        wr16(m, a3 + 0x12u, (uint16_t)(rd16(m, a3 + 0x12u) + 2u)); /* 0x007B72 addq.w #$2, $12(a3) */
    }

    a1 = 0x0008B250u;                                              /* 0x007B76 lea.l $8b250.l, a1 */
    a1 = rd32(m, (uint32_t)(a1 + (int32_t)(int16_t)(uint16_t)r->d[0] * 4)); /* 0x007B7C movea.l (a1, d0.w*4), a1 */
    d0w = rd16(m, a3 + 0x56u);                                     /* 0x007B80 move.w $56(a3), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    a1 = rd32(m, (uint32_t)(a1 + (int32_t)(int16_t)d0w * 4));      /* 0x007B84 movea.l (a1, d0.w*4), a1 */
    r->a[1] = a1;
    r->a[7] += 4u;                                                 /* 0x007B88 rts */
    return 0;
}

/* ROM 0x005D7A: initialize throw sequence on A2/A3, stop victim sound via Kk_007C2E, and exit via jmp ($78(A2)). */
static int sKk_005D7A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];

    push_long(m, r, 0x00005D7Eu);                                  /* 0x005D7A jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    push_long(m, r, r->d[0]);                                      /* 0x005D7E movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], rd16(m, a3 + 0x14u));              /* 0x005D82 move.w $14(a3), d0 */
    push_long(m, r, 0x00005D8Cu);                                  /* 0x005D86 jsr $7c2e.l */
    if (Kk_007C2E(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x005D8C movem.l (a7)+, d0 */
    r->a[7] += 4u;

    wr8(m, a3, (uint8_t)(rd8(m, a3) | 0x04u));                     /* 0x005D90 bset.b #$2, $0(a3) */
    wr8(m, a2 + 2u, (uint8_t)(rd8(m, a2 + 2u) | 0x04u));           /* 0x005D96 bset.b #$2, $2(a2) */
    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x01u));          /* 0x005D9C bclr.b #$0, $3(a2) */
    wr32(m, a3 + 4u, rd32(m, a2 + 4u));                            /* 0x005DA2 move.l $4(a2), $4(a3) */
    wr32(m, a2 + 0x34u, 0u);                                       /* 0x005DA8 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x005DAC clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x005DB0 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x005DB4 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x005DB8 clr.w $62(a2) */
    wr16(m, a2 + 0x1Eu, 0u);                                       /* 0x005DBC clr.w $1e(a2) */
    r->d[7] = 0u;                                                  /* 0x005DC0 moveq #$0, d7 */

    if (rd16(m, a2 + 0x5Eu) != 0u) {                               /* 0x005DC2..0x005DC6 tst.w $5e(a2) ; beq.b $5ddc */
        wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x01u));      /* 0x005DC8 bclr.b #$0, $3(a2) */
        wr16(m, a2 + 0x5Eu, 0u);                                   /* 0x005DCE clr.w $5e(a2) */
        push_long(m, r, 0x00005DD6u);                              /* 0x005DD2 jsr $76f6(pc) */
        if (Kk_0076F6(m, r) < 0) {
            return -1;
        }
        r->a[0] = rd32(m, a2 + 0x78u);                             /* 0x005DD6 movea.l $78(a2), a0 */
        return 0;                                                  /* 0x005DDA jmp (a0) (stack untouched) */
    }

    /* 0x005DDC (no capture reaches it yet, not counted) */
    return -1;
}

int Kk_012AD0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    int16_t dist;

    push_long(m, r, 0x00012AD4u);                                  /* 0x012AD0 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) {
        return -1;
    }

    if ((rd8(m, a2 + 1u) & 0x20u) != 0u) {                         /* 0x012AD4..0x012ADA btst.b #$5, $1(a2) ; beq.b $12ae6 */
        wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));      /* 0x012ADC bclr.b #$5, $1(a2) */
        return 0;                                                  /* 0x012AE2 bra.w $12384 (tail jump, stack untouched) */
    }

    push_long(m, r, 0x00012AEAu);                                  /* 0x012AE6 jsr $7722.w */
    if (Kk_007722(m, r) < 0) {
        return -1;
    }

    dist = (int16_t)(uint16_t)r->d[0];                             /* 0x012AEA..0x012AEE cmpi.w #$4c, d0 ; bgt.b $12afe */
    if (dist <= 0x004C) {
        r->d[0] = 9u;                                              /* 0x012AF0 moveq #$9, d0 */
        r->d[1] = 0u;                                              /* 0x012AF2 moveq #$0, d1 */
        push_long(m, r, 0x00012AF8u);                              /* 0x012AF4 jsr $7a58.w */
        if (sKk_007A58(m, r) < 0) {
            return -1;
        }
        if ((int16_t)(uint16_t)r->d[0] >= 0) {                     /* 0x012AF8..0x012AFA tst.w d0 ; bpl.w $131f6 */
            uint32_t a3 = r->a[3];
            /* 0x0131F6 (inline tail target) */
            wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x08u));  /* 0x0131F6 bclr.b #$3, $3(a2) */
            wr16(m, a3 + 0x0Cu, rd16(m, a2 + 0x0Cu));              /* 0x0131FC move.w $c(a2), $c(a3) */
            wr16(m, a2 + 0x0Cu, (uint16_t)(rd16(m, a2 + 0x0Cu) ^ 0x0100u)); /* 0x013202 eori.w #$100, $c(a2) */
            wr16(m, a3 + 0x1Au, 0x0027u);                          /* 0x013208 move.w #$27, $1a(a3) */
            wr16(m, a2 + 0x5Au, 0x004Eu);                          /* 0x01320E move.w #$4e, $5a(a2) */
            wr16(m, a3 + 0x5Au, 0u);                               /* 0x013214 clr.w $5a(a3) */
            wr16(m, a2 + 0x10u, 0x000Bu);                          /* 0x013218 move.w #$b, $10(a2) */
            wr16(m, a3 + 0x10u, 0x000Au);                          /* 0x01321E move.w #$a, $10(a3) */
            wr16(m, a2 + 0xB0u, 0u);                               /* 0x013224 clr.w $b0(a2) */
            wr16(m, a2 + 0xB2u, 0u);                               /* 0x013228 clr.w $b2(a2) */
            wr32(m, a2 + 0xB8u, 0x00013238u);                      /* 0x01322C move.l #$13238, $b8(a2) */
            return sKk_005D7A(m, r);                               /* 0x013234 jmp $5d7a.w */
        }
    }

    /* 0x012AFE (no capture reaches it yet, not counted) */
    push_long(m, r, r->d[0]);                                      /* 0x012AFE movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x00B1u);                          /* 0x012B02 move.w #$b1, d0 */
    push_long(m, r, 0x00012B0Cu);                                  /* 0x012B06 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x012B0C movem.l (a7)+, d0 */
    r->a[7] += 4u;

    push_long(m, r, 0x00012B14u);                                  /* 0x012B10 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x00012B18u);                                  /* 0x012B14 jsr $7722.w */
    if (Kk_007722(m, r) < 0) {
        return -1;
    }

    dist = (int16_t)(uint16_t)r->d[0];                             /* 0x012B18..0x012B1C cmpi.w #$38, d0 ; ble.b $12b28 */
    if (dist > 0x0038) {
        wr16(m, a2 + 0x5Au, 0x0026u);                              /* 0x012B1E move.w #$26, $5a(a2) */
    } else {
        wr16(m, a2 + 0x5Au, 0x001Cu);                              /* 0x012B28 move.w #$1c, $5a(a2) */
    }
    return Kk_005B7A(m, r);                                        /* 0x012B24/0x012B2E jmp $5b72.w (same as 0x005B7A) */
}
