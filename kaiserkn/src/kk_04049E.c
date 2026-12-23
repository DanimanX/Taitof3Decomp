/* ROM 0x04049E: initialize round-intro player flags/palettes and drive the intro sequence delays. */
#include "kk_auto.h"

static int yield_04049E(const f3mem_t *m, f3regs_t *r, uint16_t frames, uint32_t resume)
{
    push_word(m, r, frames);
    push_long(m, r, resume);
    r->pc = 0x000A86u;
    return 0;
}

/* ROM 0x04353C: save D2/D3, record player palette args, and yield one frame before uploading palettes. */
static int sKk_04353C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[3]);                                       /* 0x04353C movem.l d2-d3,-(a7) */
    push_long(m, r, r->d[2]);
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[0]);                /* 0x043540 move.w d0,d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[1]);                /* 0x043542 move.w d1,d3 */
    return yield_04049E(m, r, 0x0001u, 0x0004354Cu);               /* 0x043544..0x043548 */
}

/* ROM 0x040E46: queue a palette upload (0x0027FA). While all 16 DMA slots are used the task waits one frame and tries again: it
 * leaves with r->pc = 0x000A86 and goes on at 0x040E54. Otherwise r->pc = the return address. */
static int queue_040E46(const f3mem_t *m, f3regs_t *r)
{
    int free_slot = 0;
    for (uint32_t i = 0; i < 16u; i++)
        free_slot |= rd32(m, r->a[5] - 0x028Cu + i * 0x12u) == 0u;
    push_long(m, r, 0x00040E4Au);                                       /* 0x040E46 jsr $27fa.w */
    if (Kk_0027FA(m, r) < 0) return -1;
    if (!free_slot) {                                                   /* 0x040E4A beq.b $40e58 */
        push_word(m, r, 1u);                                            /* 0x040E4C move.w #$1, -(a7) */
        push_long(m, r, 0x00040E54u);                                   /* 0x040E50 jsr $a86.w */
        r->pc = 0x000A86u;
        return 0;
    }
    r->pc = rd32(m, r->a[7]);                                           /* 0x040E58 rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x03F374: kill task 0x15 and clear the per-round fighter timers. */
static int sKk_03F374(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 0x0015u);                                           /* 0x03F374 move.w #$15,-(a7) */
    push_long(m, r, 0x0003F37Cu); if (Kk_000B56(m, r) < 0) return -1;   /* 0x03F378 jsr $b56.w */
    r->a[7] += 2u;                                                      /* 0x03F37C addq.l #2,a7 */
    wr8(m, r->a[5] + 0x139Au, 0u);                                      /* 0x03F37E sf $139a(a5) */
    wr8(m, r->a[5] + 0x13A2u, 0u);                                      /* 0x03F382 sf $13a2(a5) */
    r->a[0] = r->a[5] + 0x31CCu;                                        /* 0x03F386 lea $31cc(a5),a0 */
    r->a[1] = r->a[5] + 0x33CCu;                                        /* 0x03F38A lea $33cc(a5),a1 */
    wr16(m, r->a[0] + 0xE4u, 0u);                                       /* 0x03F38E clr.w $e4(a0) */
    wr16(m, r->a[1] + 0xE4u, 0u);                                       /* 0x03F392 clr.w $e4(a1) */
    wr16(m, r->a[0] + 0xEAu, 0u);                                       /* 0x03F396 clr.w $ea(a0) */
    wr16(m, r->a[1] + 0xEAu, 0u);                                       /* 0x03F39A clr.w $ea(a1) */
    wr16(m, r->a[0] + 0xECu, 0u);                                       /* 0x03F39E clr.w $ec(a0) */
    wr16(m, r->a[1] + 0xECu, 0u);                                       /* 0x03F3A2 clr.w $ec(a1) */
    wr16(m, r->a[5] - 0x1E96u, 0u);                                     /* 0x03F3A6 clr.w -$1e96(a5) */
    wr16(m, r->a[5] - 0x1E90u, 0u);                                     /* 0x03F3AA clr.w -$1e90(a5) */
    r->a[7] += 4u; return 0;                                            /* 0x03F3AE rts */
}

/* ROM 0x026242: fill $E0 words at A0 + the display offset with D0.w. */
static int sKk_026242(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x7EF8u);  /* 0x026242 adda.w -$7ef8(a5),a0 */
    r->d[1] = set_word(r->d[1], 0x00DFu);                               /* 0x026246 move.w #$df,d1 */
L_02624A:
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                 /* 0x02624A move.w d0,(a0)+ */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));              /* 0x02624C dbra d1,$2624a */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_02624A;                    /* dbra taken */
    r->a[7] += 4u; return 0;                                            /* 0x026250 rts */
}

/* ROM 0x02612A: fill five line-RAM blocks from the shadow words, then yield (returns 1) */
static int sKk_02612A(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00626000u;                                              /* 0x02612A lea $626000.l,a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x40DAu));            /* 0x026130 move.w $40da(a5),d0 */
    push_long(m, r, 0x00026138u); if (sKk_026242(m, r) < 0) return -1;  /* 0x026134 jsr $26242(pc) */
    r->a[0] = 0x00626200u;                                              /* 0x026138 lea $626200.l,a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x40DCu));            /* 0x02613E move.w $40dc(a5),d0 */
    push_long(m, r, 0x00026146u); if (sKk_026242(m, r) < 0) return -1;  /* 0x026142 jsr $26242(pc) */
    r->a[0] = 0x00627200u;                                              /* 0x026146 lea $627200.l,a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x40DEu));            /* 0x02614C move.w $40de(a5),d0 */
    push_long(m, r, 0x00026154u); if (sKk_026242(m, r) < 0) return -1;  /* 0x026150 jsr $26242(pc) */
    r->a[0] = 0x00627400u;                                              /* 0x026154 lea $627400.l,a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x40E0u));            /* 0x02615A move.w $40e0(a5),d0 */
    push_long(m, r, 0x00026162u); if (sKk_026242(m, r) < 0) return -1;  /* 0x02615E jsr $26242(pc) */
    r->a[0] = 0x00627600u;                                              /* 0x026162 lea $627600.l,a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x40E2u));            /* 0x026168 move.w $40e2(a5),d0 */
    push_long(m, r, 0x00026170u); if (sKk_026242(m, r) < 0) return -1;  /* 0x02616C jsr $26242(pc) */
    push_word(m, r, 0x0001u);                                           /* 0x026170 move.w #$1,-(a7) */
    push_long(m, r, 0x00026178u); r->pc = 0x00000A86u; return 1; /* 0x026174 jsr $a86.w */
}

/* ROM 0x040902: ending variant; only its first yield is needed here (returns 1) */
static int sKk_040902(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 0x0002u);                                           /* 0x040902 move.w #$2,-(a7) */
    push_long(m, r, 0x0004090Au); r->pc = 0x00000A86u; return 1; /* 0x040906 jsr $a86.w */
}

