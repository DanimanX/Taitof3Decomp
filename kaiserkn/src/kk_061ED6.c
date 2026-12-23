/* ROM 0x061ED6: ending cutscene 5 task script (texts 0x11-0x14): background, palettes, text writer 0x05C6D8, sprites; one yield per frame. */
#include "kk_auto.h"

static int yield_061ED6(const f3mem_t *m, f3regs_t *r, uint16_t frames, uint32_t resume)
{
    push_word(m, r, frames);
    push_long(m, r, resume);
    r->pc = 0x000A86u;
    return 0;
}

/* ROM 0x048196: update low nibble of 4x0xE0 words in GFX RAM 0x62B000 + (int16_t)(A5-0x7EF8) from each nibble of D0.w. */
static int sKk_048196(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7] - 12u;                                   /* 0x048196 movem.l d2-d4,-(a7) */
    uint32_t a0 = 0x0062B000u + (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x7EF8u); /* 0x04819C..0x0481A2 */
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d4w = 3u;                                             /* 0x04819A moveq #$3,d4 */

    r->a[7] = sp;
    wr32(m, sp + 0u, r->d[2]);
    wr32(m, sp + 4u, r->d[3]);
    wr32(m, sp + 8u, r->d[4]);

    for (;;) {
        d0w = (uint16_t)((d0w << 4) | (d0w >> 12));                /* 0x0481A6 rol.w #$4,d0 */
        d1w = d0w & 0x000Fu;                                       /* 0x0481A8..0x0481AA move.w d0,d1 ; andi.w #$f,d1 */
        if (d1w != 0u) {                                           /* 0x0481AE beq.b $481d0 */
            uint16_t d3w = 0x00DFu;                                /* 0x0481B8 move.w #$df,d3 */
            d1w |= (uint16_t)(rd16(m, a0) & 0xFFF0u);              /* 0x0481B0..0x0481B6 */
            for (;;) {
                wr16(m, a0, d1w);                                  /* 0x0481BC move.w d1,(a0)+ */
                a0 += 2u;
                d3w = (uint16_t)(d3w - 1u);                        /* 0x0481BE dbra d3,$481bc */
                if (d3w == 0xFFFFu) {
                    break;
                }
            }
            a0 += 0x40u;                                           /* 0x0481C2 lea.l $40(a0),a0 */
        } else {
            a0 += 0x0200u;                                         /* 0x0481D0 lea.l $200(a0),a0 */
        }
        d4w = (uint16_t)(d4w - 1u);                                /* 0x0481C6/0x0481D4 dbra d4,$481a6 */
        if (d4w == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->a[0] = a0;
    r->d[2] = rd32(m, sp + 0u);                                    /* 0x0481CA/0x0481D8 movem.l (a7)+,d2-d4 */
    r->d[3] = rd32(m, sp + 4u);
    r->d[4] = rd32(m, sp + 8u);
    r->a[7] = sp + 12u;
    r->a[7] += 4u;                                                 /* 0x0481CE/0x0481DC rts */
    return 0;
}

/* ROM 0x062264: draw ending sprite slot 0x0F (one-shot). */
static int sKk_062264(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x8000000Fu;                                         /* 0x062264 move.l #$8000000f,d0 */
    r->d[4] = 0u;                                                  /* 0x06226A moveq #$0,d4 */
    push_long(m, r, 0x00062272u);                                  /* 0x06226C jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                                 /* 0x062272 rts */
    return 0;
}

/* ROM 0x062274: draw ending sprite slot 0x10 (one-shot). */
static int sKk_062274(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x80010010u;                                         /* 0x062274 move.l #$80010010,d0 */
    r->d[4] = 0u;                                                  /* 0x06227A moveq #$0,d4 */
    push_long(m, r, 0x00062282u);                                  /* 0x06227C jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                                 /* 0x062282 rts */
    return 0;
}

int Kk_061ED6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x061ED6u: goto L_061ED6;
    case 0x061F5Eu: goto L_061F5E;
    case 0x061FC2u: goto L_061FC2;
    case 0x061FECu: goto L_061FEC;
    case 0x06201Au: goto L_06201A;
    case 0x06205Eu: goto L_06205E;
    case 0x062084u: goto L_062084;
    case 0x0620AAu: goto L_0620AA;
    case 0x0620EAu: goto L_0620EA;
    case 0x062118u: goto L_062118;
    case 0x06214Au: goto L_06214A;
    case 0x062184u: goto L_062184;
    case 0x0621BEu: goto L_0621BE;
    case 0x06220Cu: goto L_06220C;
    case 0x062232u: goto L_062232;
    case 0x06225Eu: goto L_06225E;
    case 0x061F9Au: goto L_061F9A;
    case 0x061FA4u: goto L_061FA4;
    case 0x062032u: goto L_062032;
    case 0x062040u: goto L_062040;
    case 0x0620C2u: goto L_0620C2;
    case 0x0620D0u: goto L_0620D0;
    case 0x0621E8u: goto L_0621E8;
    case 0x0621F2u: goto L_0621F2;
    default:
        return -1;
    }

