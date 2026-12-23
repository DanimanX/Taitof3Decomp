/* ROM 0x00F04A: check fighter state/AI, attempt grabs via 0x007A58 when in range (<=0x38 or <=0x48), play SFX 0xAD, select anim 0x21 (>0x5A) or 0x17 (<=0x5A), and tail-jump to 0x005B72.
 * ROM 0x00F0B6: Ghidra's separate entry for the immediate word ($5a) of the cmpi.w #$5a,d0 at 0x00F0B4 inside this routine (covered by this translation). */
#include "kk_auto.h"

/* ROM 0x007A58: check throw/grab eligibility and direction, update facing/task state, and resolve throw reaction table pointer. */
static int sKk_007A58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3;
    uint16_t d1w;
    uint8_t d1b;
    uint32_t a1;
    uint16_t d0w;
    uint16_t d2w;

    a3 = rd32(m, a2 + 0x6Cu);                                      /* 0x007A58 movea.l $6c(a2), a3 */
    r->a[3] = a3;
    if ((rd8(m, a3) & 0x80u) != 0u) {                              /* 0x007A5C..0x007A62 btst.b #$7, $0(a3) ; bne.b $7a54 */
        goto L_7A54;
    }
    if ((rd8(m, a3) & 0x10u) != 0u &&                              /* 0x007A64..0x007A6A btst.b #$4, $0(a3) ; beq.b $7a72 */
        rd16(m, a3 + 0x1Au) != 0u) {                               /* 0x007A6C..0x007A70 tst.w $1a(a3) ; bne.b $7a54 */
        goto L_7A54;
    }
    d1w = (uint16_t)r->d[1];
    if (d1w != 3u && (rd8(m, a3 + 1u) & 0x04u) != 0u) {            /* 0x007A72..0x007A7E cmpi.w #$3, d1 ; beq.b $7a80 ; btst.b #$2, $1(a3) ; bne.b $7a54 */
        goto L_7A54;
    }
    if ((rd8(m, a3) & 0x04u) != 0u) {                              /* 0x007A80..0x007A86 btst.b #$2, $0(a3) ; bne.b $7a54 */
        goto L_7A54;
    }
    if (rd16(m, a3 + 0xA6u) != 0u) {                               /* 0x007A88..0x007A8C tst.w $a6(a3) ; bne.b $7a54 */
        goto L_7A54;
    }
    if (d1w == 0u) {                                               /* 0x007A8E..0x007A90 tst.w d1 ; bne.b $7ac8 */
        d1b = (uint8_t)((~rd8(m, a2 + 0x67u)) & 0x0Fu);            /* 0x007A92..0x007A98 move.b $67(a2), d1 ; not.b d1 ; andi.b #$f, d1 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
        if (d1b == 4u) {                                           /* 0x007A9C..0x007AA0 cmpi.b #$4, d1 ; beq.b $7ab8 */
            goto L_7AB8;
        }
        if (d1b != 8u) {                                           /* 0x007AA2..0x007AA6 cmpi.b #$8, d1 ; bne.b $7a54 */
            goto L_7A54;
        }
        goto L_7AA8;
    }
    /* 0x007AC8 (no capture reaches it yet, not counted) */
    if ((int16_t)d1w < 2) {                                        /* 0x007AC8..0x007ACC cmpi.w #$2, d1 ; bge.b $7ae6 */
        d1b = (uint8_t)((~rd8(m, a2 + 0x67u)) & 0x0Fu);            /* 0x007ACE..0x007AD4 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
        if (d1b != 4u && d1b != 8u) {                              /* 0x007AD8..0x007AE2 */
            goto L_7A54;
        }
    }
    d2w = (uint16_t)(rd16(m, a2 + 4u) - rd16(m, a3 + 4u));         /* 0x007AE6..0x007AEA move.w $4(a2), d2 ; sub.w $4(a3), d2 */
    r->d[2] = set_word(r->d[2], d2w);
    if ((d2w & 0x8000u) != 0u) {                                   /* 0x007AEE bmi.b $7ab8 */
        goto L_7AB8;
    }
    /* 0x007AF0 */
L_7AA8:
    wr8(m, a2 + 0x0Cu, (uint8_t)(rd8(m, a2 + 0x0Cu) | 0x01u));     /* 0x007AA8/0x007AF0 bset.b #$0, $c(a2) */
    wr8(m, a3 + 0x84u, (uint8_t)(rd8(m, a3 + 0x84u) & ~0x01u));    /* 0x007AAE/0x007AF6 bclr.b #$0, $84(a3) */
    goto L_7B4A;

L_7AB8:
    wr8(m, a2 + 0x0Cu, (uint8_t)(rd8(m, a2 + 0x0Cu) & ~0x01u));    /* 0x007AB8 bclr.b #$0, $c(a2) */
    wr8(m, a3 + 0x84u, (uint8_t)(rd8(m, a3 + 0x84u) | 0x01u));     /* 0x007ABE bset.b #$0, $84(a3) */