int Kk_04049E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];

    switch (r->pc) {
    case 0x0408FAu: goto L_0408FA;
    case 0x0406ACu: goto L_0406AC;
    case 0x00040E54u:                                                   /* the frame of the wait for a DMA slot is over */
        r->a[7] += 2u;                                                  /* 0x040E54 addq.l #$2, a7 ; 0x040E56 bra.b $40e46 */
        if (queue_040E46(m, r) < 0) return -1;
        switch (r->pc) {
        case 0x0004060Au:
            return Kk_04049E(m, r);
        default:                                                        /* yielded, or $40e46 called from another place */
            return 0;
        }
    case 0x04049Eu: goto L_04049E;
    case 0x0404DEu: goto L_0404DE;
    case 0x00040902u: goto L_040902;
    case 0x0004090Au: goto L_04090A;
    case 0x00040958u: goto L_040958;
    case 0x00040972u: goto L_040972;
    case 0x0004098Cu: goto L_04098C;
    case 0x000409A6u: goto L_0409A6;
    case 0x00040A08u: goto L_040A08;
    case 0x00040A42u: goto L_040A42;
    case 0x00040A5Cu: goto L_040A5C;
    case 0x00040A64u: goto L_040A64;
    case 0x00040A6Cu: goto L_040A6C;
    case 0x00040A86u: goto L_040A86;
    case 0x00040AA0u: goto L_040AA0;
    case 0x00040AD4u: goto L_040AD4;
    case 0x00040AF6u: goto L_040AF6;
    case 0x0404F6u: goto L_0404F6;                                  /* region 1 only; the ROM region word 0x1FFFFE is 3 */
    case 0x04051Eu: goto L_04051E;
    case 0x04054Au: goto L_04054A;
    case 0x040564u: goto L_040564;
    case 0x040572u: goto L_040572;
    case 0x040582u: goto L_040582;
    case 0x04059Eu: goto L_04059E;
    case 0x0405AEu: goto L_0405AE;
    case 0x0405BCu: goto L_0405BC;
    case 0x0405D6u: goto L_0405D6;
    case 0x040612u: goto L_040612;
    case 0x040658u: goto L_040658;
    case 0x04068Eu: goto L_04068E;
    case 0x0406B4u: goto L_0406B4;
    case 0x0406C8u: goto L_0406C8;
    case 0x0406D2u: goto L_0406D2;
    case 0x0406E4u: goto L_0406E4;
    case 0x040742u: goto L_040742;
    case 0x04075Cu: goto L_04075C;
    case 0x040776u: goto L_040776;
    case 0x0407B8u: goto L_0407B8;
    case 0x0407E8u: goto L_0407E8;
    case 0x04081Eu: goto L_04081E;
    case 0x04082Eu: goto L_04082E;
    case 0x040850u: goto L_040850;
    case 0x04086Au: goto L_04086A;
    case 0x040884u: goto L_040884;
    case 0x04089Eu: goto L_04089E;
    case 0x0004060Au: goto L_04060A;
    default: return -1;
    }

L_04049E:
    {
        uint8_t b;
        b = ((rd8(m, a5 + 0x4558u) & 0x80u) != 0u) ? 0xFFu : 0x00u; /* 0x04049E..0x0404A2 */
        wr8(m, a2 + 0xE9u, b);
        b = ((rd8(m, a5 + 0x4559u) & 0x80u) != 0u) ? 0xFFu : 0x00u; /* 0x0404A6..0x0404AA */
        wr8(m, a3 + 0xE9u, b);

        b = ((rd8(m, a5 + 0x455Au) & 0x80u) != 0u) ? 0xFFu : 0x00u; /* 0x0404AE..0x0404B2 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x0001u)); /* 0x0404B4 andi.w #$1,d0 */
        wr16(m, a2 + 0xF0u, (uint16_t)r->d[0]);                     /* 0x0404B8 move.w d0,$f0(a2) */

        b = ((rd8(m, a5 + 0x455Bu) & 0x80u) != 0u) ? 0xFFu : 0x00u; /* 0x0404BC..0x0404C0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x0001u)); /* 0x0404C2 andi.w #$1,d0 */
        wr16(m, a3 + 0xF0u, (uint16_t)r->d[0]);                     /* 0x0404C6 move.w d0,$f0(a3) */

        r->d[0] = set_word(r->d[0], rd16(m, a2 + 0xF1u));           /* 0x0404CA move.w $f1(a2),d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0xE8u);     /* 0x0404CE move.b $e8(a2),d0 */
        r->d[1] = set_word(r->d[1], rd16(m, a3 + 0xF1u));           /* 0x0404D2 move.w $f1(a3),d1 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a3 + 0xE8u);     /* 0x0404D6 move.b $e8(a3),d1 */
    }
    push_long(m, r, 0x000404DEu);                                   /* 0x0404DA jsr $4353c(pc) */
    return sKk_04353C(m, r);

L_0404DE:
    if (rd8(m, r->a[5] + 0x45B7u) == 0u) goto L_040516;                 /* 0x0404DE tst.b $45b7(a5); 0x0404E2 beq $40516 */
    if (rd16(m, r->a[5] + 0x13A6u) != 0x0001u) goto L_040516;           /* 0x0404E4 cmpi.w #$1,$13a6(a5); 0x0404EA bne $40516 */
    if (rd16(m, 0x001FFFFEu) != 0x0001u) goto L_040516;                 /* 0x0404EC cmpi.w #$1,$1ffffe.l; 0x0404F4 bne $40516 */
L_0404F6:
    if ((int8_t)rd8(m, r->a[5] + 0x4558u) < 0) goto L_040502;           /* 0x0404F6 tst.b $4558(a5); 0x0404FA bmi $40502 */
    if ((int8_t)rd8(m, r->a[5] + 0x4559u) >= 0) goto L_040516;          /* 0x0404FC tst.b $4559(a5); 0x040500 bpl $40516 */
L_040502:
    wr8(m, r->a[5] + 0x45B8u, 0xFFu);                                   /* 0x040502 st $45b8(a5) */
    wr8(m, r->a[5] + 0x45B9u, 0xFFu);                                   /* 0x040506 st $45b9(a5) */
    wr16(m, r->a[5] + 0x40DAu, 0x025Du);                                /* 0x04050A move.w #$25d,$40da(a5) */
    wr16(m, r->a[5] + 0x40E0u, 0x2300u);                                /* 0x040510 move.w #$2300,$40e0(a5) */
L_040516:
    push_word(m, r, 0x0001u);                                           /* 0x040516 move.w #$1,-(a7) */
    push_long(m, r, 0x0004051Eu); r->pc = 0x00000A86u; return 0;        /* 0x04051A jsr $a86.w */
L_04051E:
    r->a[7] += 2u;                                                      /* 0x04051E addq.l #2,a7 */
    wr8(m, r->a[5] + 0x45B9u, 0u);                                      /* 0x040520 sf $45b9(a5) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[5] + 0x4558u);      /* 0x040524 move.b $4558(a5),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] | rd8(m, r->a[5] + 0x4559u)); /* 0x040528 or.b $4559(a5),d0 */
    if ((int8_t)(uint8_t)r->d[0] >= 0) goto L_040596;                   /* 0x04052C bpl $40596 */
    if (rd16(m, r->a[5] + 0x13A6u) != 0x000Cu) goto L_040596;           /* 0x04052E cmpi.w #$c,$13a6(a5); 0x040534 bne $40596 */
    wr16(m, r->a[5] + 0x40DAu, 0x025Du);                                /* 0x040536 move.w #$25d,$40da(a5) */
    wr16(m, r->a[5] + 0x40E0u, 0x2300u);                                /* 0x04053C move.w #$2300,$40e0(a5) */
    push_word(m, r, 0x0028u);                                           /* 0x040542 move.w #$28,-(a7) */
    push_long(m, r, 0x0004054Au); r->pc = 0x00000A86u; return 0;        /* 0x040546 jsr $a86.w */
