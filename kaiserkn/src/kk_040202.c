/* ROM 0x040202: task body setting sprite/object priority words, clearing 0x610080 tilemap area, filling 0x626000/0x627400/0x627200 line/scroll RAM via helper 0x0402B6, calling 0x0055B2, yielding via 0x000A86, and exiting via 0x000CFE. */
#include "kk_auto.h"

/* ROM 0x0402B6: offset A0 by signed word at A5-0x7EF8 and fill 0xE0 words with D0.w. */
static int sKk_0402B6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0] + (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x7EF8u); /* 0x0402B6 adda.w -$7ef8(a5), a0 */
    uint16_t d0w = (uint16_t)(r->d[0] & 0xFFFFu);
    uint16_t d1w = 0x00DFu;                                                         /* 0x0402BA move.w #$df, d1 */

    do {
        wr16(m, a0, d0w);                                                           /* 0x0402BE move.w d0, (a0)+ */
        a0 += 2u;
        d1w = (uint16_t)(d1w - 1u);                                                 /* 0x0402C0 dbra d1, $402be */
    } while (d1w != 0xFFFFu);

    r->a[0] = a0;
    r->d[1] = set_word(r->d[1], d1w);
    r->a[7] += 4u;                                                                  /* 0x0402C4 rts */
    return 0;
}

int Kk_040202(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0, a1;
    uint16_t d0w, d1w, d2w;

    switch (r->pc) {
    case 0x000401A6u: goto L_0401A6;
    case 0x000401AEu: goto L_0401AE;
    case 0x000401E4u: goto L_0401E4;
    case 0x00040202u: goto L_040202;
    case 0x00040252u: goto L_040252;
    case 0x00040278u: goto L_040278;
    case 0x000402ACu: goto L_0402AC;
    default: return -1;
    }

L_0401A6:
    push_word(m, r, 0x0010u);                                           /* 0x0401A6 move.w #$10,-(a7) */
    push_long(m, r, 0x000401AEu); r->pc = 0x00000A86u; return 0;        /* 0x0401AA jsr $a86.w */
L_0401AE:
    r->a[7] += 2u;                                                      /* 0x0401AE addq.l #2,a7 */
    r->d[7] = 7u;                                                       /* 0x0401B0 moveq #$7,d7 */
    r->d[6] = set_word(r->d[6], 0x0FF0u);                               /* 0x0401B2 move.w #$ff0,d6 */
L_0401B6:
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] & 0xF0F0u)); /* 0x0401B6 andi.w #$f0f0,d6 */
    r->d[0] = 0x0000000Fu;                                              /* 0x0401BA moveq #$f,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - (uint16_t)r->d[7])); /* 0x0401BC sub.w d7,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x000Fu)); /* 0x0401BE andi.w #$f,d0 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] | (uint16_t)r->d[0])); /* 0x0401C2 or.w d0,d6 */
    r->d[0] = 7u;                                                       /* 0x0401C4 moveq #$7,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[7])); /* 0x0401C6 add.w d7,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 8));    /* 0x0401C8 lsl.w #8,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0F00u)); /* 0x0401CA andi.w #$f00,d0 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] | (uint16_t)r->d[0])); /* 0x0401CE or.w d0,d6 */
    r->a[0] = 0x00626200u;                                              /* 0x0401D0 lea $626200.l,a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[6]);                     /* 0x0401D6 move.w d6,d0 */
    push_long(m, r, 0x000401DCu); if (sKk_0402B6(m, r) < 0) return -1;  /* 0x0401D8 jsr $402b6(pc) */
    push_word(m, r, 0x0003u);                                           /* 0x0401DC move.w #$3,-(a7) */
    push_long(m, r, 0x000401E4u); r->pc = 0x00000A86u; return 0;        /* 0x0401E0 jsr $a86.w */
L_0401E4:
    r->a[7] += 2u;                                                      /* 0x0401E4 addq.l #2,a7 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));              /* 0x0401E6 dbra d7,$401b6 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_0401B6;                    /* dbra taken */
    wr16(m, r->a[5] + 0x31DEu, 0x0010u);                                /* 0x0401EA move.w #$10,$31de(a5) */
    wr16(m, r->a[5] + 0x33DEu, 0x0012u);                                /* 0x0401F0 move.w #$12,$33de(a5) */
    if (rd8(m, r->a[5] + 0x32B4u) != 0x05u) goto L_040212;              /* 0x0401F6 cmpi.b #$5,$32b4(a5); 0x0401FC bne $40212 */
    r->a[0] = rd32(m, r->a[5] + 0x31FCu);                               /* 0x0401FE movea.l $31fc(a5),a0 */
L_040202:
    wr16(m, r->a[0] + 0x12u, 0x0014u);                             /* 0x040202 move.w #$14, $12(a0) */
    a0 = rd32(m, a5 + 0x31F8u);                                    /* 0x040208 movea.l $31f8(a5), a0 */
    wr16(m, a0 + 0x12u, 0x001Cu);                                  /* 0x04020C move.w #$1c, $12(a0) */