L_061ED6:
    r->d[0] = set_word(r->d[0], 0x1356u);                          /* 0x061ED6 move.w #$1356,d0 */
    push_long(m, r, 0x00061EE0u);                                  /* 0x061EDA jsr $48196.l */
    if (sKk_048196(m, r) < 0)
        return -1;

    r->d[0] = set_word(r->d[0], 0x0003u);                          /* 0x061EE0 move.w #$3,d0 */
    push_long(m, r, 0x00061EEAu);                                  /* 0x061EE4 jsr $5fd28.l */
    if (Kk_05FD28(m, r) != 0)
        return -1;

    r->d[0] = set_word(r->d[0], 0x40E2u);                          /* 0x061EEA move.w #$40e2,d0 */
    push_long(m, r, 0x00061EF4u);                                  /* 0x061EEE jsr $4817c.l */
    if (Kk_04817C(m, r) != 0)
        return -1;

    r->d[0] = 0x1180001Fu;                                         /* 0x061EF4 move.l #$1180001f,d0 */
    r->a[0] = 0x000603D2u;                                         /* 0x061EFA lea.l $603d2(pc),a0 */
    push_long(m, r, 0x00061F04u);                                  /* 0x061EFE jsr $27fa.l */
    if (Kk_0027FA(m, r) != 0)
        return -1;

    r->a[0] = 0x000652F8u;                                         /* 0x061F04 lea.l $652f8.l,a0 */
    r->d[0] = set_word(r->d[0], 0x0000u);                          /* 0x061F0A move.w #$0,d0 */
    push_long(m, r, 0x00061F14u);                                  /* 0x061F0E jsr $65640.l */
    if (Kk_065640(m, r) != 0)
        return -1;

    r->d[0] = 1u;                                                  /* 0x061F14 moveq #$1,d0 */
    push_long(m, r, 0x00061F1Cu);                                  /* 0x061F16 jsr $65640.l */
    if (Kk_065640(m, r) != 0)
        return -1;

    wr16(m, a5 - 0x7ED4u, 0xFFF8u);                                /* 0x061F1C move.w #$fff8,-$7ed4(a5) */
    wr16(m, a5 + 0x677Eu, 0x0000u);                                /* 0x061F22 move.w #$0,$677e(a5) */
    wr16(m, a5 + 0x6782u, 0x0000u);                                /* 0x061F28 move.w #$0,$6782(a5) */

    r->d[0] = 0x0000000Fu;                                         /* 0x061F2E moveq #$f,d0 */
    r->d[4] = 0u;                                                  /* 0x061F30 moveq #$0,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;                     /* 0x061F32 move.b #$ff,d1 */
    push_long(m, r, 0x00061F3Cu);                                  /* 0x061F36 jsr $5fb48.l */
    if (Kk_05FB48(m, r) != 0)
        return -1;

    r->d[0] = 0x00010010u;                                         /* 0x061F3C move.l #$10010,d0 */
    r->d[4] = 0u;                                                  /* 0x061F42 moveq #$0,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;                     /* 0x061F44 move.b #$ff,d1 */
    push_long(m, r, 0x00061F4Eu);                                  /* 0x061F48 jsr $5fb48.l */
    if (Kk_05FB48(m, r) != 0)
        return -1;

L_061F4E:
    push_long(m, r, 0x00061F52u);                                  /* 0x061F4E jsr $62264(pc) */
    if (sKk_062264(m, r) < 0)
        return -1;
    push_long(m, r, 0x00061F56u);                                  /* 0x061F52 jsr $62274(pc) */
    if (sKk_062274(m, r) < 0)
        return -1;

    return yield_061ED6(m, r, 0x0001u, 0x00061F5Eu);               /* 0x061F56..0x061F5A */

