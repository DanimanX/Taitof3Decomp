/* ROM 0x010680: check AI via Kk_006A32, exit to 0x0103D4 if A2+1 bit 5 is set, else play sound 0xB1, update state via Kk_0076F0, and tail-jump to 0x005B72. */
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

/* ROM 0x007A58: check whether the grounded opponent can be thrown. */
static int check_ground_throw(const f3mem_t *m, f3regs_t *r)
{
    uint32_t fighter = r->a[2];
    uint32_t target = rd32(m, fighter + 0x6Cu);                /* 0x007A58 */
    uint8_t flags = rd8(m, target);
    r->a[3] = target;
    if ((flags & 0x80u) ||                                    /* 0x007A5C..0x007A62 */
        ((flags & 0x10u) && rd16(m, target + 0x1Au)) ||      /* 0x007A64..0x007A70 */
        ((uint16_t)r->d[1] != 3u && (rd8(m, target + 1u) & 4u)) || /* 0x007A72..0x007A7E */
        (flags & 4u) || rd16(m, target + 0xA6u))             /* 0x007A80..0x007A8C */
        goto reject;

    uint16_t mode = (uint16_t)r->d[1];
    if ((int16_t)mode < 2) {                                 /* 0x007A8E..0x007A90, 0x007AC8..0x007ACC */
        uint8_t direction = (uint8_t)(~rd8(m, fighter + 0x67u) & 0xFu);
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | direction;       /* 0x007A92..0x007A98, 0x007ACE..0x007AD4 */
        if (direction != 4u && direction != 8u)              /* 0x007A9C..0x007AA6, 0x007AD8..0x007AE2 */
            goto reject;
    }
    uint8_t facing;
    if (mode == 0u) {
        facing = (uint8_t)r->d[1] == 8u;                     /* 0x007AA0..0x007AA6 */
    } else {
        uint16_t dx = rd16(m, fighter + 4u) - rd16(m, target + 4u);
        r->d[2] = set_word(r->d[2], dx);                     /* 0x007AE6..0x007AEA */
        facing = (int16_t)dx >= 0;                           /* 0x007AEE */
    }
    wr8(m, fighter + 0xCu, (rd8(m, fighter + 0xCu) & 0xFEu) | facing); /* 0x007AA8 / 0x007AB8 / 0x007AF0 */
    wr8(m, target + 0x84u, (rd8(m, target + 0x84u) & 0xFEu) | (facing ^ 1u)); /* 0x007AAE / 0x007ABE / 0x007AF6 */

    push_word(m, r, rd16(m, target + 0x14u));                 /* 0x007B4A */
    push_long(m, r, 0x007B52u);                              /* 0x007B4E */
    if (Kk_000B98(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                          /* 0x007B52 */
    push_word(m, r, 0x10u);                                  /* 0x007B54 */
    push_long(m, r, 0x007B5Cu);                              /* 0x007B58 */
    if (Kk_000B56(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                          /* 0x007B5C */
    wr8(m, fighter + 2u, rd8(m, fighter + 2u) & 0xEFu);      /* 0x007B5E */
    wr16(m, target + 0x12u, 0x10u);                          /* 0x007B64 */
    if (rd16(m, target + 0x14u) != 6u)                       /* 0x007B6A..0x007B70 */
        wr16(m, target + 0x12u, 0x12u);                      /* 0x007B72 */
    uint32_t scripts = rd32(m, 0x08B250u + (uint32_t)((int16_t)r->d[0] * 4)); /* 0x007B76..0x007B7C */
    uint16_t character = rd16(m, target + 0x56u);             /* 0x007B80 */
    r->d[0] = set_word(r->d[0], character);
    r->a[1] = rd32(m, scripts + (uint32_t)((int16_t)character * 4)); /* 0x007B84 */
    r->a[7] += 4u;                                          /* 0x007B88 */
    return 0;

reject:
    r->d[0] = UINT32_MAX;                                   /* 0x007A54 */
    r->a[7] += 4u;                                          /* 0x007A56 */
    return 0;
}

/* jump into another routine, whose rts goes back to our caller (older C does not set r->pc there) */
static int tail(const f3mem_t *m, f3regs_t *r, int (*fn)(const f3mem_t *, f3regs_t *), uint32_t target)
{
    uint32_t sp = r->a[7], ret = rd32(m, sp);

    r->pc = target;
    if (fn(m, r) < 0) return -1;
    if (r->pc != 0x000A86u && r->a[7] == sp + 4u) r->pc = ret;
    return 0;
}

int Kk_010680(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01068Au: goto L_01068A;
    case 0x010974u: goto L_010974;
    case 0x005BEEu: goto L_005BEE;
    default: goto L_010680;
    }
L_005B72:
    r->d[7] = 0x4u;                                                    /* 0x005B72..0x005B74 moveq #$4, d7 ; bra.b $5b7c */
    goto L_005B7C;
L_005B7C:
    push_long(m, r, 0x005B80u);                                        /* 0x005B7C jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) return -1;
    push_long(m, r, 0x005B84u);                                        /* 0x005B80 jsr $76f0(pc) */
    if (Kk_0076F0(m, r) < 0) return -1;
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x005B84 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x005B88 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x005B8C clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x005B90 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x005B94 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x005B98 move.w #$b, $10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x005B9E clr.w $54(a2) */
L_005BA2:
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x62u));                  /* 0x005BA2 move.w $62(a2), d0 */
    if ((int16_t)(uint16_t)r->d[0] >= (int16_t)(uint16_t)r->d[7]) goto L_005BB6; /* 0x005BA6..0x005BA8 cmp.w d7, d0 ; bge.b $5bb6 */
    push_long(m, r, r->d[7]);                                          /* 0x005BAA movem.l d7, -(a7) */
    push_long(m, r, 0x005BB2u);                                        /* 0x005BAE jsr $6a32(pc) */
    if (Kk_006A32(m, r) < 0) return -1;
    r->d[7] = rd32(m, r->a[7]);                                        /* 0x005BB2 movem.l (a7)+, d7 */
    r->a[7] += 4u;
L_005BB6:
    if ((rd8(m, a2 + 0x01u) & 0x20u) != 0u) goto L_005BC4;             /* 0x005BB6..0x005BBC btst.b #$5, $1(a2) ; bne.b $5bc4 */
    if (rd16(m, a2 + 0x5Eu) == 0u) goto L_005BEA;                      /* 0x005BBE..0x005BC2 tst.w $5e(a2) ; beq.b $5bea */
L_005BC4:
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x005BC4 bclr.b #$5, $1(a2) */
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x005BCA clr.w $5c(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x005BCE clr.w $5e(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                           /* 0x005BD2 clr.w $9a(a2) */
    if ((rd8(m, a2) & 0x40u) == 0u) goto L_005BE4;                     /* 0x005BD6..0x005BDC btst.b #$6, $0(a2) ; beq.b $5be4 */
    wr16(m, a2 + 0x9Au, 0x0032u);                                      /* 0x005BDE move.w #$32, $9a(a2) */
L_005BE4:
    r->a[0] = rd32(m, a2 + 0x78u);                                     /* 0x005BE4 movea.l $78(a2), a0 */
    r->pc = r->a[0]; return 0;                                         /* 0x005BE8 jmp (a0) */
L_005BEA:
    push_long(m, r, 0x005BEEu);                                        /* 0x005BEA jsr $66de(pc) */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_005BEE:
    goto L_005BA2;                                                     /* 0x005BEE bra.b $5ba2 */
L_010680:
    if ((rd8(m, a2) & 0x80u) != 0u) goto L_010974;                     /* 0x010680..0x010686 btst.b #$7, $0(a2) ; bne.w $10974 */
L_01068A:
    push_long(m, r, 0x01068Eu);                                        /* 0x01068A jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_0106A0;             /* 0x01068E..0x010694 btst.b #$5, $1(a2) ; beq.b $106a0 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x010696..0x01069C bclr.b #$5, $1(a2) ; bra.w $103d4 */
    r->pc = 0x0103D4u; return 0;
L_0106A0:
    push_long(m, r, 0x0106A4u);                                        /* 0x0106A0 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] > 0x40) goto L_0106B8;              /* 0x0106A4..0x0106A8 cmpi.w #$40, d0 ; bgt.b $106b8 */
    r->d[0] = 0x7u;                                                    /* 0x0106AA moveq #$7, d0 */
    r->d[1] = 0x0u;                                                    /* 0x0106AC moveq #$0, d1 */
    push_long(m, r, 0x0106B2u);                                        /* 0x0106AE jsr $7a58.w */
    if (check_ground_throw(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] >= 0) { return tail(m, r, Kk_0117FC, 0x0117FCu); } /* 0x0106B2..0x0106B4 tst.w d0 ; bpl.w $117fc */
L_0106B8:
    if (play_sound(m, r, 0xB1u, 0x0106C6u) < 0) return -1;             /* 0x0106B8..0x0106C6 jsr $7c16.l, sound 0xB1 */
    push_long(m, r, 0x0106CEu);                                        /* 0x0106CA jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x0106D2u);                                        /* 0x0106CE jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x46) goto L_0106E2;             /* 0x0106D2..0x0106D6 cmpi.w #$46, d0 ; ble.b $106e2 */
    wr16(m, a2 + 0x5Au, 0x0021u);                                      /* 0x0106D8..0x0106DE move.w #$21, $5a(a2) ; jmp $5b72.w */
    goto L_005B72;
L_0106E2:
    wr16(m, a2 + 0x6Au, 0x00A2u);                                      /* 0x0106E2 move.w #$a2, $6a(a2) */
    wr16(m, a2 + 0x5Au, 0x0017u);                                      /* 0x0106E8..0x0106EE move.w #$17, $5a(a2) ; jmp $5b72.w */
    goto L_005B72;
L_010974:
    if ((int8_t)rd8(m, a2) >= 0) goto L_010680;                        /* 0x010974..0x010976 tst.b (a2) ; bpl.w $10680 */
    push_long(m, r, 0x01097Eu);                                        /* 0x01097A jsr $74ee.w */
    if (Kk_0074EE(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_010990;             /* 0x01097E..0x010984 btst.b #$5, $1(a2) ; beq.b $10990 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x010986..0x01098C bclr.b #$5, $1(a2) ; bra.w $103d4 */
    r->pc = 0x0103D4u; return 0;
L_010990:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0x67u);            /* 0x010990 move.b $67(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)~(uint8_t)r->d[0];    /* 0x010994 not.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & 0x0Fu); /* 0x010996 andi.b #$f, d0 */
    r->sr = (uint16_t)((r->sr & ~4u) | ((uint8_t)r->d[0] == 0u ? 4u : 0u)); /* the beq.b at 0x01099A tests this Z */
    return tail(m, r, Kk_01099A, 0x01099Au);
}