L_04054A:
    r->a[7] += 2u;                                                      /* 0x04054A addq.l #2,a7 */
    push_long(m, r, 0x00041278u);                                       /* 0x04054C move.l #$41278,-(a7) */
    push_word(m, r, 0x000Au);                                           /* 0x040552 move.w #$a,-(a7) */
    push_long(m, r, 0x0004055Au); if (Kk_000C56(m, r) < 0) return -1;   /* 0x040556 jsr $c56.w */
    r->a[7] += 6u;                                                      /* 0x04055A addq.l #6,a7 */
    push_word(m, r, 0x0014u);                                           /* 0x04055C move.w #$14,-(a7) */
    push_long(m, r, 0x00040564u); r->pc = 0x00000A86u; return 0;        /* 0x040560 jsr $a86.w */
L_040564:
    r->a[7] += 2u;                                                      /* 0x040564 addq.l #2,a7 */
    wr8(m, r->a[5] + 0x4564u, 0xFFu);                                   /* 0x040566 st $4564(a5) */
    push_word(m, r, 0x000Au);                                           /* 0x04056A move.w #$a,-(a7) */
    push_long(m, r, 0x00040572u); r->pc = 0x00000A86u; return 0;        /* 0x04056E jsr $a86.w */
L_040572:
    r->a[7] += 2u;                                                      /* 0x040572 addq.l #2,a7 */
    wr8(m, r->a[5] + 0x4562u, 0x01u);                                   /* 0x040574 move.b #$1,$4562(a5) */
L_04057A:
    push_word(m, r, 0x0001u);                                           /* 0x04057A move.w #$1,-(a7) */
    push_long(m, r, 0x00040582u); r->pc = 0x00000A86u; return 0;        /* 0x04057E jsr $a86.w */
L_040582:
    r->a[7] += 2u;                                                      /* 0x040582 addq.l #2,a7 */
    if ((int16_t)rd16(m, r->a[5] + 0x4568u) > 1272) goto L_04057A;      /* 0x040584 cmpi.w #$4f8,$4568(a5); 0x04058A bgt $4057a */
    wr8(m, r->a[5] + 0x4563u, 0x01u);                                   /* 0x04058C move.b #$1,$4563(a5) */
    goto L_040650;                                                      /* 0x040592 bra $40650 */
L_040596:
    push_word(m, r, 0x0028u);                                           /* 0x040596 move.w #$28,-(a7) */
    push_long(m, r, 0x0004059Eu); r->pc = 0x00000A86u; return 0;        /* 0x04059A jsr $a86.w */
L_04059E:
    r->a[7] += 2u;                                                      /* 0x04059E addq.l #2,a7 */
    wr8(m, r->a[5] + 0x4562u, 0x01u);                                   /* 0x0405A0 move.b #$1,$4562(a5) */
    push_word(m, r, 0x0014u);                                           /* 0x0405A6 move.w #$14,-(a7) */
    push_long(m, r, 0x000405AEu); r->pc = 0x00000A86u; return 0;        /* 0x0405AA jsr $a86.w */
L_0405AE:
    r->a[7] += 2u;                                                      /* 0x0405AE addq.l #2,a7 */
    wr8(m, r->a[5] + 0x4564u, 0xFFu);                                   /* 0x0405B0 st $4564(a5) */
    push_word(m, r, 0x0009u);                                           /* 0x0405B4 move.w #$9,-(a7) */
    push_long(m, r, 0x000405BCu); r->pc = 0x00000A86u; return 0;        /* 0x0405B8 jsr $a86.w */
L_0405BC:
    r->a[7] += 2u;                                                      /* 0x0405BC addq.l #2,a7 */
    push_long(m, r, 0x00041520u);                                       /* 0x0405BE move.l #$41520,-(a7) */
    push_word(m, r, 0x000Au);                                           /* 0x0405C4 move.w #$a,-(a7) */
    push_long(m, r, 0x000405CCu); if (Kk_000C56(m, r) < 0) return -1;   /* 0x0405C8 jsr $c56.w */
    r->a[7] += 6u;                                                      /* 0x0405CC addq.l #6,a7 */
    push_word(m, r, 0x0001u);                                           /* 0x0405CE move.w #$1,-(a7) */
    push_long(m, r, 0x000405D6u); r->pc = 0x00000A86u; return 0;        /* 0x0405D2 jsr $a86.w */
L_0405D6:
    r->a[7] += 2u;                                                      /* 0x0405D6 addq.l #2,a7 */
    if (rd8(m, r->a[5] + 0x45B8u) != 0u) goto L_0405EE;                 /* 0x0405D8 tst.b $45b8(a5); 0x0405DC bne $405ee */
    push_long(m, r, 0x000413C8u);                                       /* 0x0405DE move.l #$413c8,-(a7) */
    push_word(m, r, 0x000Au);                                           /* 0x0405E4 move.w #$a,-(a7) */
    push_long(m, r, 0x000405ECu); if (Kk_000C56(m, r) < 0) return -1;   /* 0x0405E8 jsr $c56.w */
    r->a[7] += 6u;                                                      /* 0x0405EC addq.l #6,a7 */
L_0405EE:
    wr16(m, r->a[5] + 0x40E4u, 0xB002u);                                /* 0x0405EE move.w #$b002,$40e4(a5) */
    wr16(m, r->a[5] + 0x40DCu, 0x00FFu);                                /* 0x0405F4 move.w #$ff,$40dc(a5) */
    r->d[0] = 0x0740001Fu;                                              /* 0x0405FA move.l #$740001f,d0 */
    r->a[0] = 0x000A2E80u;                                              /* 0x040600 lea $a2e80.l,a0 */
    push_long(m, r, 0x0004060Au); if (queue_040E46(m, r) < 0) return -1; /* 0x040606 jsr $40e46(pc) */
    if (r->pc == 0x000A86u) return 0;
L_04060A:
    push_word(m, r, 0x0001u);                                           /* 0x04060A move.w #$1,-(a7) */
    push_long(m, r, 0x00040612u); r->pc = 0x00000A86u; return 0;        /* 0x04060E jsr $a86.w */
L_040612:
    r->a[7] += 2u;                                                      /* 0x040612 addq.l #2,a7 */
    if (rd8(m, r->a[5] + 0x45B8u) != 0u) goto L_040636;                 /* 0x040614 tst.b $45b8(a5); 0x040618 bne $40636 */
    push_word(m, r, 0xC474u);                                           /* 0x04061A move.w #$c474,-(a7) */
    push_long(m, r, 0x00610750u);                                       /* 0x04061E pea $610750.l */
    push_long(m, r, 0x0010A472u);                                       /* 0x040624 pea $10a472.l */
    push_long(m, r, 0x0004062Eu); if (Kk_003FBE(m, r) < 0) return -1;   /* 0x04062A jsr $3fbe.w */
    r->a[7] += 0x0000000Au;                                             /* 0x04062E adda.l #$a,a7 */
    goto L_040650;                                                      /* 0x040634 bra $40650 */
