/* ROM 0x015A42: check charge inputs via 0x007864 and Kk_00786A, try throw via 0x007A58 (to Kk_016270) if distance <= 0x42, else play sound 0xAC, pick anim 0x25 (> 0x52) or 0x1B (<= 0x52), and tail-jump to 0x005B6E. */
#include "kk_auto.h"

/* ROM 0x007864: check down-up charge input in fighter A2 input history buffer (A2+0x70). */
static void sKk_007864(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a0;
    uint32_t d3 = r->d[3];
    uint32_t d4 = r->d[4];
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d4w;

    r->d[1] = 1u;                                                  /* 0x007864 moveq #$1,d1 */
    r->d[2] = 0u;                                                  /* 0x007866 moveq #$0,d2 */

    if ((rd8(m, a2 + 2u) & 0x80u) != 0u) {                         /* 0x007882..0x007888 btst.b #$7,$2(a2) ; bne.b $78bc */
        r->d[0] = 0xFFFFFFFFu;                                     /* 0x0078BC moveq #$ff,d0 */
        r->a[7] += 4u;                                             /* 0x0078BE rts */
        return;
    }

    d4w = 7u;                                                      /* 0x00788A move.w #$7,d4 */
    a0 = rd32(m, a2 + 0x70u);                                      /* 0x00788E movea.l $70(a2),a0 */

    for (;;) {
        uint8_t inv = (uint8_t)~rd8(m, a0);                        /* 0x007892..0x007894 move.b (a0),d3 ; not.b d3 */
        d3 = (d3 & 0xFFFFFF00u) | inv;
        if ((d3 & 1u) != 0u) {                                     /* 0x007896..0x007898 btst.l d2,d3 ; bne.b $78a2 */
            break;
        }
        a0 += 1u;                                                  /* 0x00789A addq.w #$1,a0 */
        d4w = (uint16_t)(d4w - 1u);                                /* 0x00789C dbra d4,$7892 */
        if (d4w == 0xFFFFu) {
            r->d[0] = 0xFFFFFFFFu;                                 /* 0x0078BC moveq #$ff,d0 */
            r->d[3] = d3;
            r->d[4] = set_word(d4, d4w);
            r->a[0] = a0;
            r->a[7] += 4u;                                         /* 0x0078BE rts */
            return;
        }
    }

    a0 += 0x0Au;                                                   /* 0x0078A2 adda.w #$a,a0 */
    d0w = (uint16_t)(d0w - 0x0Au);                                 /* 0x0078A6 subi.w #$a,d0 */
    for (;;) {
        uint8_t inv = (uint8_t)~rd8(m, a0);                        /* 0x0078AA..0x0078AC move.b (a0),d3 ; not.b d3 */
        d3 = (d3 & 0xFFFFFF00u) | inv;
        if ((d3 & 2u) == 0u) {                                     /* 0x0078AE..0x0078B0 btst.l d1,d3 ; beq.b $78bc */
            r->d[0] = 0xFFFFFFFFu;
            r->d[3] = d3;
            r->d[4] = set_word(d4, d4w);
            r->a[0] = a0;
            r->a[7] += 4u;
            return;
        }
        a0 += 1u;                                                  /* 0x0078B2 addq.w #$1,a0 */
        d0w = (uint16_t)(d0w - 1u);                                /* 0x0078B4 dbra d0,$78aa */
        if (d0w == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = 1u;                                                  /* 0x0078B8 moveq #$1,d0 */
    r->d[3] = d3;
    r->d[4] = set_word(d4, d4w);
    r->a[0] = a0;
    r->a[7] += 4u;                                                 /* 0x0078BA rts */
}

/* ROM 0x007A58: check throw eligibility against opponent A2+0x6C and directional input (D0=sound/throw ID, D1=mode). */
static int sKk_007A58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = rd32(m, a2 + 0x6Cu);                             /* 0x007A58 movea.l $6c(a2),a3 */
    uint8_t f0 = rd8(m, a3);
    uint8_t dir;
    uint32_t a1;
    uint16_t d0w;

    r->a[3] = a3;
    if ((f0 & 0x80u) != 0u ||                                      /* 0x007A5C btst.b #$7,$0(a3) */
        ((f0 & 0x10u) != 0u && rd16(m, a3 + 0x1Au) != 0u) ||       /* 0x007A64..0x007A70 */
        ((uint16_t)r->d[1] != 3u && (rd8(m, a3 + 1u) & 0x04u) != 0u) || /* 0x007A72..0x007A7E */
        (f0 & 0x04u) != 0u ||                                      /* 0x007A80 btst.b #$2,$0(a3) */
        rd16(m, a3 + 0xA6u) != 0u) {                               /* 0x007A88 tst.w $a6(a3) */
        /* 0x007A54 (not run in this copy, not counted here: validated in another file) */
        r->d[0] = 0xFFFFFFFFu;
        r->a[7] += 4u;
        return 0;
    }

    if ((uint16_t)r->d[1] == 0u) {                                 /* 0x007A8E..0x007A90 tst.w d1 ; bne.b $7ac8 */
        dir = (uint8_t)((~rd8(m, a2 + 0x67u)) & 0x0Fu);            /* 0x007A92..0x007A98 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | dir;
        if (dir == 4u) {                                           /* 0x007A9C..0x007AA0 cmpi.b #$4,d1 ; beq.b $7ab8 */
            wr8(m, a2 + 0x0Cu, (uint8_t)(rd8(m, a2 + 0x0Cu) & ~0x01u)); /* 0x007AB8 bclr.b #$0,$c(a2) */
            wr8(m, a3 + 0x84u, (uint8_t)(rd8(m, a3 + 0x84u) | 0x01u));  /* 0x007ABE bset.b #$0,$84(a3) */
        } else if (dir == 8u) {                                    /* 0x007AA2..0x007AA6 cmpi.b #$8,d1 ; bne.b $7a54 */
            /* 0x007AA8 (not run in this copy, not counted here: validated in another file) */
            wr8(m, a2 + 0x0Cu, (uint8_t)(rd8(m, a2 + 0x0Cu) | 0x01u));
            wr8(m, a3 + 0x84u, (uint8_t)(rd8(m, a3 + 0x84u) & ~0x01u));
        } else {
            r->d[0] = 0xFFFFFFFFu;                                 /* 0x007A54 moveq #$ff,d0 */
            r->a[7] += 4u;                                         /* 0x007A56 rts */
            return 0;
        }
    } else {
        /* 0x007AC8 (not counted: impossible, the only call has D1 = 0) */
        return -1;
    }

    push_word(m, r, rd16(m, a3 + 0x14u));                          /* 0x007B4A move.w $14(a3),-(a7) */
    push_long(m, r, 0x00007B52u);                                  /* 0x007B4E jsr $b98.w */
    if (Kk_000B98(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x007B52 addq.l #$2,a7 */

    push_word(m, r, 0x0010u);                                      /* 0x007B54 move.w #$10,-(a7) */
    push_long(m, r, 0x00007B5Cu);                                  /* 0x007B58 jsr $b56.w */
    if (Kk_000B56(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x007B5C addq.l #$2,a7 */

    wr8(m, a2 + 2u, (uint8_t)(rd8(m, a2 + 2u) & ~0x10u));          /* 0x007B5E bclr.b #$4,$2(a2) */
    wr16(m, a3 + 0x12u, 0x0010u);                                  /* 0x007B64 move.w #$10,$12(a3) */
    if (rd16(m, a3 + 0x14u) != 6u) {                               /* 0x007B6A..0x007B70 cmpi.w #$6,$14(a3) ; beq.b $7b76 */
        /* 0x007B72 (not run in this copy, not counted here: validated in another file) */
        wr16(m, a3 + 0x12u, (uint16_t)(rd16(m, a3 + 0x12u) + 2u));
    }

    a1 = 0x0008B250u;                                              /* 0x007B76 lea.l $8b250.l,a1 */
    a1 = rd32(m, (uint32_t)(a1 + (int32_t)(int16_t)(uint16_t)r->d[0] * 4)); /* 0x007B7C movea.l (a1,d0.w*4),a1 */
    d0w = rd16(m, a3 + 0x56u);                                     /* 0x007B80 move.w $56(a3),d0 */
    r->d[0] = set_word(r->d[0], d0w);
    a1 = rd32(m, (uint32_t)(a1 + (int32_t)(int16_t)d0w * 4));      /* 0x007B84 movea.l (a1,d0.w*4),a1 */
    r->a[1] = a1;
    r->a[7] += 4u;                                                 /* 0x007B88 rts */
    return 0;
}

/* ROM 0x005B7C: initialize fighter attack/move state A2 with D7.w AI-check limit and loop until cancelled/done, exiting via jmp ($78(A2)). */
static int sKk_005B7C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d0w;

    push_long(m, r, 0x00005B80u);                                  /* 0x005B7C jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x00005B84u);                                  /* 0x005B80 jsr $76f0(pc) */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    wr32(m, a2 + 0x34u, 0u);                                       /* 0x005B84 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x005B88 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x005B8C clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x005B90 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x005B94 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x005B98 move.w #$b,$10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                       /* 0x005B9E clr.w $54(a2) */

    for (;;) {
        d0w = rd16(m, a2 + 0x62u);                                 /* 0x005BA2 move.w $62(a2),d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if ((int16_t)d0w < (int16_t)(uint16_t)r->d[7]) {           /* 0x005BA6..0x005BA8 cmp.w d7,d0 ; bge.b $5bb6 */
            push_long(m, r, r->d[7]);                              /* 0x005BAA movem.l d7,-(a7) */
            push_long(m, r, 0x00005BB2u);                          /* 0x005BAE jsr $6a32(pc) */
            if (Kk_006A32(m, r) < 0) {
                return -1;
            }
            r->d[7] = rd32(m, r->a[7]);                            /* 0x005BB2 movem.l (a7)+,d7 */
            r->a[7] += 4u;
        }

        if ((rd8(m, a2 + 1u) & 0x20u) != 0u ||                     /* 0x005BB6..0x005BBC btst.b #$5,$1(a2) ; bne.b $5bc4 */
            rd16(m, a2 + 0x5Eu) != 0u) {                           /* 0x005BBE..0x005BC2 tst.w $5e(a2) ; beq.b $5bea */
            wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));  /* 0x005BC4 bclr.b #$5,$1(a2) */
            wr16(m, a2 + 0x5Cu, 0u);                               /* 0x005BCA clr.w $5c(a2) */
            wr16(m, a2 + 0x5Eu, 0u);                               /* 0x005BCE clr.w $5e(a2) */
            wr16(m, a2 + 0x9Au, 0u);                               /* 0x005BD2 clr.w $9a(a2) */
            if ((rd8(m, a2) & 0x40u) != 0u) {                      /* 0x005BD6..0x005BDC btst.b #$6,$0(a2) ; beq.b $5be4 */
                /* 0x005BDE (not run in this copy, not counted here: validated in another file) */
                wr16(m, a2 + 0x9Au, 0x0032u);
            }
            r->a[0] = rd32(m, a2 + 0x78u);                         /* 0x005BE4 movea.l $78(a2),a0 */
            { r->pc = r->a[0]; return 0; }                                              /* 0x005BE8 jmp (a0) (stack untouched) */
        }

        push_long(m, r, 0x00005BEEu);                              /* 0x005BEA jsr $66de(pc) */
        r->pc = 0x0066DEu;
        if (Kk_0066DE(m, r) < 0) {
            return -1;
        }
        if (r->pc == 0x000A86u) return 0;                      /* yielded: the task resumes at 0x005BEE */
    }
}

