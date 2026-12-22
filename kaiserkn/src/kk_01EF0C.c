/* ROM 0x01EF0C: two tasks of the effect of move 0x35 of the fighter A2. 0x01EF0C: tile script 0x01EEFC at the fighter. 0x01EFD8: 0x20 sparks
 * (0x16 bytes each at A5+0x3C2E) that move and fade, renewed 0x2F times, drawn while they are near the start point. */
#include "kk_auto.h"

/* DATA 0x01EEFC-0x01EF0B: tile script of 0x01EF0C (lea at 01EF20): 3 longs frames.w, tile.w and a 0 */

/* ROM 0x000DCE: add 0xC0 to D0.b (90-degree phase shift) and fall through to Kk_000DD2. */
static int sub_000DCE(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] + 0xC0u);    /* 0x000DCE addi.b #$c0, d0 */
    return Kk_000DD2(m, r);
}

/* ROM 0x01EF48: new spark at A6: random start near the centre, turned by the angle A5+0x3C2C; one spark less in the high word of D6. */
static int sub_01EF48(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    push_long(m, r, 0x0001EF4Cu);                                      /* 0x01EF48 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[2] = (r->d[0] >> 13) & 7u;                                    /* 0x01EF4C bfextu d0{16:3}, d2 */
    r->d[3] = (r->d[0] >> 8) & 0x1Fu;                                  /* 0x01EF50 bfextu d0{19:5}, d3 */
    r->d[0] = (r->d[0] >> 5) & 7u;                                     /* 0x01EF54 bfextu d0{24:3}, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0AF9u)); /* 0x01EF58 addi.w #$af9, d0 */
    wr16(m, r->a[6], (uint16_t)r->d[0]);                               /* 0x01EF5C move.w d0, (a6) */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]);                    /* 0x01EF5E move.w d2, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[3])); /* 0x01EF60 add.w d3, d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                       /* 0x01EF62 swap d0 */
    r->d[0] = set_word(r->d[0], 0u);                                   /* 0x01EF64 clr.w d0 */
    {                                                                  /* 0x01EF66 divs.w #$5000, d0 */
        const int32_t n = (int32_t)r->d[0], q = n / 20480;
        if (q == (int16_t)q) r->d[0] = ((uint32_t)(n % 20480) << 16) | (uint16_t)q;
    }
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0200u)); /* 0x01EF6A addi.w #$200, d0 */
    wr16(m, r->a[6] + 0x14u, (uint16_t)r->d[0]);                       /* 0x01EF6E move.w d0, $14(a6) */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x0004u)); /* 0x01EF72 addq.w #$4, d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 0x0020u)); /* 0x01EF74 addi.w #$20, d3 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x3C2Cu));                /* 0x01EF78 move.w $3c2c(a5), d0 */
    push_long(m, r, 0x0001EF80u);                                      /* 0x01EF7C jsr $dd2.w */
    if (Kk_000DD2(m, r) < 0) return -1;
    r->d[2] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)r->d[2]); /* 0x01EF80 muls.w d0, d2 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x3C2Cu));                /* 0x01EF82 move.w $3c2c(a5), d0 */
    push_long(m, r, 0x0001EF8Au);                                      /* 0x01EF86 jsr $dce.w */
    if (sub_000DCE(m, r) < 0) return -1;
    r->d[3] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)r->d[3]); /* 0x01EF8A muls.w d0, d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[2])); /* 0x01EF8C add.w d2, d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[3])); /* 0x01EF8E add.w d3, d3 */
    wr16(m, a5 + 0x3C2Cu, (uint16_t)(rd16(m, a5 + 0x3C2Cu) + 0x0013u)); /* 0x01EF90 addi.w #$13, $3c2c(a5) */
    r->d[2] = (r->d[2] >> 16) | (r->d[2] << 16);                       /* 0x01EF96 swap d2 */
    r->d[3] = (r->d[3] >> 16) | (r->d[3] << 16);                       /* 0x01EF98 swap d3 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]);                    /* 0x01EF9A move.w d2, d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[3]);                    /* 0x01EF9C move.w d3, d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 2));   /* 0x01EF9E asl.w #$2, d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] << 2));   /* 0x01EFA0 asl.w #$2, d1 */
    r->d[0] = (uint32_t)((int32_t)16384 * (int32_t)(int16_t)r->d[0]);  /* 0x01EFA2 muls.w #$4000, d0 */
    r->d[1] = (uint32_t)((int32_t)3584 * (int32_t)(int16_t)r->d[1]);   /* 0x01EFA6 muls.w #$e00, d1 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + rd16(m, a5 + 0x3C28u))); /* 0x01EFAA add.w $3c28(a5), d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + rd16(m, a5 + 0x3C2Au))); /* 0x01EFAE add.w $3c2a(a5), d3 */
    r->d[2] = (r->d[2] >> 16) | (r->d[2] << 16);                       /* 0x01EFB2 swap d2 */
    r->d[3] = (r->d[3] >> 16) | (r->d[3] << 16);                       /* 0x01EFB4 swap d3 */
    r->d[2] = set_word(r->d[2], 0u);                                   /* 0x01EFB6 clr.w d2 */
    r->d[3] = set_word(r->d[3], 0u);                                   /* 0x01EFB8 clr.w d3 */
    wr32(m, r->a[6] + 0xCu, r->d[0]);                                  /* 0x01EFBA move.l d0, $c(a6) */
    wr32(m, r->a[6] + 0x10u, r->d[1]);                                 /* 0x01EFBE move.l d1, $10(a6) */
    wr32(m, r->a[6] + 0x4u, r->d[2]);                                  /* 0x01EFC2 move.l d2, $4(a6) */
    wr32(m, r->a[6] + 0x8u, r->d[3]);                                  /* 0x01EFC6 move.l d3, $8(a6) */
    wr16(m, r->a[6] + 0x2u, 0x8080u);                                  /* 0x01EFCA move.w #$8080, $2(a6) */
    r->d[6] = (r->d[6] >> 16) | (r->d[6] << 16);                       /* 0x01EFD0 swap d6 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] - 0x0001u)); /* 0x01EFD2 subq.w #$1, d6 */
    r->d[6] = (r->d[6] >> 16) | (r->d[6] << 16);                       /* 0x01EFD4 swap d6 */
    r->a[7] += 4u;                                                     /* 0x01EFD6 rts  */
    return 0;
}