L_040636:
    push_word(m, r, 0xC420u);                                           /* 0x040636 move.w #$c420,-(a7) */
    push_long(m, r, 0x00610750u);                                       /* 0x04063A pea $610750.l */
    push_long(m, r, 0x0010779Cu);                                       /* 0x040640 pea $10779c.l */
    push_long(m, r, 0x0004064Au); if (Kk_003FBE(m, r) < 0) return -1;   /* 0x040646 jsr $3fbe.w */
    r->a[7] += 0x0000000Au;                                             /* 0x04064A adda.l #$a,a7 */
L_040650:
    push_word(m, r, 0x0001u);                                           /* 0x040650 move.w #$1,-(a7) */
    push_long(m, r, 0x00040658u); r->pc = 0x00000A86u; return 0;        /* 0x040654 jsr $a86.w */
L_040658:
    r->a[7] += 2u;                                                      /* 0x040658 addq.l #2,a7 */
    if (rd8(m, r->a[5] + 0x4562u) != 0x02u) goto L_040650;              /* 0x04065A cmpi.b #$2,$4562(a5); 0x040660 bne $40650 */
    r->d[7] = 7u;                                                       /* 0x040662 moveq #$7,d7 */
L_040664:
    r->d[6] = set_word(r->d[6], rd16(m, r->a[5] + 0x40DCu));            /* 0x040664 move.w $40dc(a5),d6 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] & 0xF0F0u)); /* 0x040668 andi.w #$f0f0,d6 */
    r->d[0] = 0x0000000Fu;                                              /* 0x04066C moveq #$f,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - (uint16_t)r->d[7])); /* 0x04066E sub.w d7,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 8));    /* 0x040670 lsl.w #8,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0F00u)); /* 0x040672 andi.w #$f00,d0 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] | (uint16_t)r->d[0])); /* 0x040676 or.w d0,d6 */
    r->d[0] = 7u;                                                       /* 0x040678 moveq #$7,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[7])); /* 0x04067A add.w d7,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x000Fu)); /* 0x04067C andi.w #$f,d0 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] | (uint16_t)r->d[0])); /* 0x040680 or.w d0,d6 */
    wr16(m, r->a[5] + 0x40DCu, (uint16_t)r->d[6]);                      /* 0x040682 move.w d6,$40dc(a5) */
    push_word(m, r, 0x0003u);                                           /* 0x040686 move.w #$3,-(a7) */
    push_long(m, r, 0x0004068Eu); r->pc = 0x00000A86u; return 0;        /* 0x04068A jsr $a86.w */
L_04068E:
    r->a[7] += 2u;                                                      /* 0x04068E addq.l #2,a7 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));              /* 0x040690 dbra d7,$40664 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_040664;                    /* dbra taken */
    wr8(m, r->a[5] + 0x4562u, 0x03u);                                   /* 0x040694 move.b #$3,$4562(a5) */
    if (rd8(m, r->a[5] + 0x4563u) != 0u) goto L_0408FA;                 /* 0x04069A tst.b $4563(a5); 0x04069E bne $408fa */
    if (rd8(m, r->a[5] + 0x45B8u) == 0u) goto L_0406AC;                 /* 0x0406A2 tst.b $45b8(a5); 0x0406A6 beq $406ac */
    push_long(m, r, 0x000406ACu); return sKk_040902(m, r) < 0 ? -1 : 0;  /* 0x0406A8 jsr $40902(pc) */
L_0406AC:
    push_word(m, r, 0x0014u);                                           /* 0x0406AC move.w #$14,-(a7) */
    push_long(m, r, 0x000406B4u); r->pc = 0x00000A86u; return 0;        /* 0x0406B0 jsr $a86.w */
L_0406B4:
    r->a[7] += 2u;                                                      /* 0x0406B4 addq.l #2,a7 */
    wr8(m, r->a[5] + 0x45B4u, 0xFFu);                                   /* 0x0406B6 st $45b4(a5) */
    push_long(m, r, 0x000406BEu); if (sKk_03F374(m, r) < 0) return -1;  /* 0x0406BA jsr $3f374(pc) */
    push_long(m, r, 0x000406C4u); if (Kk_0508A6(m, r) < 0) return -1;   /* 0x0406BE jsr $508a6.l */
    if (r->pc == 0x00000A86u) return 0;                             /* 0508A6 leaves 0xA86 when the task stops itself; not possible from this task */
    push_long(m, r, 0x000406C8u); r->pc = 0x0003F3B0u; return Kk_03F3B0(m, r); /* ends at the callee's own yield */   /* 0x0406C4 jsr $3f3b0(pc) */
L_0406C8:
    push_long(m, r, 0x000406CEu); if (Kk_050984(m, r) < 0) return -1;   /* 0x0406C8 jsr $50984.l */
    push_long(m, r, 0x000406D2u); r->pc = 0x0003F44Cu; return Kk_03F44C(m, r); /* ends at the callee's own yield */   /* 0x0406CE jsr $3f44c(pc) */