L_061F5E:
    r->a[7] += 2u;                                                 /* 0x061F5E addq.l #$2,a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x40u) != 0u) goto L_061F4E;       /* 0x061F60 btst.b #$6,$67c2(a5) ; 0x061F66 bne.b $61f4e */
    r->d[0] = 0x0002000Du;                                         /* 0x061F68 move.l #$2000d,d0 */
    r->d[4] = 0x00u;                                               /* 0x061F6E moveq #$0,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;                     /* 0x061F70 move.b #$ff,d1 */
    push_long(m, r, 0x00061F7Au);                                  /* 0x061F74 jsr $5fb48.l */
    if (Kk_05FB48(m, r) < 0) return -1;
    r->d[0] = 0x00030011u;                                         /* 0x061F7A move.l #$30011,d0 */
    r->d[4] = 0x04u;                                               /* 0x061F80 moveq #$4,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;                     /* 0x061F82 move.b #$ff,d1 */
    push_long(m, r, 0x00061F8Cu);                                  /* 0x061F86 jsr $5fb48.l */
    if (Kk_05FB48(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0xFF11u);                          /* 0x061F8C move.w #$ff11,d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                          /* 0x061F90 move.w #$3,d1 */
    push_long(m, r, 0x00061F9Au);                                  /* 0x061F94 jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_061F9A:
    r->d[0] = set_word(r->d[0], 0x0011u);                          /* 0x061F9A move.w #$11,d0 */
    push_long(m, r, 0x00061FA4u);                                  /* 0x061F9E jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_061FA4:
    if ((int16_t)r->d[0] < 0) goto L_061FC8;                       /* 0x061FA4 tst.w d0 ; 0x061FA6 bmi.w $61fc8 */
    push_long(m, r, 0x00061FAEu);                                  /* 0x061FAA jsr $62264(pc) */
    if (sKk_062264(m, r) < 0) return -1;
    push_long(m, r, 0x00061FB2u);                                  /* 0x061FAE jsr $62274(pc) */
    if (sKk_062274(m, r) < 0) return -1;
    push_long(m, r, 0x00061FB6u);                                  /* 0x061FB2 jsr $62284(pc) */
    if (Kk_062284(m, r) < 0) return -1;
    push_long(m, r, 0x00061FBAu);                                  /* 0x061FB6 jsr $62298(pc) */
    if (Kk_062298(m, r) < 0) return -1;
    if (r->pc == 0x003E26u || r->pc == 0x003E30u) return 0;        /* the sprite routine reported an error and hangs */
    return yield_061ED6(m, r, 0x0001u, 0x00061FC2u);               /* 0x061FBA..0x061FBE move.w #$1,-(a7) ; jsr $a86 */
L_061FC2:
    r->a[7] += 2u;                                                 /* 0x061FC2 addq.l #$2,a7 */
    goto L_061F9A;                                                 /* 0x061FC4 bra.w $61f9a */
L_061FC8:
    r->d[0] = set_word(r->d[0], 0x0048u);                          /* 0x061FC8 move.w #$48,d0 */
L_061FCC:
    push_long(m, r, r->d[0]);                                      /* 0x061FCC movem.l d0,-(a7) */
    push_long(m, r, 0x00061FD4u);                                  /* 0x061FD0 jsr $62264(pc) */
    if (sKk_062264(m, r) < 0) return -1;
    push_long(m, r, 0x00061FD8u);                                  /* 0x061FD4 jsr $62274(pc) */
    if (sKk_062274(m, r) < 0) return -1;
    r->d[1] = set_word(r->d[1], 0x0001u);                          /* 0x061FD8 move.w #$1,d1 */
    push_long(m, r, 0x00061FE0u);                                  /* 0x061FDC jsr $62284(pc) */
    if (Kk_062284(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x061FE0 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    return yield_061ED6(m, r, 0x0001u, 0x00061FECu);               /* 0x061FE4..0x061FE8 move.w #$1,-(a7) ; jsr $a86 */
L_061FEC:
    r->a[7] += 2u;                                                 /* 0x061FEC addq.l #$2,a7 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));         /* 0x061FEE dbra d0,$61fcc */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_061FCC;
    push_long(m, r, 0x00064104u);                                  /* 0x061FF2 move.l #$64104,-(a7) */
    push_word(m, r, 0x002Bu);                                      /* 0x061FF8 move.w #$2b,-(a7) */
    push_long(m, r, 0x00062000u);                                  /* 0x061FFC jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;                                                 /* 0x062000 addq.l #$6,a7 */
L_062002:
    push_long(m, r, 0x00062006u);                                  /* 0x062002 jsr $62264(pc) */
    if (sKk_062264(m, r) < 0) return -1;
    push_long(m, r, 0x0006200Au);                                  /* 0x062006 jsr $62274(pc) */
    if (sKk_062274(m, r) < 0) return -1;
    r->d[1] = set_word(r->d[1], 0x0001u);                          /* 0x06200A move.w #$1,d1 */
    push_long(m, r, 0x00062012u);                                  /* 0x06200E jsr $62284(pc) */
    if (Kk_062284(m, r) < 0) return -1;
    return yield_061ED6(m, r, 0x0001u, 0x0006201Au);               /* 0x062012..0x062016 move.w #$1,-(a7) ; jsr $a86 */
L_06201A:
    r->a[7] += 2u;                                                 /* 0x06201A addq.l #$2,a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_062002;       /* 0x06201C btst.b #$5,$67c2(a5) ; 0x062022 bne.b $62002 */
    r->d[0] = set_word(r->d[0], 0xFF12u);                          /* 0x062024 move.w #$ff12,d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                          /* 0x062028 move.w #$3,d1 */
    push_long(m, r, 0x00062032u);                                  /* 0x06202C jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_062032:
    r->d[1] = set_word(r->d[1], 0xFFFFu);                          /* 0x062032 move.w #$ffff,d1 */
L_062036:
    r->d[0] = set_word(r->d[0], 0x0012u);                          /* 0x062036 move.w #$12,d0 */
    push_long(m, r, 0x00062040u);                                  /* 0x06203A jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_062040:
    if ((int16_t)r->d[0] < 0) goto L_062064;                       /* 0x062040 tst.w d0 ; 0x062042 bmi.w $62064 */
    push_long(m, r, 0x0006204Au);                                  /* 0x062046 jsr $62264(pc) */
    if (sKk_062264(m, r) < 0) return -1;
    push_long(m, r, 0x0006204Eu);                                  /* 0x06204A jsr $62274(pc) */
    if (sKk_062274(m, r) < 0) return -1;
    push_long(m, r, 0x00062052u);                                  /* 0x06204E jsr $62284(pc) */
    if (Kk_062284(m, r) < 0) return -1;
    push_long(m, r, 0x00062056u);                                  /* 0x062052 jsr $62298(pc) */
    if (Kk_062298(m, r) < 0) return -1;
    if (r->pc == 0x003E26u || r->pc == 0x003E30u) return 0;        /* the sprite routine reported an error and hangs */
    return yield_061ED6(m, r, 0x0001u, 0x0006205Eu);               /* 0x062056..0x06205A move.w #$1,-(a7) ; jsr $a86 */
L_06205E:
    r->a[7] += 2u;                                                 /* 0x06205E addq.l #$2,a7 */
    goto L_062036;                                                 /* 0x062060 bra.w $62036 */
L_062064:
    r->d[0] = set_word(r->d[0], 0x0040u);                          /* 0x062064 move.w #$40,d0 */
L_062068:
    push_long(m, r, r->d[0]);                                      /* 0x062068 movem.l d0,-(a7) */
    push_long(m, r, 0x00062070u);                                  /* 0x06206C jsr $62264(pc) */
    if (sKk_062264(m, r) < 0) return -1;
    push_long(m, r, 0x00062074u);                                  /* 0x062070 jsr $62298(pc) */
    if (Kk_062298(m, r) < 0) return -1;
    if (r->pc == 0x003E26u || r->pc == 0x003E30u) return 0;        /* the sprite routine reported an error and hangs */
    push_long(m, r, 0x00062078u);                                  /* 0x062074 jsr $62274(pc) */
    if (sKk_062274(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x062078 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    return yield_061ED6(m, r, 0x0001u, 0x00062084u);               /* 0x06207C..0x062080 move.w #$1,-(a7) ; jsr $a86 */
L_062084:
    r->a[7] += 2u;                                                 /* 0x062084 addq.l #$2,a7 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));         /* 0x062086 dbra d0,$62068 */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_062068;
    push_long(m, r, 0x00064104u);                                  /* 0x06208A move.l #$64104,-(a7) */
    push_word(m, r, 0x002Bu);                                      /* 0x062090 move.w #$2b,-(a7) */
    push_long(m, r, 0x00062098u);                                  /* 0x062094 jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;                                                 /* 0x062098 addq.l #$6,a7 */
L_06209A:
    push_long(m, r, 0x0006209Eu);                                  /* 0x06209A jsr $62264(pc) */
    if (sKk_062264(m, r) < 0) return -1;
    push_long(m, r, 0x000620A2u);                                  /* 0x06209E jsr $62274(pc) */
    if (sKk_062274(m, r) < 0) return -1;
    return yield_061ED6(m, r, 0x0001u, 0x000620AAu);               /* 0x0620A2..0x0620A6 move.w #$1,-(a7) ; jsr $a86 */
L_0620AA:
    r->a[7] += 2u;                                                 /* 0x0620AA addq.l #$2,a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_06209A;       /* 0x0620AC btst.b #$5,$67c2(a5) ; 0x0620B2 bne.b $6209a */
    r->d[0] = set_word(r->d[0], 0xFF13u);                          /* 0x0620B4 move.w #$ff13,d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                          /* 0x0620B8 move.w #$3,d1 */
    push_long(m, r, 0x000620C2u);                                  /* 0x0620BC jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_0620C2:
    r->d[1] = set_word(r->d[1], 0xFFFFu);                          /* 0x0620C2 move.w #$ffff,d1 */
L_0620C6:
    r->d[0] = set_word(r->d[0], 0x0013u);                          /* 0x0620C6 move.w #$13,d0 */
    push_long(m, r, 0x000620D0u);                                  /* 0x0620CA jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_0620D0:
    if ((int16_t)r->d[0] < 0) goto L_0620F0;                       /* 0x0620D0 tst.w d0 ; 0x0620D2 bmi.w $620f0 */
    push_long(m, r, 0x000620DAu);                                  /* 0x0620D6 jsr $62264(pc) */
    if (sKk_062264(m, r) < 0) return -1;
    push_long(m, r, 0x000620DEu);                                  /* 0x0620DA jsr $62274(pc) */
    if (sKk_062274(m, r) < 0) return -1;
    push_long(m, r, 0x000620E2u);                                  /* 0x0620DE jsr $62284(pc) */
    if (Kk_062284(m, r) < 0) return -1;
    return yield_061ED6(m, r, 0x0001u, 0x000620EAu);               /* 0x0620E2..0x0620E6 move.w #$1,-(a7) ; jsr $a86 */
L_0620EA:
    r->a[7] += 2u;                                                 /* 0x0620EA addq.l #$2,a7 */
    goto L_0620C6;                                                 /* 0x0620EC bra.w $620c6 */
L_0620F0:
    r->d[0] = set_word(r->d[0], 0x0040u);                          /* 0x0620F0 move.w #$40,d0 */
L_0620F4:
    push_long(m, r, r->d[0]);                                      /* 0x0620F4 movem.l d0,-(a7) */
    push_long(m, r, 0x000620FCu);                                  /* 0x0620F8 jsr $62264(pc) */
    if (sKk_062264(m, r) < 0) return -1;
    push_long(m, r, 0x00062100u);                                  /* 0x0620FC jsr $62298(pc) */
    if (Kk_062298(m, r) < 0) return -1;
    if (r->pc == 0x003E26u || r->pc == 0x003E30u) return 0;        /* the sprite routine reported an error and hangs */
    push_long(m, r, 0x00062104u);                                  /* 0x062100 jsr $62274(pc) */
    if (sKk_062274(m, r) < 0) return -1;
    r->d[1] = set_word(r->d[1], 0x0001u);                          /* 0x062104 move.w #$1,d1 */
    push_long(m, r, 0x0006210Cu);                                  /* 0x062108 jsr $62284(pc) */
    if (Kk_062284(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x06210C movem.l (a7)+,d0 */
    r->a[7] += 4u;
    return yield_061ED6(m, r, 0x0001u, 0x00062118u);               /* 0x062110..0x062114 move.w #$1,-(a7) ; jsr $a86 */
L_062118:
    r->a[7] += 2u;                                                 /* 0x062118 addq.l #$2,a7 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));         /* 0x06211A dbra d0,$620f4 */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_0620F4;
    push_long(m, r, 0x00064104u);                                  /* 0x06211E move.l #$64104,-(a7) */
    push_word(m, r, 0x002Bu);                                      /* 0x062124 move.w #$2b,-(a7) */
    push_long(m, r, 0x0006212Cu);                                  /* 0x062128 jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;                                                 /* 0x06212C addq.l #$6,a7 */
L_06212E:
    push_long(m, r, 0x00062132u);                                  /* 0x06212E jsr $62264(pc) */
    if (sKk_062264(m, r) < 0) return -1;
    push_long(m, r, 0x00062136u);                                  /* 0x062132 jsr $62298(pc) */
    if (Kk_062298(m, r) < 0) return -1;
    if (r->pc == 0x003E26u || r->pc == 0x003E30u) return 0;        /* the sprite routine reported an error and hangs */
    push_long(m, r, 0x0006213Au);                                  /* 0x062136 jsr $62274(pc) */
    if (sKk_062274(m, r) < 0) return -1;
    r->d[1] = set_word(r->d[1], 0x0001u);                          /* 0x06213A move.w #$1,d1 */
    push_long(m, r, 0x00062142u);                                  /* 0x06213E jsr $62284(pc) */
    if (Kk_062284(m, r) < 0) return -1;
    return yield_061ED6(m, r, 0x0001u, 0x0006214Au);               /* 0x062142..0x062146 move.w #$1,-(a7) ; jsr $a86 */
L_06214A:
    r->a[7] += 2u;                                                 /* 0x06214A addq.l #$2,a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_06212E;       /* 0x06214C btst.b #$5,$67c2(a5) ; 0x062152 bne.b $6212e */
    push_long(m, r, 0x0006415Cu);                                  /* 0x062154 move.l #$6415c,-(a7) */
    push_word(m, r, 0x002Bu);                                      /* 0x06215A move.w #$2b,-(a7) */
    push_long(m, r, 0x00062162u);                                  /* 0x06215E jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;                                                 /* 0x062162 addq.l #$6,a7 */
    push_long(m, r, 0x00064188u);                                  /* 0x062164 move.l #$64188,-(a7) */
    push_word(m, r, 0x002Bu);                                      /* 0x06216A move.w #$2b,-(a7) */
    push_long(m, r, 0x00062172u);                                  /* 0x06216E jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;                                                 /* 0x062172 addq.l #$6,a7 */
L_062174:
    push_long(m, r, 0x00062178u);                                  /* 0x062174 jsr $62264(pc) */
    if (sKk_062264(m, r) < 0) return -1;
    push_long(m, r, 0x0006217Cu);                                  /* 0x062178 jsr $62274(pc) */
    if (sKk_062274(m, r) < 0) return -1;
    return yield_061ED6(m, r, 0x0001u, 0x00062184u);               /* 0x06217C..0x062180 move.w #$1,-(a7) ; jsr $a86 */
L_062184:
    r->a[7] += 2u;                                                 /* 0x062184 addq.l #$2,a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_062174;       /* 0x062186 btst.b #$5,$67c2(a5) ; 0x06218C bne.b $62174 */
    r->a[0] = 0x000652F8u;                                         /* 0x06218E lea.l $652f8.l,a0 */
    r->d[0] = set_word(r->d[0], 0x8002u);                          /* 0x062194 move.w #$8002,d0 */
    push_long(m, r, 0x0006219Eu);                                  /* 0x062198 jsr $65640.l */
    if (Kk_065640(m, r) < 0) return -1;
    push_long(m, r, 0x000641BEu);                                  /* 0x06219E move.l #$641be,-(a7) */
    push_word(m, r, 0x002Bu);                                      /* 0x0621A4 move.w #$2b,-(a7) */
    push_long(m, r, 0x000621ACu);                                  /* 0x0621A8 jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;                                                 /* 0x0621AC addq.l #$6,a7 */
L_0621AE:
    push_long(m, r, 0x000621B2u);                                  /* 0x0621AE jsr $62264(pc) */
    if (sKk_062264(m, r) < 0) return -1;
    push_long(m, r, 0x000621B6u);                                  /* 0x0621B2 jsr $62274(pc) */
    if (sKk_062274(m, r) < 0) return -1;
    return yield_061ED6(m, r, 0x0001u, 0x000621BEu);               /* 0x0621B6..0x0621BA move.w #$1,-(a7) ; jsr $a86 */
L_0621BE:
    r->a[7] += 2u;                                                 /* 0x0621BE addq.l #$2,a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_0621AE;       /* 0x0621C0 btst.b #$5,$67c2(a5) ; 0x0621C6 bne.b $621ae */
    r->d[0] = 0x0002000Eu;                                         /* 0x0621C8 move.l #$2000e,d0 */
    r->d[4] = 0x00u;                                               /* 0x0621CE moveq #$0,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;                     /* 0x0621D0 move.b #$ff,d1 */
    push_long(m, r, 0x000621DAu);                                  /* 0x0621D4 jsr $5fb48.l */
    if (Kk_05FB48(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0xFF14u);                          /* 0x0621DA move.w #$ff14,d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                          /* 0x0621DE move.w #$3,d1 */
    push_long(m, r, 0x000621E8u);                                  /* 0x0621E2 jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_0621E8:
    r->d[0] = set_word(r->d[0], 0x0014u);                          /* 0x0621E8 move.w #$14,d0 */
    push_long(m, r, 0x000621F2u);                                  /* 0x0621EC jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_0621F2:
    if ((int16_t)r->d[0] < 0) goto L_062212;                       /* 0x0621F2 tst.w d0 ; 0x0621F4 bmi.w $62212 */
    push_long(m, r, 0x000621FCu);                                  /* 0x0621F8 jsr $62264(pc) */
    if (sKk_062264(m, r) < 0) return -1;
    push_long(m, r, 0x00062200u);                                  /* 0x0621FC jsr $62274(pc) */
    if (sKk_062274(m, r) < 0) return -1;
    push_long(m, r, 0x00062204u);                                  /* 0x062200 jsr $62284(pc) */
    if (Kk_062284(m, r) < 0) return -1;
    return yield_061ED6(m, r, 0x0001u, 0x0006220Cu);               /* 0x062204..0x062208 move.w #$1,-(a7) ; jsr $a86 */
L_06220C:
    r->a[7] += 2u;                                                 /* 0x06220C addq.l #$2,a7 */
    goto L_0621E8;                                                 /* 0x06220E bra.w $621e8 */
L_062212:
    r->d[0] = set_word(r->d[0], 0x0024u);                          /* 0x062212 move.w #$24,d0 */
L_062216:
    push_long(m, r, r->d[0]);                                      /* 0x062216 movem.l d0,-(a7) */
    push_long(m, r, 0x0006221Eu);                                  /* 0x06221A jsr $62264(pc) */
    if (sKk_062264(m, r) < 0) return -1;
    push_long(m, r, 0x00062222u);                                  /* 0x06221E jsr $62298(pc) */
    if (Kk_062298(m, r) < 0) return -1;
    if (r->pc == 0x003E26u || r->pc == 0x003E30u) return 0;        /* the sprite routine reported an error and hangs */
    push_long(m, r, 0x00062226u);                                  /* 0x062222 jsr $62274(pc) */
    if (sKk_062274(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x062226 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    return yield_061ED6(m, r, 0x0001u, 0x00062232u);               /* 0x06222A..0x06222E move.w #$1,-(a7) ; jsr $a86 */
L_062232:
    r->a[7] += 2u;                                                 /* 0x062232 addq.l #$2,a7 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));         /* 0x062234 dbra d0,$62216 */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_062216;
    push_long(m, r, 0x00064104u);                                  /* 0x062238 move.l #$64104,-(a7) */
    push_word(m, r, 0x002Bu);                                      /* 0x06223E move.w #$2b,-(a7) */
    push_long(m, r, 0x00062246u);                                  /* 0x062242 jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;                                                 /* 0x062246 addq.l #$6,a7 */
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) | 0x04u)); /* 0x062248 bset.b #$2,$67c2(a5) */
L_06224E:
    push_long(m, r, 0x00062252u);                                  /* 0x06224E jsr $62264(pc) */
    if (sKk_062264(m, r) < 0) return -1;
    push_long(m, r, 0x00062256u);                                  /* 0x062252 jsr $62274(pc) */
    if (sKk_062274(m, r) < 0) return -1;
    return yield_061ED6(m, r, 0x0001u, 0x0006225Eu);               /* 0x062256..0x06225A move.w #$1,-(a7) ; jsr $a86 */
L_06225E:
    r->a[7] += 2u;                                                 /* 0x06225E addq.l #$2,a7 */
    goto L_06224E;                                                 /* 0x062260 bra.w $6224e */
}