int Kk_01EF0C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x0001EF0Cu: goto L_01EF0C;
    case 0x0001EF2Eu: goto L_01EF2E;
    case 0x0001EF38u: goto L_01EF38;
    case 0x0001EFD8u: goto L_01EFD8;
    case 0x0001F018u: goto L_01F018;
    case 0x0001F02Au: goto L_01F02A;
    case 0x0001F0B8u: goto L_01F0B8;
    default: return -1;
    }

L_01EF0C:
    r->a[2] = rd32(m, r->a[7]);                                        /* 0x01EF0C movea.l (a7)+, a2 */
    r->a[7] += 4u;
    r->d[2] = rd32(m, r->a[2] + 0x4u);                                 /* 0x01EF0E move.l $4(a2), d2 */
    r->d[3] = rd32(m, r->a[2] + 0x8u);                                 /* 0x01EF12 move.l $8(a2), d3 */
    r->d[4] = 0x7Fu;                                                   /* 0x01EF16 moveq #$7f, d4 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[2] + 0xCu));              /* 0x01EF18 move.w $c(a2), d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | 0x6Au;                         /* 0x01EF1C move.b #$6a, d5 */
    r->a[6] = 0x0001EEFCu;                                             /* 0x01EF20 lea.l $1eefc(pc), a6 */
    r->d[6] = rd32(m, r->a[6]);                                        /* 0x01EF24 move.l (a6)+, d6 */
    r->a[6] += 4u;
L_01EF26:
    push_word(m, r, 0x0001u);                                          /* 0x01EF26 move.w #$1, -(a7) */
    push_long(m, r, 0x0001EF2Eu);                                      /* 0x01EF2A jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_01EF2E:
    r->a[7] += 2u;                                                     /* 0x01EF2E addq.l #$2, a7 */
    if (rd16(m, r->a[2] + 0x58u) != 0x0035u) goto L_01EF26;            /* 0x01EF30..0x01EF36 cmpi.w #$35, $58(a2) ; bne.b $1ef26 */
L_01EF38:
    push_long(m, r, 0x0001EF38u);                                      /* 0x01EF38 pea.l $1ef38(pc) */
    push_long(m, r, 0x0001EF40u);                                      /* 0x01EF3C jsr $1f112(pc) */
    if (Kk_01F112(m, r) < 0) return -1;
    if (r->d[6] != 0u) { r->pc = 0x01F126u; return Kk_01F126(m, r); }  /* 0x01EF40 bne.w $1f126 */
    push_long(m, r, 0x0001EF48u);                                      /* 0x01EF44 jsr $cfe.w */
    r->pc = 0x00000CFEu;
    return 0;