L_0406D2:
    push_word(m, r, 0x000Eu);                                           /* 0x0406D2 move.w #$e,-(a7) */
    push_long(m, r, 0x000406DAu);   /* 0x0406D6 jsr $b98.w */
    r->pc = 0x000B98u;
    if (Kk_000B98(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                      /* 0x0406DA addq.l #2,a7 */
    push_word(m, r, 0x0001u);                                           /* 0x0406DC move.w #$1,-(a7) */
    push_long(m, r, 0x000406E4u); r->pc = 0x00000A86u; return 0;        /* 0x0406E0 jsr $a86.w */
L_0406E4:
    r->a[7] += 2u;                                                      /* 0x0406E4 addq.l #2,a7 */
    push_word(m, r, 0x0006u);                                           /* 0x0406E6 move.w #$6,-(a7) */
    push_long(m, r, 0x000406EEu);   /* 0x0406EA jsr $b98.w */
    r->pc = 0x000B98u;
    if (Kk_000B98(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                      /* 0x0406EE addq.l #2,a7 */
    push_word(m, r, 0x0007u);                                           /* 0x0406F0 move.w #$7,-(a7) */
    push_long(m, r, 0x000406F8u);   /* 0x0406F4 jsr $b98.w */
    r->pc = 0x000B98u;
    if (Kk_000B98(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                      /* 0x0406F8 addq.l #2,a7 */
    wr16(m, r->a[5] + 0x3224u, 0x002Du);                                /* 0x0406FA move.w #$2d,$3224(a5) */
    wr16(m, r->a[5] + 0x31DEu, 0x007Cu);                                /* 0x040700 move.w #$7c,$31de(a5) */
    wr16(m, r->a[5] + 0x3424u, 0x002Du);                                /* 0x040706 move.w #$2d,$3424(a5) */
    wr16(m, r->a[5] + 0x33DEu, 0x007Eu);                                /* 0x04070C move.w #$7e,$33de(a5) */
    r->d[0] = set_word(r->d[0], 0x0010u);                               /* 0x040712 move.w #$10,d0 */
    wr16(m, r->a[5] + 0x31D0u, (uint16_t)(rd16(m, r->a[5] + 0x31D0u) + (uint16_t)r->d[0])); /* 0x040716 add.w d0,$31d0(a5) */
    wr16(m, r->a[5] + 0x33D0u, (uint16_t)(rd16(m, r->a[5] + 0x33D0u) - (uint16_t)r->d[0])); /* 0x04071A sub.w d0,$33d0(a5) */
    r->d[0] = set_word(r->d[0], 0x0020u);                               /* 0x04071E move.w #$20,d0 */
    wr16(m, r->a[5] + 0x31D4u, (uint16_t)(rd16(m, r->a[5] + 0x31D4u) + (uint16_t)r->d[0])); /* 0x040722 add.w d0,$31d4(a5) */
    wr16(m, r->a[5] + 0x33D4u, (uint16_t)(rd16(m, r->a[5] + 0x33D4u) + (uint16_t)r->d[0])); /* 0x040726 add.w d0,$33d4(a5) */
    push_long(m, r, 0x00040E92u);                                       /* 0x04072A move.l #$40e92,-(a7) */
    push_word(m, r, 0x000Au);                                           /* 0x040730 move.w #$a,-(a7) */
    push_long(m, r, 0x00040738u); if (Kk_000CDC(m, r) < 0) return -1;   /* 0x040734 jsr $cdc.w */
    r->a[7] += 6u;                                                      /* 0x040738 addq.l #6,a7 */
    push_word(m, r, 0x0087u);                                           /* 0x04073A move.w #$87,-(a7) */
    push_long(m, r, 0x00040742u); r->pc = 0x00000A86u; return 0;        /* 0x04073E jsr $a86.w */
L_040742:
    r->a[7] += 2u;                                                      /* 0x040742 addq.l #2,a7 */
    push_long(m, r, 0x00041204u);                                       /* 0x040744 move.l #$41204,-(a7) */
    push_word(m, r, 0x000Au);                                           /* 0x04074A move.w #$a,-(a7) */
    push_long(m, r, 0x00040752u); if (Kk_000CDC(m, r) < 0) return -1;   /* 0x04074E jsr $cdc.w */
    r->a[7] += 6u;                                                      /* 0x040752 addq.l #6,a7 */
    push_word(m, r, 0x001Eu);                                           /* 0x040754 move.w #$1e,-(a7) */
    push_long(m, r, 0x0004075Cu); r->pc = 0x00000A86u; return 0;        /* 0x040758 jsr $a86.w */
L_04075C:
    r->a[7] += 2u;                                                      /* 0x04075C addq.l #2,a7 */
    push_long(m, r, 0x00040EA4u);                                       /* 0x04075E move.l #$40ea4,-(a7) */
    push_word(m, r, 0x000Au);                                           /* 0x040764 move.w #$a,-(a7) */
    push_long(m, r, 0x0004076Cu); if (Kk_000CDC(m, r) < 0) return -1;   /* 0x040768 jsr $cdc.w */
    r->a[7] += 6u;                                                      /* 0x04076C addq.l #6,a7 */
    push_word(m, r, 0x0087u);                                           /* 0x04076E move.w #$87,-(a7) */
    push_long(m, r, 0x00040776u); r->pc = 0x00000A86u; return 0;        /* 0x040772 jsr $a86.w */
L_040776:
    r->a[7] += 2u;                                                      /* 0x040776 addq.l #2,a7 */
    if (rd8(m, r->a[5] + 0x32B4u) != 0x05u) goto L_040794;              /* 0x040778 cmpi.b #$5,$32b4(a5); 0x04077E bne $40794 */
    r->a[0] = rd32(m, r->a[5] + 0x31FCu);                               /* 0x040780 movea.l $31fc(a5),a0 */
    wr16(m, r->a[0] + 0x12u, 0x0074u);                                  /* 0x040784 move.w #$74,$12(a0) */
    r->a[0] = rd32(m, r->a[5] + 0x31F8u);                               /* 0x04078A movea.l $31f8(a5),a0 */
    wr16(m, r->a[0] + 0x12u, 0x0078u);                                  /* 0x04078E move.w #$78,$12(a0) */
L_040794:
    if (rd8(m, r->a[5] + 0x34B4u) != 0x05u) goto L_0407B0;              /* 0x040794 cmpi.b #$5,$34b4(a5); 0x04079A bne $407b0 */
    r->a[0] = rd32(m, r->a[5] + 0x33FCu);                               /* 0x04079C movea.l $33fc(a5),a0 */
    wr16(m, r->a[0] + 0x12u, 0x0076u);                                  /* 0x0407A0 move.w #$76,$12(a0) */
    r->a[0] = rd32(m, r->a[5] + 0x33F8u);                               /* 0x0407A6 movea.l $33f8(a5),a0 */
    wr16(m, r->a[0] + 0x12u, 0x007Au);                                  /* 0x0407AA move.w #$7a,$12(a0) */
L_0407B0:
    push_word(m, r, 0x0008u);                                           /* 0x0407B0 move.w #$8,-(a7) */
    push_long(m, r, 0x000407B8u); r->pc = 0x00000A86u; return 0;        /* 0x0407B4 jsr $a86.w */
L_0407B8:
    r->a[7] += 2u;                                                      /* 0x0407B8 addq.l #2,a7 */
    wr8(m, r->a[5] + 0x40E4u, 0xB0u);                                   /* 0x0407BA move.b #$b0,$40e4(a5) */
    wr8(m, r->a[5] + 0x40E8u, 0x70u);                                   /* 0x0407C0 move.b #$70,$40e8(a5) */
    if (rd8(m, r->a[5] + 0x45B8u) == 0u) goto L_0407DE;                 /* 0x0407C6 tst.b $45b8(a5); 0x0407CA beq $407de */
    wr16(m, r->a[5] + 0x40DAu, 0x029Fu);                                /* 0x0407CC move.w #$29f,$40da(a5) */
    wr16(m, r->a[5] + 0x40E0u, 0x3300u);                                /* 0x0407D2 move.w #$3300,$40e0(a5) */
    wr16(m, r->a[5] + 0x40DCu, 0x0FF0u);                                /* 0x0407D8 move.w #$ff0,$40dc(a5) */
L_0407DE:
    r->d[7] = 7u;                                                       /* 0x0407DE moveq #$7,d7 */
L_0407E0:
    push_word(m, r, 0x0002u);                                           /* 0x0407E0 move.w #$2,-(a7) */
    push_long(m, r, 0x000407E8u); r->pc = 0x00000A86u; return 0;        /* 0x0407E4 jsr $a86.w */
L_0407E8:
    r->a[7] += 2u;                                                      /* 0x0407E8 addq.l #2,a7 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[5] + 0x40DCu));            /* 0x0407EA move.w $40dc(a5),d6 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] & 0xF0F0u)); /* 0x0407EE andi.w #$f0f0,d6 */
    r->d[0] = 0x0000000Fu;                                              /* 0x0407F2 moveq #$f,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - (uint16_t)r->d[7])); /* 0x0407F4 sub.w d7,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x000Fu)); /* 0x0407F6 andi.w #$f,d0 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] | (uint16_t)r->d[0])); /* 0x0407FA or.w d0,d6 */
    r->d[0] = 7u;                                                       /* 0x0407FC moveq #$7,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[7])); /* 0x0407FE add.w d7,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 8));    /* 0x040800 lsl.w #8,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0F00u)); /* 0x040802 andi.w #$f00,d0 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] | (uint16_t)r->d[0])); /* 0x040806 or.w d0,d6 */
    wr16(m, r->a[5] + 0x40DCu, (uint16_t)r->d[6]);                      /* 0x040808 move.w d6,$40dc(a5) */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));              /* 0x04080C dbra d7,$407e0 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_0407E0;                    /* dbra taken */
    wr8(m, r->a[5] + 0x4562u, 0x20u);                                   /* 0x040810 move.b #$20,$4562(a5) */
    push_word(m, r, 0x0002u);                                           /* 0x040816 move.w #$2,-(a7) */
    push_long(m, r, 0x0004081Eu); r->pc = 0x00000A86u; return 0;        /* 0x04081A jsr $a86.w */
L_04081E:
    r->a[7] += 2u;                                                      /* 0x04081E addq.l #2,a7 */
    wr16(m, r->a[5] + 0x40DCu, 0x0FF0u);                                /* 0x040820 move.w #$ff0,$40dc(a5) */
    push_word(m, r, 0x0001u);                                           /* 0x040826 move.w #$1,-(a7) */
    push_long(m, r, 0x0004082Eu); r->pc = 0x00000A86u; return 0;        /* 0x04082A jsr $a86.w */
L_04082E:
    r->a[7] += 2u;                                                      /* 0x04082E addq.l #2,a7 */
    wr8(m, r->a[5] + 0x40E4u, 0xB0u);                                   /* 0x040830 move.b #$b0,$40e4(a5) */
    wr8(m, r->a[5] + 0x40E6u, 0x50u);                                   /* 0x040836 move.b #$50,$40e6(a5) */
    wr8(m, r->a[5] + 0x40E8u, 0x50u);                                   /* 0x04083C move.b #$50,$40e8(a5) */
    wr8(m, r->a[5] + 0x40EAu, 0x50u);                                   /* 0x040842 move.b #$50,$40ea(a5) */
    push_word(m, r, 0x0001u);                                           /* 0x040848 move.w #$1,-(a7) */
    push_long(m, r, 0x00040850u); r->pc = 0x00000A86u; return 0;        /* 0x04084C jsr $a86.w */
L_040850:
    r->a[7] += 2u;                                                      /* 0x040850 addq.l #2,a7 */
    r->a[0] = 0x00611000u;                                              /* 0x040852 lea $611000.l,a0 */
    r->d[1] = 0x00001000u;                                              /* 0x040858 move.l #$1000,d1 */
    push_long(m, r, 0x00040862u); if (Kk_001FC4(m, r) < 0) return -1;   /* 0x04085E jsr $1fc4.w */
    push_word(m, r, 0x0001u);                                           /* 0x040862 move.w #$1,-(a7) */
    push_long(m, r, 0x0004086Au); r->pc = 0x00000A86u; return 0;        /* 0x040866 jsr $a86.w */
L_04086A:
    r->a[7] += 2u;                                                      /* 0x04086A addq.l #2,a7 */
    r->a[0] = 0x00612000u;                                              /* 0x04086C lea $612000.l,a0 */
    r->d[1] = 0x00001000u;                                              /* 0x040872 move.l #$1000,d1 */
    push_long(m, r, 0x0004087Cu); if (Kk_001FC4(m, r) < 0) return -1;   /* 0x040878 jsr $1fc4.w */
    push_word(m, r, 0x0001u);                                           /* 0x04087C move.w #$1,-(a7) */
    push_long(m, r, 0x00040884u); r->pc = 0x00000A86u; return 0;        /* 0x040880 jsr $a86.w */
L_040884:
    r->a[7] += 2u;                                                      /* 0x040884 addq.l #2,a7 */
    r->a[0] = 0x00613000u;                                              /* 0x040886 lea $613000.l,a0 */
    r->d[1] = 0x00001000u;                                              /* 0x04088C move.l #$1000,d1 */
    push_long(m, r, 0x00040896u); if (Kk_001FC4(m, r) < 0) return -1;   /* 0x040892 jsr $1fc4.w */
    push_word(m, r, 0x0001u);                                           /* 0x040896 move.w #$1,-(a7) */
    push_long(m, r, 0x0004089Eu); r->pc = 0x00000A86u; return 0;        /* 0x04089A jsr $a86.w */
L_04089E:
    r->a[7] += 2u;                                                      /* 0x04089E addq.l #2,a7 */
    push_word(m, r, 0x000Au);                                           /* 0x0408A0 move.w #$a,-(a7) */
    push_long(m, r, 0x000408A8u);   /* 0x0408A4 jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                      /* 0x0408A8 addq.l #2,a7 */
    push_word(m, r, 0x0014u);                                           /* 0x0408AA move.w #$14,-(a7) */
    push_long(m, r, 0x000408B2u);   /* 0x0408AE jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                      /* 0x0408B2 addq.l #2,a7 */
    push_word(m, r, 0x0016u);                                           /* 0x0408B4 move.w #$16,-(a7) */
    push_long(m, r, 0x000408BCu);   /* 0x0408B8 jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                      /* 0x0408BC addq.l #2,a7 */
    wr16(m, r->a[5] + 0x40DAu, 0x025Du);                                /* 0x0408BE move.w #$25d,$40da(a5) */
    wr16(m, r->a[5] + 0x40DCu, 0x0FF0u);                                /* 0x0408C4 move.w #$ff0,$40dc(a5) */
    wr16(m, r->a[5] + 0x40DEu, 0x300Fu);                                /* 0x0408CA move.w #$300f,$40de(a5) */
    wr16(m, r->a[5] + 0x40E0u, 0x2300u);                                /* 0x0408D0 move.w #$2300,$40e0(a5) */
    wr16(m, r->a[5] + 0x40E2u, 0x37EBu);                                /* 0x0408D6 move.w #$37eb,$40e2(a5) */
    wr16(m, r->a[5] + 0x40E4u, 0xB00Cu);                                /* 0x0408DC move.w #$b00c,$40e4(a5) */
    wr16(m, r->a[5] + 0x40E6u, 0x7005u);                                /* 0x0408E2 move.w #$7005,$40e6(a5) */
    wr16(m, r->a[5] + 0x40E8u, 0x7009u);                                /* 0x0408E8 move.w #$7009,$40e8(a5) */
    wr16(m, r->a[5] + 0x40EAu, 0x7001u);                                /* 0x0408EE move.w #$7001,$40ea(a5) */
    push_long(m, r, 0x000408FAu); return sKk_02612A(m, r) < 0 ? -1 : 0;  /* 0x0408F4 jsr $2612a.l */
L_0408FA:
    wr8(m, r->a[5] + 0x455Eu, 0xFFu);                                   /* 0x0408FA st $455e(a5) */
    push_long(m, r, 0x00040902u); r->pc = 0x00000CFEu; return 0;        /* 0x0408FE jsr $cfe.w */
L_040902:                                                               /* entry of the next task */
    push_word(m, r, 0x0002u);                                           /* 0x040902 move.w #$2,-(a7) */
    push_long(m, r, 0x0004090Au); r->pc = 0x00000A86u; return 0;        /* 0x040906 jsr $a86.w */
L_04090A:
    r->a[7] += 2u;                                                      /* 0x04090A addq.l #2,a7 */
    push_word(m, r, 0x0003u);                                           /* 0x04090C move.w #$3,-(a7) */
    push_long(m, r, 0x00040914u);   /* 0x040910 jsr $b98.w */
    r->pc = 0x000B98u;
    if (Kk_000B98(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                      /* 0x040914 addq.l #2,a7 */
    push_word(m, r, 0x0016u);                                           /* 0x040916 move.w #$16,-(a7) */
    push_long(m, r, 0x0004091Eu);   /* 0x04091A jsr $b98.w */
    r->pc = 0x000B98u;
    if (Kk_000B98(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                      /* 0x04091E addq.l #2,a7 */
    push_word(m, r, 0x000Au);                                           /* 0x040920 move.w #$a,-(a7) */
    push_long(m, r, 0x00040928u);   /* 0x040924 jsr $b98.w */
    r->pc = 0x000B98u;
    if (Kk_000B98(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                      /* 0x040928 addq.l #2,a7 */
    r->a[0] = 0x00624400u;                                              /* 0x04092A lea $624400.l,a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x7EF8u);  /* 0x040930 adda.w -$7ef8(a5),a0 */
    r->a[2] = r->a[0] + 0x6000u;                                        /* 0x040934 lea $6000(a0),a2 */
    r->d[0] = 0u;                                                       /* 0x040938 moveq #$0,d0 */
    r->d[2] = 0x003F003Fu;                                              /* 0x04093A move.l #$3f003f,d2 */
    r->d[7] = set_word(r->d[7], 0x006Fu);                               /* 0x040940 move.w #$6f,d7 */
L_040944:
    wr32(m, r->a[0], r->d[0]); r->a[0] += 4u;                           /* 0x040944 move.l d0,(a0)+ */
    wr32(m, r->a[2], r->d[2]); r->a[2] += 4u;                           /* 0x040946 move.l d2,(a2)+ */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));              /* 0x040948 dbra d7,$40944 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_040944;                    /* dbra taken */
    push_long(m, r, 0x00040950u); if (Kk_00268E(m, r) < 0) return -1;   /* 0x04094C jsr $268e.w */
    push_word(m, r, 0x0001u);                                           /* 0x040950 move.w #$1,-(a7) */
    push_long(m, r, 0x00040958u); r->pc = 0x00000A86u; return 0;        /* 0x040954 jsr $a86.w */
L_040958:
    r->a[7] += 2u;                                                      /* 0x040958 addq.l #2,a7 */
    r->a[0] = 0x00611000u;                                              /* 0x04095A lea $611000.l,a0 */
    r->d[1] = 0x00001000u;                                              /* 0x040960 move.l #$1000,d1 */
    push_long(m, r, 0x0004096Au); if (Kk_001FC4(m, r) < 0) return -1;   /* 0x040966 jsr $1fc4.w */
    push_word(m, r, 0x0001u);                                           /* 0x04096A move.w #$1,-(a7) */
    push_long(m, r, 0x00040972u); r->pc = 0x00000A86u; return 0;        /* 0x04096E jsr $a86.w */
L_040972:
    r->a[7] += 2u;                                                      /* 0x040972 addq.l #2,a7 */
    r->a[0] = 0x00612000u;                                              /* 0x040974 lea $612000.l,a0 */
    r->d[1] = 0x00001000u;                                              /* 0x04097A move.l #$1000,d1 */
    push_long(m, r, 0x00040984u); if (Kk_001FC4(m, r) < 0) return -1;   /* 0x040980 jsr $1fc4.w */
    push_word(m, r, 0x0001u);                                           /* 0x040984 move.w #$1,-(a7) */
    push_long(m, r, 0x0004098Cu); r->pc = 0x00000A86u; return 0;        /* 0x040988 jsr $a86.w */
L_04098C:
    r->a[7] += 2u;                                                      /* 0x04098C addq.l #2,a7 */
    r->a[0] = 0x00613000u;                                              /* 0x04098E lea $613000.l,a0 */
    r->d[1] = 0x00001000u;                                              /* 0x040994 move.l #$1000,d1 */
    push_long(m, r, 0x0004099Eu); if (Kk_001FC4(m, r) < 0) return -1;   /* 0x04099A jsr $1fc4.w */
    push_word(m, r, 0x0001u);                                           /* 0x04099E move.w #$1,-(a7) */
    push_long(m, r, 0x000409A6u); r->pc = 0x00000A86u; return 0;        /* 0x0409A2 jsr $a86.w */
L_0409A6:
    r->a[7] += 2u;                                                      /* 0x0409A6 addq.l #2,a7 */
    push_word(m, r, rd16(m, r->a[5] + 0x40DAu));                        /* 0x0409A8 move.w $40da(a5),-(a7) */
    push_word(m, r, rd16(m, r->a[5] + 0x40DCu));                        /* 0x0409AC move.w $40dc(a5),-(a7) */
    push_word(m, r, rd16(m, r->a[5] + 0x40DEu));                        /* 0x0409B0 move.w $40de(a5),-(a7) */
    push_word(m, r, rd16(m, r->a[5] + 0x40E0u));                        /* 0x0409B4 move.w $40e0(a5),-(a7) */
    push_word(m, r, rd16(m, r->a[5] + 0x40E2u));                        /* 0x0409B8 move.w $40e2(a5),-(a7) */
    push_word(m, r, rd16(m, r->a[5] + 0x40E4u));                        /* 0x0409BC move.w $40e4(a5),-(a7) */
    push_word(m, r, rd16(m, r->a[5] + 0x40E6u));                        /* 0x0409C0 move.w $40e6(a5),-(a7) */
    push_word(m, r, rd16(m, r->a[5] + 0x40E8u));                        /* 0x0409C4 move.w $40e8(a5),-(a7) */
    push_word(m, r, rd16(m, r->a[5] + 0x40EAu));                        /* 0x0409C8 move.w $40ea(a5),-(a7) */
    wr16(m, r->a[5] + 0x40DAu, 0x025Du);                                /* 0x0409CC move.w #$25d,$40da(a5) */
    wr16(m, r->a[5] + 0x40DCu, 0x00F0u);                                /* 0x0409D2 move.w #$f0,$40dc(a5) */
    wr16(m, r->a[5] + 0x40DEu, 0x300Fu);                                /* 0x0409D8 move.w #$300f,$40de(a5) */
    wr16(m, r->a[5] + 0x40E0u, 0x2300u);                                /* 0x0409DE move.w #$2300,$40e0(a5) */
    wr16(m, r->a[5] + 0x40E2u, 0x37EBu);                                /* 0x0409E4 move.w #$37eb,$40e2(a5) */
    wr16(m, r->a[5] + 0x40E4u, 0x700Cu);                                /* 0x0409EA move.w #$700c,$40e4(a5) */
    wr16(m, r->a[5] + 0x40E6u, 0x7005u);                                /* 0x0409F0 move.w #$7005,$40e6(a5) */
    wr16(m, r->a[5] + 0x40E8u, 0x7009u);                                /* 0x0409F6 move.w #$7009,$40e8(a5) */
    wr16(m, r->a[5] + 0x40EAu, 0x7001u);                                /* 0x0409FC move.w #$7001,$40ea(a5) */
    push_long(m, r, 0x00040A08u); return sKk_02612A(m, r) < 0 ? -1 : 0;    /* 0x040A02 jsr $2612a.l */
L_040A08:
    push_word(m, r, 0xC620u);                                           /* 0x040A08 move.w #$c620,-(a7) */
    push_long(m, r, 0x00612750u);                                       /* 0x040A0C pea $612750.l */
    push_long(m, r, 0x0010779Cu);                                       /* 0x040A12 pea $10779c.l */
    push_long(m, r, 0x00040A1Cu); if (Kk_003FBE(m, r) < 0) return -1;   /* 0x040A18 jsr $3fbe.w */
    r->a[7] += 0x0000000Au;                                             /* 0x040A1C adda.l #$a,a7 */
    r->a[0] = 0x00612080u;                                              /* 0x040A22 lea $612080.l,a0 */
    r->d[2] = 0x00000013u;                                              /* 0x040A28 moveq #$13,d2 */
    r->d[1] = set_word(r->d[1], 0xFDFFu);                               /* 0x040A2A move.w #$fdff,d1 */
L_040A2E:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                      /* 0x040A2E move.w (a0),d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & (uint16_t)r->d[1])); /* 0x040A30 and.w d1,d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]);                                /* 0x040A32 move.w d0,(a0) */
    r->a[0] += 4u;                                                      /* 0x040A34 addq.l #4,a0 */
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - 1u));              /* 0x040A36 dbra d2,$40a2e */
    if ((uint16_t)r->d[2] != 0xFFFFu) goto L_040A2E;                    /* dbra taken */
    push_word(m, r, 0x0001u);                                           /* 0x040A3A move.w #$1,-(a7) */
    push_long(m, r, 0x00040A42u); r->pc = 0x00000A86u; return 0;        /* 0x040A3E jsr $a86.w */
L_040A42:
    r->a[7] += 2u;                                                      /* 0x040A42 addq.l #2,a7 */
    r->a[0] = 0x00610000u;                                              /* 0x040A44 lea $610000.l,a0 */
    r->d[1] = 0x00001000u;                                              /* 0x040A4A move.l #$1000,d1 */
    push_long(m, r, 0x00040A54u); if (Kk_001FC4(m, r) < 0) return -1;   /* 0x040A50 jsr $1fc4.w */
    push_word(m, r, 0x0001u);                                           /* 0x040A54 move.w #$1,-(a7) */
    push_long(m, r, 0x00040A5Cu); r->pc = 0x00000A86u; return 0;        /* 0x040A58 jsr $a86.w */
L_040A5C:
    r->a[7] += 2u;                                                      /* 0x040A5C addq.l #2,a7 */
    push_long(m, r, 0x00040A64u); r->pc = 0x00064D44u; return 0;    /* 0x040A5E jsr $64d44.l */
L_040A64:
    push_word(m, r, 0x0001u);                                           /* 0x040A64 move.w #$1,-(a7) */
    push_long(m, r, 0x00040A6Cu); r->pc = 0x00000A86u; return 0;        /* 0x040A68 jsr $a86.w */
L_040A6C:
    r->a[7] += 2u;                                                      /* 0x040A6C addq.l #2,a7 */
    r->a[0] = 0x00610000u;                                              /* 0x040A6E lea $610000.l,a0 */
    r->d[1] = 0x00001000u;                                              /* 0x040A74 move.l #$1000,d1 */
    push_long(m, r, 0x00040A7Eu); if (Kk_001FC4(m, r) < 0) return -1;   /* 0x040A7A jsr $1fc4.w */
    push_word(m, r, 0x0001u);                                           /* 0x040A7E move.w #$1,-(a7) */
    push_long(m, r, 0x00040A86u); r->pc = 0x00000A86u; return 0;        /* 0x040A82 jsr $a86.w */
L_040A86:
    r->a[7] += 2u;                                                      /* 0x040A86 addq.l #2,a7 */
    r->a[0] = 0x00611000u;                                              /* 0x040A88 lea $611000.l,a0 */
    r->d[1] = 0x00001000u;                                              /* 0x040A8E move.l #$1000,d1 */
    push_long(m, r, 0x00040A98u); if (Kk_001FC4(m, r) < 0) return -1;   /* 0x040A94 jsr $1fc4.w */
    push_word(m, r, 0x0001u);                                           /* 0x040A98 move.w #$1,-(a7) */
    push_long(m, r, 0x00040AA0u); r->pc = 0x00000A86u; return 0;        /* 0x040A9C jsr $a86.w */
L_040AA0:
    r->a[7] += 2u;                                                      /* 0x040AA0 addq.l #2,a7 */
    r->a[0] = 0x00613000u;                                              /* 0x040AA2 lea $613000.l,a0 */
    r->d[1] = 0x00001000u;                                              /* 0x040AA8 move.l #$1000,d1 */
    push_long(m, r, 0x00040AB2u); if (Kk_001FC4(m, r) < 0) return -1;   /* 0x040AAE jsr $1fc4.w */
    r->d[0] = 0x00FF00FFu;                                              /* 0x040AB2 move.l #$ff00ff,d0 */
    r->d[1] = set_word(r->d[1], 0x006Fu);                               /* 0x040AB8 move.w #$6f,d1 */
    r->a[0] = 0x00626200u;                                              /* 0x040ABC lea $626200.l,a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x7EF8u);  /* 0x040AC2 adda.w -$7ef8(a5),a0 */
L_040AC6:
    wr32(m, r->a[0], r->d[0]); r->a[0] += 4u;                           /* 0x040AC6 move.l d0,(a0)+ */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));              /* 0x040AC8 dbra d1,$40ac6 */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_040AC6;                    /* dbra taken */
    push_word(m, r, 0x0001u);                                           /* 0x040ACC move.w #$1,-(a7) */
    push_long(m, r, 0x00040AD4u); r->pc = 0x00000A86u; return 0;        /* 0x040AD0 jsr $a86.w */
L_040AD4:
    r->a[7] += 2u;                                                      /* 0x040AD4 addq.l #2,a7 */
    r->d[0] = set_word(r->d[0], 0x7009u);                               /* 0x040AD6 move.w #$7009,d0 */
    r->d[1] = set_word(r->d[1], 0x00DFu);                               /* 0x040ADA move.w #$df,d1 */
    r->a[0] = 0x0062B400u;                                              /* 0x040ADE lea $62b400.l,a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x7EF8u);  /* 0x040AE4 adda.w -$7ef8(a5),a0 */
L_040AE8:
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                 /* 0x040AE8 move.w d0,(a0)+ */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));              /* 0x040AEA dbra d1,$40ae8 */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_040AE8;                    /* dbra taken */
    push_word(m, r, 0x0001u);                                           /* 0x040AEE move.w #$1,-(a7) */
    push_long(m, r, 0x00040AF6u); r->pc = 0x00000A86u; return 0;        /* 0x040AF2 jsr $a86.w */
L_040AF6:
    r->a[7] += 2u;                                                      /* 0x040AF6 addq.l #2,a7 */
    r->pc = 0x00040AF8u;
    return Kk_040AF8(m, r);                                              /* falls into 0x040AF8 */
}