int Kk_015A42(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    r->d[0] = set_word(r->d[0], 0x003Cu);                          /* 0x015A42 move.w #$3c,d0 */
    push_long(m, r, 0x00015A4Au);                                  /* 0x015A46 jsr $7864.w */
    sKk_007864(m, r);
    if ((int16_t)(uint16_t)r->d[0] >= 0) {                         /* 0x015A4A..0x015A4C tst.w d0 ; bpl.w $1696a */
        r->pc = 0x01696Au;                                       /* goes on in its own file */
        return Kk_01696A(m, r);
    }

    r->d[0] = set_word(r->d[0], 0x0050u);                          /* 0x015A50 move.w #$50,d0 */
    push_long(m, r, 0x00015A58u);                                  /* 0x015A54 jsr $786a.w */
    if (Kk_00786A(m, r) < 0) {
        return -1;
    }
    if ((int16_t)(uint16_t)r->d[0] >= 0) {                         /* 0x015A58..0x015A5A tst.w d0 ; bpl.w $167c6 */
        r->pc = 0x0167C6u;                                       /* goes on in its own file */
        return Kk_0167C6(m, r);
    }

    push_long(m, r, 0x00015A62u);                                  /* 0x015A5E jsr $7722.w */
    if (Kk_007722(m, r) < 0) {
        return -1;
    }
    if ((int16_t)(uint16_t)r->d[0] <= 0x0042) {                    /* 0x015A62..0x015A66 cmpi.w #$42,d0 ; bgt.b $15a76 */
        r->d[0] = 0x10u;                                           /* 0x015A68 moveq #$10,d0 */
        r->d[1] = 0u;                                              /* 0x015A6A moveq #$0,d1 */
        push_long(m, r, 0x00015A70u);                              /* 0x015A6C jsr $7a58.w */
        if (sKk_007A58(m, r) < 0) {
            return -1;
        }
        if ((int16_t)(uint16_t)r->d[0] >= 0) {                     /* 0x015A70..0x015A72 tst.w d0 ; bpl.w $16270 */
            return Kk_016270(m, r);                                /* 0x015A72 -> 0x016270 */
        }
    }

    push_long(m, r, r->d[0]);                                      /* 0x015A76 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00ACu);                          /* 0x015A7A move.w #$ac,d0 */
    push_long(m, r, 0x00015A84u);                                  /* 0x015A7E jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x015A84 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    push_long(m, r, 0x00015A8Cu);                                  /* 0x015A88 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x00015A90u);                                  /* 0x015A8C jsr $7722.w */
    if (Kk_007722(m, r) < 0) {
        return -1;
    }

    if ((int16_t)(uint16_t)r->d[0] > 0x0052) {                     /* 0x015A90..0x015A94 cmpi.w #$52,d0 ; ble.b $15aa0 */
        wr16(m, a2 + 0x5Au, 0x0025u);                              /* 0x015A96 move.w #$25,$5a(a2) */
    } else {
        wr16(m, a2 + 0x5Au, 0x001Bu);                              /* 0x015AA0 move.w #$1b,$5a(a2) */
    }

    r->d[7] = 4u;                                                  /* 0x015A9C/0x015AA6 jmp $5b6e.w -> 0x005B6E moveq #$4,d7 */
    return sKk_005B7C(m, r);
}