L_01EFD8:
    r->a[2] = rd32(m, r->a[7]);                                        /* 0x01EFD8 movea.l (a7)+, a2 */
    r->a[7] += 4u;
    r->d[6] = 0x2Fu;                                                   /* 0x01EFDA moveq #$2f, d6 */
    r->d[7] = 0x1Fu;                                                   /* 0x01EFDC moveq #$1f, d7 */
    r->d[7] = (r->d[7] >> 16) | (r->d[7] << 16);                       /* 0x01EFDE swap d7 */
    r->d[6] = (r->d[6] >> 16) | (r->d[6] << 16);                       /* 0x01EFE0 swap d6 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x4u));              /* 0x01EFE2 move.w $4(a2), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[2] + 0x8u));              /* 0x01EFE6 move.w $8(a2), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x0050u)); /* 0x01EFEA addi.w #$50, d1 */
    wr16(m, a5 + 0x3C28u, (uint16_t)r->d[0]);                          /* 0x01EFEE move.w d0, $3c28(a5) */
    wr16(m, a5 + 0x3C2Au, (uint16_t)r->d[1]);                          /* 0x01EFF2 move.w d1, $3c2a(a5) */
    wr16(m, a5 + 0x3C2Cu, 0u);                                         /* 0x01EFF6 clr.w $3c2c(a5) */
    r->a[6] = a5 + 0x3C2Eu;                                            /* 0x01EFFA lea.l $3c2e(a5), a6 */
    r->d[0] = r->d[7];                                                 /* 0x01EFFE move.l d7, d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                       /* 0x01F000 swap d0 */
    r->d[7] = set_word(r->d[7], (uint16_t)r->d[0]);                    /* 0x01F002 move.w d0, d7 */
L_01F004:
    push_long(m, r, 0x0001F008u);                                      /* 0x01F004 jsr $1ef48(pc) */
    if (sub_01EF48(m, r) < 0) return -1;
    r->a[6] += 0x16u;                                                  /* 0x01F008 lea.l $16(a6), a6 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));             /* 0x01F00C dbra d7, $1f004 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_01F004;
L_01F010:
    push_word(m, r, 0x0001u);                                          /* 0x01F010 move.w #$1, -(a7) */
    push_long(m, r, 0x0001F018u);                                      /* 0x01F014 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_01F018:
    r->a[7] += 2u;                                                     /* 0x01F018 addq.l #$2, a7 */
    if (rd16(m, r->a[2] + 0x58u) != 0x0035u) goto L_01F010;            /* 0x01F01A..0x01F020 cmpi.w #$35, $58(a2) ; bne.b $1f010 */
    push_word(m, r, 0x0003u);                                          /* 0x01F022 move.w #$3, -(a7) */
    push_long(m, r, 0x0001F02Au);                                      /* 0x01F026 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_01F02A:
    r->a[7] += 2u;                                                     /* 0x01F02A addq.l #$2, a7 */
L_01F02C:
    r->a[6] = a5 + 0x3C2Eu;                                            /* 0x01F02C lea.l $3c2e(a5), a6 */
    r->d[0] = r->d[7];                                                 /* 0x01F030 move.l d7, d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                       /* 0x01F032 swap d0 */
    r->d[7] = set_word(r->d[7], (uint16_t)r->d[0]);                    /* 0x01F034 move.w d0, d7 */
    r->d[6] = set_word(r->d[6], 0u);                                   /* 0x01F036 clr.w d6 */
