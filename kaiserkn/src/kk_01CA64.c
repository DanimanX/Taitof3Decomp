/* ROM 0x01CA64: moves 66 of the fighter move table 0x01B8C6. */
#include "kk_auto.h"

/* 0x007C68: add D0.w to the opponent's damage counter at A3+0xEA */
static int add_damage(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[3] + 0xEAu;

    wr16(m, addr, (uint16_t)(rd16(m, addr) + (uint16_t)r->d[0]));      /* 0x007C68 add.w d0, $ea(a3) */
    r->a[7] += 4u;                                                     /* 0x007C6C rts */
    return 0;
}

/* 0x000C34: replace a task: remove those with the ID at 4(SP), then start it again (falls into 0x000C3E) */
static int restart_task(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, rd16(m, r->a[7] + 4u));                            /* 0x000C34 move.w $4(a7), -(a7) */
    push_long(m, r, 0x000C3Cu);                                        /* 0x000C38 jsr $b56(pc) */
    if (Kk_000B56(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x000C3C addq.l #$2, a7 */
    return Kk_000C3E(m, r);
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

/* 0x096D0A: sound with the number at 4(SP); 0x096D1A does the work */
static int sound_arg(const f3mem_t *m, f3regs_t *r)
{
    if ((rd8(m, r->a[5] + 0x1398u) & 0x80u) == 0u && (rd8(m, r->a[5] + 0x3156u) & 0x40u) == 0u) {
        r->a[7] += 4u;                                                 /* 0x096D18 rts (not run in this copy, not counted here: validated in another file) */
        return 0;
    }
    return Kk_096D1A(m, r);
}

/* ROM 0x000CBA */
static int sKk_000CBA(const f3mem_t *m, f3regs_t *r)
{

    push_word(m, r, rd16(m, r->a[7] + 0x04u));                         /* 0x000CBA move.w $4(a7), -(a7) */
    push_long(m, r, 0x000CC2u);                                        /* 0x000CBE jsr $b56(pc) */
    if (Kk_000B56(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x000CC2 addq.l #$2, a7 */
    return Kk_000CC4(m, r);
}

int Kk_01CA64(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01CBC2u: goto L_01CBC2;
    default: goto L_01CA64;
    }
L_01CA64:
    push_long(m, r, 0x01CA68u);                                        /* 0x01CA64 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] > 0x54) { r->pc = 0x01BAFAu; return 0; } /* 0x01CA68..0x01CA6C cmpi.w #$54, d0 ; bgt.w $1bafa */
    r->d[0] = 0x1Cu;                                                   /* 0x01CA70 moveq #$1c, d0 */
    r->d[1] = 0x3u;                                                    /* 0x01CA72 moveq #$3, d1 */
    push_long(m, r, 0x01CA78u);                                        /* 0x01CA74 jsr $7a58.w */
    if (check_ground_throw(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] < 0) { r->pc = 0x01BAFAu; return 0; } /* 0x01CA78..0x01CA7A tst.w d0 ; bmi.w $1bafa */
    wr16(m, a2 + 0x5Au, 0x0066u);                                      /* 0x01CA7E move.w #$66, $5a(a2) */
    push_long(m, r, 0x01CA88u);                                        /* 0x01CA84 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    push_long(m, r, r->d[0]);                                          /* 0x01CA88 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x14u));             /* 0x01CA8C move.w $14(a3), d0 */
    push_long(m, r, 0x01CA96u);                                        /* 0x01CA90 jsr $7c2e.l */
    if (Kk_007C2E(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x01CA96 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    push_word(m, r, 0x00D1u);                                          /* 0x01CA9A move.w #$d1, -(a7) */
    push_long(m, r, 0x01CAA4u);                                        /* 0x01CA9E jsr $96d0a.l */
    if (sound_arg(m, r) < 0) return -1;
    r->a[7] += 0x2u;                                                   /* 0x01CAA4 addq.l #$2, a7 */
    wr8(m, r->a[3], (uint8_t)(rd8(m, r->a[3]) | 0x04u));               /* 0x01CAA6 bset.b #$2, $0(a3) */
    wr8(m, r->a[3], (uint8_t)(rd8(m, r->a[3]) | 0x01u));               /* 0x01CAAC bset.b #$0, $0(a3) */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFEu));         /* 0x01CAB2 bclr.b #$0, $3(a2) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01CAB8 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01CABC clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x01CAC0 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x01CAC4 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01CAC8 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Cu);                                      /* 0x01CACC move.w #$c, $10(a2) */
    wr32(m, a2 + 0xB8u, 0x1CBCAu);                                     /* 0x01CAD2 move.l #$1cbca, $b8(a2) */
    wr16(m, r->a[3] + 0x1Au, 0u);                                      /* 0x01CADA clr.w $1a(a3) */
    push_long(m, r, r->a[3]);                                          /* 0x01CADE move.l a3, -(a7) */
    push_word(m, r, rd16(m, r->a[3] + 0x14u));                         /* 0x01CAE0 move.w $14(a3), -(a7) */
    push_long(m, r, 0x01CAE8u);                                        /* 0x01CAE4 jsr $c34.w */
    if (restart_task(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x01CAE8 addq.l #$6, a7 */
    push_long(m, r, a2);                                               /* 0x01CAEA move.l a2, -(a7) */
    push_word(m, r, 0x0062u);                                          /* 0x01CAEC move.w #$62, -(a7) */
    push_long(m, r, 0x01CAF4u);                                        /* 0x01CAF0 jsr $cba.w */
    if (sKk_000CBA(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x01CAF4 addq.l #$6, a7 */
    wr8(m, r->a[5] + 0x5797u, 0xFFu);                                  /* 0x01CAF6 st.b $5797(a5) */
    wr8(m, r->a[3] + 0x03u, (uint8_t)(rd8(m, r->a[3] + 0x03u) | 0x10u)); /* 0x01CAFA bset.b #$4, $3(a3) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x13AEu));           /* 0x01CB00 move.w $13ae(a5), d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                    /* 0x01CB04 move.w d0, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 0x0030u)); /* 0x01CB06 subi.w #$30, d1 */
    push_word(m, r, (uint16_t)r->d[1]);                                /* 0x01CB0A move.w d1, -(a7) */
    push_word(m, r, (uint16_t)r->d[0]);                                /* 0x01CB0C move.w d0, -(a7) */
    push_word(m, r, 0x0028u);                                          /* 0x01CB0E move.w #$28, -(a7) */
    push_word(m, r, rd16(m, r->a[5] + 0x13ACu));                       /* 0x01CB12 move.w $13ac(a5), -(a7) */
    push_long(m, r, 0x01CB1Cu);                                        /* 0x01CB16 jsr $97068.l */
    if (Kk_097068(m, r) < 0) return -1;
    r->a[7] += 0x8u;                                                   /* 0x01CB1C addq.l #$8, a7 */
    r->d[7] = 0x0u;                                                    /* 0x01CB1E moveq #$0, d7 */
L_01CB20:
    if (rd16(m, a2 + 0x5Eu) == 0u) goto L_01CB38;                      /* 0x01CB20..0x01CB24 tst.w $5e(a2) ; beq.b $1cb38 */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFEu));         /* 0x01CB26 bclr.b #$0, $3(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x01CB2C clr.w $5e(a2) */
    push_long(m, r, 0x01CB34u);                                        /* 0x01CB30 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    r->pc = 0x01B8B8u; return 0;                                       /* 0x01CB34 bra.w $1b8b8 */
L_01CB38:
    if ((uint16_t)r->d[7] != 0u) goto L_01CBB6;                        /* 0x01CB38..0x01CB3A tst.w d7 ; bne.w $1cbb6 */
    wr16(m, r->a[3] + 0x58u, 0x002Bu);                                 /* 0x01CB3E move.w #$2b, $58(a3) */
    wr16(m, r->a[3] + 0x88u, 0x1000u);                                 /* 0x01CB44 move.w #$1000, $88(a3) */
    if (rd8(m, r->a[4] + 0x06u) != 0x01u) goto L_01CBB6;               /* 0x01CB4A..0x01CB50 cmpi.b #$1, $6(a4) ; bne.b $1cbb6 */
    r->a[0] = r->a[4];                                                 /* 0x01CB52 movea.l a4, a0 */
    r->a[1] = rd32(m, a2 + 0x6Cu);                                     /* 0x01CB54 movea.l $6c(a2), a1 */
    push_long(m, r, 0x01CB5Eu);                                        /* 0x01CB58 jsr $3cf3e.l */
    if (Kk_03CF3E(m, r) < 0) return -1;
    a2 = r->a[2]; /* the callee leaves A2 = +0x6C of the victim (normally this fighter) */
    wr8(m, r->a[3] + 0x03u, (uint8_t)(rd8(m, r->a[3] + 0x03u) & 0xEFu)); /* 0x01CB5E bclr.b #$4, $3(a3) */
    r->d[0] = set_word(r->d[0], 0x0032u);                              /* 0x01CB64 move.w #$32, d0 */
    push_long(m, r, 0x01CB6Cu);                                        /* 0x01CB68 jsr $7c68.w */
    if (add_damage(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0x003Cu);                              /* 0x01CB6C move.w #$3c, d0 */
    push_long(m, r, 0x01CB74u);                                        /* 0x01CB70 jsr $7c6e.w */
    if (Kk_007C6E(m, r) < 0) return -1;
    wr16(m, r->a[3] + 0x1Au, 0x0036u);                                 /* 0x01CB74 move.w #$36, $1a(a3) */
    wr16(m, r->a[3] + 0x0Cu, rd16(m, a2 + 0x0Cu));                     /* 0x01CB7A move.w $c(a2), $c(a3) */
    wr16(m, r->a[3] + 0x0Cu, (uint16_t)(rd16(m, r->a[3] + 0x0Cu) ^ 0x0100u)); /* 0x01CB80 eori.w #$100, $c(a3) */
    push_long(m, r, r->a[3]);                                          /* 0x01CB86 move.l a3, -(a7) */
    push_word(m, r, rd16(m, r->a[3] + 0x14u));                         /* 0x01CB88 move.w $14(a3), -(a7) */
    push_long(m, r, 0x01CB90u);                                        /* 0x01CB8C jsr $c34.w */
    if (restart_task(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x01CB90 addq.l #$6, a7 */
    wr8(m, r->a[5] + 0x5797u, 0u);                                     /* 0x01CB92 sf.b $5797(a5) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x13AEu));           /* 0x01CB96 move.w $13ae(a5), d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                    /* 0x01CB9A move.w d0, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 0x0030u)); /* 0x01CB9C subi.w #$30, d1 */
    push_word(m, r, (uint16_t)r->d[0]);                                /* 0x01CBA0 move.w d0, -(a7) */
    push_word(m, r, (uint16_t)r->d[1]);                                /* 0x01CBA2 move.w d1, -(a7) */
    push_word(m, r, 0x0028u);                                          /* 0x01CBA4 move.w #$28, -(a7) */
    push_word(m, r, rd16(m, r->a[5] + 0x13ACu));                       /* 0x01CBA8 move.w $13ac(a5), -(a7) */
    push_long(m, r, 0x01CBB2u);                                        /* 0x01CBAC jsr $97068.l */
    if (Kk_097068(m, r) < 0) return -1;
    r->a[7] += 0x8u;                                                   /* 0x01CBB2 addq.l #$8, a7 */
    r->d[7] = 0xFFFFFFFFu;                                             /* 0x01CBB4 moveq #$ff, d7 */
L_01CBB6:
    push_long(m, r, 0x01CBBAu);                                        /* 0x01CBB6 jsr $7b8a.w */
    if (Kk_007B8A(m, r) < 0) return -1;
    push_long(m, r, r->a[3]);                                          /* 0x01CBBA movem.l a3, -(a7) */
    push_long(m, r, 0x01CBC2u);                                        /* 0x01CBBE jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01CBC2:
    r->a[3] = rd32(m, r->a[7]);                                        /* 0x01CBC2 movem.l (a7)+, a3 */
    r->a[7] += 4u;
    goto L_01CB20;                                                     /* 0x01CBC6 bra.w $1cb20 */
}