L_7B4A:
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
    d0w = (uint16_t)r->d[0];
    a1 = rd32(m, a1 + (uint32_t)(int16_t)d0w * 4u);                /* 0x007B7C movea.l (a1, d0.w * 4), a1 */
    d0w = rd16(m, a3 + 0x56u);                                     /* 0x007B80 move.w $56(a3), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->a[1] = rd32(m, a1 + (uint32_t)(int16_t)d0w * 4u);           /* 0x007B84 movea.l (a1, d0.w * 4), a1 */
    r->a[7] += 4u;                                                 /* 0x007B88 rts */
    return 0;

L_7A54:
    r->d[0] = 0xFFFFFFFFu;                                         /* 0x007A54 moveq #$ff, d0 */
    r->a[7] += 4u;                                                 /* 0x007A56 rts */
    return 0;
}

int Kk_00F04A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d0w;

    if ((rd8(m, a2) & 0x80u) != 0u) {                              /* 0x00F04A..0x00F050 btst.b #$7, $0(a2) ; bne.w $f364 */
        /* 0x00F364 takes over */
        r->pc = 0x00F364u;
        return 0;
    }

    push_long(m, r, 0x0000F058u);                                  /* 0x00F054 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) {
        return -1;
    }

    if ((rd8(m, a2 + 1u) & 0x20u) != 0u) {                         /* 0x00F058..0x00F05E btst.b #$5, $1(a2) ; beq.b $f06a */
        wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));      /* 0x00F060 bclr.b #$5, $1(a2) */
        { r->pc = 0x00EE56u; return 0; }                                                  /* 0x00F066 bra.w $ee56 (exit) */
    }

    push_long(m, r, 0x0000F06Eu);                                  /* 0x00F06A jsr $7722.w */
    if (Kk_007722(m, r) < 0) {
        return -1;
    }
    d0w = (uint16_t)r->d[0];
    if ((int16_t)d0w <= 0x0038) {                                  /* 0x00F06E..0x00F072 cmpi.w #$38, d0 ; bgt.b $f082 */
        r->d[0] = 0u;                                              /* 0x00F074 moveq #$0, d0 */
        r->d[1] = 0u;                                              /* 0x00F076 moveq #$0, d1 */
        push_long(m, r, 0x0000F07Cu);                              /* 0x00F078 jsr $7a58.w */
        if (sKk_007A58(m, r) < 0) {
            return -1;
        }
        if (((uint16_t)r->d[0] & 0x8000u) == 0u) {                 /* 0x00F07C..0x00F07E tst.w d0 ; bpl.w $f7a6 */
            r->pc = 0x00F7A6u;
            return 0;                                              /* 0x00F7A6 (exit) */
        }
    }

    push_long(m, r, 0x0000F086u);                                  /* 0x00F082 jsr $7722.w */
    if (Kk_007722(m, r) < 0) {
        return -1;
    }
    d0w = (uint16_t)r->d[0];
    if ((int16_t)d0w <= 0x0048) {                                  /* 0x00F086..0x00F08A cmpi.w #$48, d0 ; bgt.b $f09a */
        r->d[0] = 4u;                                              /* 0x00F08C moveq #$4, d0 */
        r->d[1] = 1u;                                              /* 0x00F08E moveq #$1, d1 */
        push_long(m, r, 0x0000F094u);                              /* 0x00F090 jsr $7a58.w */
        if (sKk_007A58(m, r) < 0) {
            return -1;
        }
        if (((uint16_t)r->d[0] & 0x8000u) == 0u) {                 /* 0x00F094..0x00F096 tst.w d0 ; bpl.w $f846 */
            r->pc = 0x00F846u;
            return 0;                                              /* 0x00F846 (exit) */
        }
    }

    push_long(m, r, r->d[0]);                                      /* 0x00F09A movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x00ADu);                          /* 0x00F09E move.w #$ad, d0 */
    push_long(m, r, 0x0000F0A8u);                                  /* 0x00F0A2 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x00F0A8 movem.l (a7)+, d0 */
    r->a[7] += 4u;

    push_long(m, r, 0x0000F0B0u);                                  /* 0x00F0AC jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x0000F0B4u);                                  /* 0x00F0B0 jsr $7722.w */
    if (Kk_007722(m, r) < 0) {
        return -1;
    }

    d0w = (uint16_t)r->d[0];
    if ((int16_t)d0w > 0x005A) {                                   /* 0x00F0B4..0x00F0B8 cmpi.w #$5a, d0 ; ble.b $f0c4 */
        wr16(m, a2 + 0x5Au, 0x0021u);                              /* 0x00F0BA move.w #$21, $5a(a2) */
        return Kk_00F0CA(m, r);                                    /* 0x00F0C0 jmp $5b72.w */
    }

    wr16(m, a2 + 0x5Au, 0x0017u);                                  /* 0x00F0C4 move.w #$17, $5a(a2) */
    return Kk_00F0CA(m, r);                                        /* 0x00F0CA jmp $5b72.w */
}