L_01F038:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6]));                     /* 0x01F038..0x01F03A move.w (a6), d0 ; beq.b $1f0a8 */
    if ((uint16_t)r->d[0] == 0u) goto L_01F0A8;
    r->d[4] = set_word(r->d[4], rd16(m, r->a[6] + 0x2u));              /* 0x01F03C move.w $2(a6), d4 */
    {                                                                  /* 0x01F040..0x01F044 sub.w $14(a6), d4 ; bcs.b $1f0c2 */
        const uint16_t s = rd16(m, r->a[6] + 0x14u), d = (uint16_t)r->d[4];
        r->d[4] = set_word(r->d[4], (uint16_t)(d - s));
        if (d < s) goto L_01F0C2;
    }
    wr32(m, r->a[6] + 0x10u, rd32(m, r->a[6] + 0x10u) - 0x00002C00u);  /* 0x01F046 subi.l #$2c00, $10(a6) */
    r->d[2] = rd32(m, r->a[6] + 0x4u);                                 /* 0x01F04E move.l $4(a6), d2 */
    r->d[2] += rd32(m, r->a[6] + 0xCu);                                /* 0x01F052 add.l $c(a6), d2 */
    r->d[3] = rd32(m, r->a[6] + 0x8u);                                 /* 0x01F056 move.l $8(a6), d3 */
    r->d[3] += rd32(m, r->a[6] + 0x10u);                               /* 0x01F05A add.l $10(a6), d3 */
    wr32(m, r->a[6] + 0x4u, r->d[2]);                                  /* 0x01F05E move.l d2, $4(a6) */
    wr32(m, r->a[6] + 0x8u, r->d[3]);                                  /* 0x01F062 move.l d3, $8(a6) */
    wr16(m, r->a[6] + 0x2u, (uint16_t)r->d[4]);                        /* 0x01F066 move.w d4, $2(a6) */
    r->d[2] = (r->d[2] >> 16) | (r->d[2] << 16);                       /* 0x01F06A swap d2 */
    r->d[3] = (r->d[3] >> 16) | (r->d[3] << 16);                       /* 0x01F06C swap d3 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[2]);                    /* 0x01F06E move.w d2, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x3C28u))); /* 0x01F070 sub.w $3c28(a5), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x0070u)); /* 0x01F074 addi.w #$70, d1 */
    {                                                                  /* 0x01F078..0x01F07C subi.w #$e0, d1 ; bhi.b $1f0c2 */
        const uint16_t s = 0x00E0u, d = (uint16_t)r->d[1];
        r->d[1] = set_word(r->d[1], (uint16_t)(d - s));
        if (d > s) goto L_01F0C2;
    }
    if ((int16_t)r->d[3] <= -64) goto L_01F0C2;                        /* 0x01F07E..0x01F082 cmpi.w #$ffc0, d3 ; ble.b $1f0c2 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x00A0u)); /* 0x01F084 addi.w #$a0, d1 */
    {                                                                  /* 0x01F088..0x01F08C subi.w #$80, d1 ; bhi.b $1f0cc */
        const uint16_t s = 0x0080u, d = (uint16_t)r->d[1];
        r->d[1] = set_word(r->d[1], (uint16_t)(d - s));
        if (d > s) goto L_01F0CC;
    }
    if ((int16_t)r->d[3] <= 0) goto L_01F0CC;                          /* 0x01F08E..0x01F090 tst.w d3 ; ble.b $1f0cc */
L_01F092:
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[4]);                    /* 0x01F092 move.w d4, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] >> 8));   /* 0x01F094 lsr.w #$8, d1 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)r->d[1];              /* 0x01F096 move.b d1, d4 */
    r->d[4] = (r->d[4] >> 16) | (r->d[4] << 16);                       /* 0x01F098 swap d4 */
    r->d[4] = set_word(r->d[4], 0x0080u);                              /* 0x01F09A move.w #$80, d4 */
    r->d[5] = set_word(r->d[5], 0x006Au);                              /* 0x01F09E move.w #$6a, d5 */
    push_long(m, r, 0x0001F0A6u);                                      /* 0x01F0A2 jsr $3e34.w */
    if (Kk_003E34(m, r) < 0) return -1;
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + 0x0001u)); /* 0x01F0A6 addq.w #$1, d6 */
L_01F0A8:
    r->a[6] += 0x16u;                                                  /* 0x01F0A8 lea.l $16(a6), a6 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));             /* 0x01F0AC dbra d7, $1f038 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_01F038;
    push_word(m, r, 0x0001u);                                          /* 0x01F0B0 move.w #$1, -(a7) */
    push_long(m, r, 0x0001F0B8u);                                      /* 0x01F0B4 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_01F0B8:
    r->a[7] += 2u;                                                     /* 0x01F0B8 addq.l #$2, a7 */
    r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] - 1u));             /* 0x01F0BA dbra d6, $1f02c */
    if ((uint16_t)r->d[6] != 0xFFFFu) goto L_01F02C;
    push_long(m, r, 0x0001F0C2u);                                      /* 0x01F0BE jsr $cfe.w */
    r->pc = 0x00000CFEu;
    return 0;
L_01F0C2:
    if ((int32_t)r->d[6] < 0) goto L_01F0A8;                           /* 0x01F0C2..0x01F0C4 tst.l d6 ; bmi.b $1f0a8 */
    push_long(m, r, 0x0001F0CAu);                                      /* 0x01F0C6 jsr $1ef48(pc) */
    if (sub_01EF48(m, r) < 0) return -1;
    goto L_01F0A8;                                                     /* 0x01F0CA bra.b $1f0a8 */
L_01F0CC:
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[7]);                    /* 0x01F0CC move.w d7, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + rd16(m, a5 - 0x7EF2u))); /* 0x01F0CE add.w -$7ef2(a5), d1 */
    if ((r->d[1] & 0x1u) == 0u) goto L_01F092;                         /* 0x01F0D2..0x01F0D6 btst.b #$0, d1 ; beq.b $1f092 */
    goto L_01F0A8;                                                     /* 0x01F0D8 bra.b $1f0a8 */
}