L_040212:
    if (rd8(m, a5 + 0x34B4u) == 0x05u) {                           /* 0x040212 cmpi.b #$5, $34b4(a5) ; 0x040218 bne.b $4022e */
        a0 = rd32(m, a5 + 0x33FCu);                                /* 0x04021A movea.l $33fc(a5), a0 */
        wr16(m, a0 + 0x12u, 0x0016u);                              /* 0x04021E move.w #$16, $12(a0) */
        a0 = rd32(m, a5 + 0x33F8u);                                /* 0x040224 movea.l $33f8(a5), a0 */
        wr16(m, a0 + 0x12u, 0x001Eu);                              /* 0x040228 move.w #$1e, $12(a0) */
    }
    r->d[0] = 0u;                                                  /* 0x04022E moveq #$0, d0 */
    a1 = 0x00610080u;                                              /* 0x040230 lea.l $610080.l, a1 */
    d2w = 0x000Du;                                                 /* 0x040236 moveq #$d, d2 */
    do {
        a0 = a1;                                                   /* 0x040238 lea.l (a1), a0 */
        d1w = 0x0013u;                                             /* 0x04023A moveq #$13, d1 */
        do {
            wr32(m, a0, 0u);                                       /* 0x04023C move.l d0, (a0)+ */
            a0 += 4u;
            d1w = (uint16_t)(d1w - 1u);                            /* 0x04023E dbra d1, $4023c */
        } while (d1w != 0xFFFFu);
        a1 += 0x80u;                                               /* 0x040242 lea.l $80(a1), a1 */
        d2w = (uint16_t)(d2w - 1u);                                /* 0x040246 dbra d2, $40238 */
    } while (d2w != 0xFFFFu);
    r->d[1] = 0x0000FFFFu;                                         /* 0x04023A moveq #$13, d1 (high word 0) */
    r->d[2] = 0x0000FFFFu;                                         /* 0x040236 moveq #$d, d2 (high word 0) */
    r->a[0] = a0;
    r->a[1] = a1;
    push_word(m, r, 0x0001u);                                      /* 0x04024A move.w #$1, -(a7) */
    push_long(m, r, 0x00040252u);                                  /* 0x04024E jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;

L_040252:
    r->a[7] += 2u;                                                 /* 0x040252 addq.l #$2, a7 */
    r->a[0] = 0x00626000u;                                         /* 0x040254 lea.l $626000.l, a0 */
    r->d[0] = set_word(r->d[0], 0x0255u);                          /* 0x04025A move.w #$255, d0 */
    push_long(m, r, 0x00040262u);                                  /* 0x04025E jsr $402b6(pc) */
    sKk_0402B6(m, r);
    r->a[0] = 0x00627400u;                                         /* 0x040262 lea.l $627400.l, a0 */
    r->d[0] = set_word(r->d[0], 0x0300u);                          /* 0x040268 move.w #$300, d0 */
    push_long(m, r, 0x00040270u);                                  /* 0x04026C jsr $402b6(pc) */
    sKk_0402B6(m, r);
    push_word(m, r, 0x0001u);                                      /* 0x040270 move.w #$1, -(a7) */
    push_long(m, r, 0x00040278u);                                  /* 0x040274 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;

L_040278:
    r->a[7] += 2u;                                                 /* 0x040278 addq.l #$2, a7 */
    a0 = 0x00627200u + (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u); /* 0x04027A..0x040280 */
    d0w = 0x300Fu;                                                 /* 0x040284 move.w #$300f, d0 */
    d1w = 0x0007u;                                                 /* 0x040288 moveq #$7, d1 */
    do {
        wr16(m, a0, d0w);                                          /* 0x04028A move.w d0, (a0)+ */
        a0 += 2u;
        d1w = (uint16_t)(d1w - 1u);                                /* 0x04028C dbra d1, $4028a */
    } while (d1w != 0xFFFFu);
    d0w = 0x700Fu;                                                 /* 0x040290 move.w #$700f, d0 */
    d1w = 0x00D7u;                                                 /* 0x040294 move.w #$d7, d1 */
    do {
        wr16(m, a0, d0w);                                          /* 0x040298 move.w d0, (a0)+ */
        a0 += 2u;
        d1w = (uint16_t)(d1w - 1u);                                /* 0x04029A dbra d1, $40298 */
    } while (d1w != 0xFFFFu);
    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = 0x0000FFFFu;                                         /* 0x040288 moveq #$7, d1 (high word 0) */
    push_long(m, r, 0x000402A4u);                                  /* 0x04029E jsr $55b2.l */
    if (Kk_0055B2(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                      /* 0x0402A4 move.w #$1, -(a7) */
    push_long(m, r, 0x000402ACu);                                  /* 0x0402A8 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;

L_0402AC:
    r->a[7] += 2u;                                                 /* 0x0402AC addq.l #$2, a7 */
    wr8(m, a5 + 0x45B5u, 0u);                                      /* 0x0402AE sf.b $45b5(a5) */
    push_long(m, r, 0x000402B6u);                                  /* 0x0402B2 jsr $cfe.w */
    r->pc = 0x00000CFEu;
    return 0;
}
