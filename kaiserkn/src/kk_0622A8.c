/* ROM 0x0622A8: animate cutscene text pages 15 through 1A and loop on the final frame. No known caller, tested by PC injection. */
#include "kk_auto.h"

/* dbra: decrement the low word, true while the loop goes on */
static int dbra(uint32_t *reg)
{
    *reg = set_word(*reg, (uint16_t)(*reg - 1u));
    return (uint16_t)*reg != 0xFFFFu;
}

static void pop_long(const f3mem_t *m, f3regs_t *r, uint32_t *reg)
{
    *reg = rd32(m, r->a[7]);
    r->a[7] += 4u;
}
static int sKk_048196(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    r->d[4] = 0x00000003u;
    r->a[0] = 0x0062B000u;
    r->a[0] += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u);
L_0481A6:
    r->d[0] = set_word(r->d[0], (uint16_t)(((uint16_t)r->d[0] << 4) | ((uint16_t)r->d[0] >> 12)));
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x000Fu));
    if ((uint16_t)r->d[1] == 0u) goto L_0481D0;
    r->d[2] = set_word(r->d[2], rd16(m, r->a[0]));
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0xFFF0u));
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] | (uint16_t)r->d[2]));
    r->d[3] = set_word(r->d[3], 0x00DFu);
L_0481BC:
    wr16(m, r->a[0], (uint16_t)r->d[1]);
    r->a[0] += 2u;
    if (dbra(&r->d[3])) goto L_0481BC;
    r->a[0] = r->a[0] + 0x0040u;
    if (dbra(&r->d[4])) goto L_0481A6;
    pop_long(m, r, &r->d[2]);
    pop_long(m, r, &r->d[3]);
    pop_long(m, r, &r->d[4]);
    r->a[7] += 4u; return 0;
L_0481D0:
    r->a[0] = r->a[0] + 0x0200u;
    if (dbra(&r->d[4])) goto L_0481A6;
    pop_long(m, r, &r->d[2]);
    pop_long(m, r, &r->d[3]);
    pop_long(m, r, &r->d[4]);
    r->a[7] += 4u; return 0;
}
static int yield_0622A8(const f3mem_t *m, f3regs_t *r, uint16_t frames, uint32_t resume)
{
    push_word(m, r, frames);
    push_long(m, r, resume);
    r->pc = 0x00000A86u;
    return 0;
}

int Kk_0622A8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    switch (r->pc) {
    case 0x0622A8u: goto L_0622A8;
    case 0x06231Eu: goto L_06231E;
    case 0x062360u: goto L_062360;
    case 0x06238Eu: goto L_06238E;
    case 0x0623B8u: goto L_0623B8;
    case 0x0623E6u: goto L_0623E6;
    case 0x062428u: goto L_062428;
    case 0x062452u: goto L_062452;
    case 0x062480u: goto L_062480;
    case 0x0624C2u: goto L_0624C2;
    case 0x0624ECu: goto L_0624EC;
    case 0x06251Au: goto L_06251A;
    case 0x06254Eu: goto L_06254E;
    case 0x06257Cu: goto L_06257C;
    case 0x0625B0u: goto L_0625B0;
    case 0x0625FEu: goto L_0625FE;
    case 0x06263Cu: goto L_06263C;
    case 0x062662u: goto L_062662;
    case 0x06268Cu: goto L_06268C;
    case 0x0626CAu: goto L_0626CA;
    case 0x0626F0u: goto L_0626F0;
    case 0x06271Au: goto L_06271A;
    case 0x062766u: goto L_062766;
    case 0x06278Cu: goto L_06278C;
    case 0x0627BCu: goto L_0627BC;
    case 0x062336u: goto L_062336;
    case 0x062340u: goto L_062340;
    case 0x062370u: goto L_062370;
    case 0x062400u: goto L_062400;
    case 0x06240Au: goto L_06240A;
    case 0x06249Au: goto L_06249A;
    case 0x0624A4u: goto L_0624A4;
    case 0x062618u: goto L_062618;
    case 0x062622u: goto L_062622;
    case 0x0626A6u: goto L_0626A6;
    case 0x0626B0u: goto L_0626B0;
    case 0x062734u: goto L_062734;
    case 0x06274Cu: goto L_06274C;
    default: return -1;
    }

L_0622A8:
    r->d[0] = set_word(r->d[0], 0x1245u);                          /* 0x0622A8 move.w #$1245,d0 */
    push_long(m, r, 0x000622B2u);                                  /* 0x0622AC jsr $48196.l */
    if (sKk_048196(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0x0003u);                          /* 0x0622B2 move.w #$3,d0 */
    push_long(m, r, 0x000622BCu);                                  /* 0x0622B6 jsr $5fd28.l */
    if (Kk_05FD28(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0x30E0u);                          /* 0x0622BC move.w #$30e0,d0 */
    push_long(m, r, 0x000622C6u);                                  /* 0x0622C0 jsr $4817c.l */
    if (Kk_04817C(m, r) < 0) return -1;
    r->a[0] = 0x00065316u;                                         /* 0x0622C6 lea.l $65316.l,a0 */
    r->d[0] = set_word(r->d[0], 0x0000u);                          /* 0x0622CC move.w #$0,d0 */
    push_long(m, r, 0x000622D6u);                                  /* 0x0622D0 jsr $65640.l */
    if (Kk_065640(m, r) < 0) return -1;
    r->d[0] = 0x80000012u;                                         /* 0x0622D6 move.l #$80000012,d0 */
    r->d[4] = 0x00u;                                               /* 0x0622DC moveq #$0,d4 */
    r->d[1] = set_word(r->d[1], 0x0000u);                          /* 0x0622DE move.w #$0,d1 */
    push_long(m, r, 0x000622E8u);                                  /* 0x0622E2 jsr $5fb48.l */
    if (Kk_05FB48(m, r) < 0) return -1;
    r->d[0] = 0x00010013u;                                         /* 0x0622E8 move.l #$10013,d0 */
    r->d[4] = 0x00u;                                               /* 0x0622EE moveq #$0,d4 */
    r->d[1] = set_word(r->d[1], 0xFFFFu);                          /* 0x0622F0 move.w #$ffff,d1 */
    push_long(m, r, 0x000622FAu);                                  /* 0x0622F4 jsr $5fb48.l */
    if (Kk_05FB48(m, r) < 0) return -1;
    wr16(m, a5 + 0x677Eu, 0x0000u);                                /* 0x0622FA move.w #$0,$677e(a5) */
    wr16(m, a5 + 0x6782u, 0x0000u);                                /* 0x062300 move.w #$0,$6782(a5) */
L_062306:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0x00u;                     /* 0x062306 move.b #$0,d0 */
    push_long(m, r, 0x0006230Eu);                                  /* 0x06230A jsr $62882(pc) */
    if (Kk_062882(m, r) < 0) return -1;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x00u;                     /* 0x06230E move.b #$0,d1 */
    push_long(m, r, 0x00062316u);                                  /* 0x062312 jsr $62896(pc) */
    if (Kk_062896(m, r) < 0) return -1;
    return yield_0622A8(m, r, 0x0001u, 0x0006231Eu);               /* 0x062316..0x06231A move.w #$1,-(a7) ; jsr $a86 */
L_06231E:
    r->a[7] += 2u;                                                 /* 0x06231E addq.l #$2,a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x40u) != 0u) goto L_062306;       /* 0x062320 btst.b #$6,$67c2(a5) ; 0x062326 bne.b $62306 */
    r->d[0] = set_word(r->d[0], 0xFF15u);                          /* 0x062328 move.w #$ff15,d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                          /* 0x06232C move.w #$3,d1 */
    push_long(m, r, 0x00062336u);                                  /* 0x062330 jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_062336:
    r->d[0] = set_word(r->d[0], 0x0015u);                          /* 0x062336 move.w #$15,d0 */
    push_long(m, r, 0x00062340u);                                  /* 0x06233A jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_062340:
    if ((uint8_t)r->d[0] == 0xF0u) goto L_062366;                  /* 0x062340 cmpi.b #$f0,d0 ; 0x062344 beq.w $62366 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x00u;                     /* 0x062348 move.b #$0,d1 */
    push_long(m, r, 0x00062350u);                                  /* 0x06234C jsr $62882(pc) */
    if (Kk_062882(m, r) < 0) return -1;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;                     /* 0x062350 move.b #$ff,d1 */
    push_long(m, r, 0x00062358u);                                  /* 0x062354 jsr $62896(pc) */
    if (Kk_062896(m, r) < 0) return -1;
    return yield_0622A8(m, r, 0x0001u, 0x00062360u);               /* 0x062358..0x06235C move.w #$1,-(a7) ; jsr $a86 */
L_062360:
    r->a[7] += 2u;                                                 /* 0x062360 addq.l #$2,a7 */
    goto L_062336;                                                 /* 0x062362 bra.w $62336 */
L_062366:
    r->d[0] = set_word(r->d[0], 0x0015u);                          /* 0x062366 move.w #$15,d0 */
    push_long(m, r, 0x00062370u);                                  /* 0x06236A jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_062370:
    if ((int16_t)r->d[0] < 0) goto L_062394;                       /* 0x062370 tst.w d0 ; 0x062372 bmi.w $62394 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;                     /* 0x062376 move.b #$ff,d1 */
    push_long(m, r, 0x0006237Eu);                                  /* 0x06237A jsr $62882(pc) */
    if (Kk_062882(m, r) < 0) return -1;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x00u;                     /* 0x06237E move.b #$0,d1 */
    push_long(m, r, 0x00062386u);                                  /* 0x062382 jsr $62896(pc) */
    if (Kk_062896(m, r) < 0) return -1;
    return yield_0622A8(m, r, 0x0001u, 0x0006238Eu);               /* 0x062386..0x06238A move.w #$1,-(a7) ; jsr $a86 */
L_06238E:
    r->a[7] += 2u;                                                 /* 0x06238E addq.l #$2,a7 */
    goto L_062366;                                                 /* 0x062390 bra.w $62366 */
L_062394:
    r->d[0] = set_word(r->d[0], 0x0040u);                          /* 0x062394 move.w #$40,d0 */
L_062398:
    push_long(m, r, r->d[0]);                                      /* 0x062398 movem.l d0,-(a7) */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x00u;                     /* 0x06239C move.b #$0,d1 */
    push_long(m, r, 0x000623A4u);                                  /* 0x0623A0 jsr $62882(pc) */
    if (Kk_062882(m, r) < 0) return -1;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x00u;                     /* 0x0623A4 move.b #$0,d1 */
    push_long(m, r, 0x000623ACu);                                  /* 0x0623A8 jsr $62896(pc) */
    if (Kk_062896(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x0623AC movem.l (a7)+,d0 */
    r->a[7] += 4u;
    return yield_0622A8(m, r, 0x0001u, 0x000623B8u);               /* 0x0623B0..0x0623B4 move.w #$1,-(a7) ; jsr $a86 */
L_0623B8:
    r->a[7] += 2u;                                                 /* 0x0623B8 addq.l #$2,a7 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));         /* 0x0623BA dbra d0,$62398 */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_062398;
    push_long(m, r, 0x00064104u);                                  /* 0x0623BE move.l #$64104,-(a7) */
    push_word(m, r, 0x002Bu);                                      /* 0x0623C4 move.w #$2b,-(a7) */
    push_long(m, r, 0x000623CCu);                                  /* 0x0623C8 jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;                                                 /* 0x0623CC addq.l #$6,a7 */
L_0623CE:
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x00u;                     /* 0x0623CE move.b #$0,d1 */
    push_long(m, r, 0x000623D6u);                                  /* 0x0623D2 jsr $62882(pc) */
    if (Kk_062882(m, r) < 0) return -1;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x00u;                     /* 0x0623D6 move.b #$0,d1 */
    push_long(m, r, 0x000623DEu);                                  /* 0x0623DA jsr $62896(pc) */
    if (Kk_062896(m, r) < 0) return -1;
    return yield_0622A8(m, r, 0x0001u, 0x000623E6u);               /* 0x0623DE..0x0623E2 move.w #$1,-(a7) ; jsr $a86 */
L_0623E6:
    r->a[7] += 2u;                                                 /* 0x0623E6 addq.l #$2,a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_0623CE;       /* 0x0623E8 btst.b #$5,$67c2(a5) ; 0x0623EE bne.w $623ce */
    r->d[0] = set_word(r->d[0], 0xFF16u);                          /* 0x0623F2 move.w #$ff16,d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                          /* 0x0623F6 move.w #$3,d1 */
    push_long(m, r, 0x00062400u);                                  /* 0x0623FA jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_062400:
    r->d[0] = set_word(r->d[0], 0x0016u);                          /* 0x062400 move.w #$16,d0 */
    push_long(m, r, 0x0006240Au);                                  /* 0x062404 jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_06240A:
    if ((int16_t)r->d[0] < 0) goto L_06242E;                       /* 0x06240A tst.w d0 ; 0x06240C bmi.w $6242e */
    r->d[1] = set_word(r->d[1], 0x0000u);                          /* 0x062410 move.w #$0,d1 */
    push_long(m, r, 0x00062418u);                                  /* 0x062414 jsr $62882(pc) */
    if (Kk_062882(m, r) < 0) return -1;
    r->d[1] = set_word(r->d[1], 0xFFFFu);                          /* 0x062418 move.w #$ffff,d1 */
    push_long(m, r, 0x00062420u);                                  /* 0x06241C jsr $62896(pc) */
    if (Kk_062896(m, r) < 0) return -1;
    return yield_0622A8(m, r, 0x0001u, 0x00062428u);               /* 0x062420..0x062424 move.w #$1,-(a7) ; jsr $a86 */
L_062428:
    r->a[7] += 2u;                                                 /* 0x062428 addq.l #$2,a7 */
    goto L_062400;                                                 /* 0x06242A bra.w $62400 */
L_06242E:
    r->d[0] = set_word(r->d[0], 0x0040u);                          /* 0x06242E move.w #$40,d0 */
L_062432:
    push_long(m, r, r->d[0]);                                      /* 0x062432 movem.l d0,-(a7) */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x00u;                     /* 0x062436 move.b #$0,d1 */
    push_long(m, r, 0x0006243Eu);                                  /* 0x06243A jsr $62882(pc) */
    if (Kk_062882(m, r) < 0) return -1;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x00u;                     /* 0x06243E move.b #$0,d1 */
    push_long(m, r, 0x00062446u);                                  /* 0x062442 jsr $62896(pc) */
    if (Kk_062896(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x062446 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    return yield_0622A8(m, r, 0x0001u, 0x00062452u);               /* 0x06244A..0x06244E move.w #$1,-(a7) ; jsr $a86 */
L_062452:
    r->a[7] += 2u;                                                 /* 0x062452 addq.l #$2,a7 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));         /* 0x062454 dbra d0,$62432 */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_062432;
    push_long(m, r, 0x00064104u);                                  /* 0x062458 move.l #$64104,-(a7) */
    push_word(m, r, 0x002Bu);                                      /* 0x06245E move.w #$2b,-(a7) */
    push_long(m, r, 0x00062466u);                                  /* 0x062462 jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;                                                 /* 0x062466 addq.l #$6,a7 */
L_062468:
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x00u;                     /* 0x062468 move.b #$0,d1 */
    push_long(m, r, 0x00062470u);                                  /* 0x06246C jsr $62882(pc) */
    if (Kk_062882(m, r) < 0) return -1;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x00u;                     /* 0x062470 move.b #$0,d1 */
    push_long(m, r, 0x00062478u);                                  /* 0x062474 jsr $62896(pc) */
    if (Kk_062896(m, r) < 0) return -1;
    return yield_0622A8(m, r, 0x0001u, 0x00062480u);               /* 0x062478..0x06247C move.w #$1,-(a7) ; jsr $a86 */
L_062480:
    r->a[7] += 2u;                                                 /* 0x062480 addq.l #$2,a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_062468;       /* 0x062482 btst.b #$5,$67c2(a5) ; 0x062488 bne.w $62468 */
    r->d[0] = set_word(r->d[0], 0xFF17u);                          /* 0x06248C move.w #$ff17,d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                          /* 0x062490 move.w #$3,d1 */
    push_long(m, r, 0x0006249Au);                                  /* 0x062494 jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_06249A:
    r->d[0] = set_word(r->d[0], 0x0017u);                          /* 0x06249A move.w #$17,d0 */
    push_long(m, r, 0x000624A4u);                                  /* 0x06249E jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_0624A4:
    if ((int16_t)r->d[0] < 0) goto L_0624C8;                       /* 0x0624A4 tst.w d0 ; 0x0624A6 bmi.w $624c8 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;                     /* 0x0624AA move.b #$ff,d1 */
    push_long(m, r, 0x000624B2u);                                  /* 0x0624AE jsr $62882(pc) */
    if (Kk_062882(m, r) < 0) return -1;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x00u;                     /* 0x0624B2 move.b #$0,d1 */
    push_long(m, r, 0x000624BAu);                                  /* 0x0624B6 jsr $62896(pc) */
    if (Kk_062896(m, r) < 0) return -1;
    return yield_0622A8(m, r, 0x0001u, 0x000624C2u);               /* 0x0624BA..0x0624BE move.w #$1,-(a7) ; jsr $a86 */
L_0624C2:
    r->a[7] += 2u;                                                 /* 0x0624C2 addq.l #$2,a7 */
    goto L_06249A;                                                 /* 0x0624C4 bra.w $6249a */
L_0624C8:
    r->d[0] = set_word(r->d[0], 0x0040u);                          /* 0x0624C8 move.w #$40,d0 */
L_0624CC:
    push_long(m, r, r->d[0]);                                      /* 0x0624CC movem.l d0,-(a7) */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;                     /* 0x0624D0 move.b #$ff,d1 */
    push_long(m, r, 0x000624D8u);                                  /* 0x0624D4 jsr $62882(pc) */
    if (Kk_062882(m, r) < 0) return -1;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x00u;                     /* 0x0624D8 move.b #$0,d1 */
    push_long(m, r, 0x000624E0u);                                  /* 0x0624DC jsr $62896(pc) */
    if (Kk_062896(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x0624E0 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    return yield_0622A8(m, r, 0x0001u, 0x000624ECu);               /* 0x0624E4..0x0624E8 move.w #$1,-(a7) ; jsr $a86 */
L_0624EC:
    r->a[7] += 2u;                                                 /* 0x0624EC addq.l #$2,a7 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));         /* 0x0624EE dbra d0,$624cc */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_0624CC;
    push_long(m, r, 0x00064104u);                                  /* 0x0624F2 move.l #$64104,-(a7) */
    push_word(m, r, 0x002Bu);                                      /* 0x0624F8 move.w #$2b,-(a7) */
    push_long(m, r, 0x00062500u);                                  /* 0x0624FC jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;                                                 /* 0x062500 addq.l #$6,a7 */
L_062502:
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x00u;                     /* 0x062502 move.b #$0,d1 */
    push_long(m, r, 0x0006250Au);                                  /* 0x062506 jsr $62882(pc) */
    if (Kk_062882(m, r) < 0) return -1;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x00u;                     /* 0x06250A move.b #$0,d1 */
    push_long(m, r, 0x00062512u);                                  /* 0x06250E jsr $62896(pc) */
    if (Kk_062896(m, r) < 0) return -1;
    return yield_0622A8(m, r, 0x0001u, 0x0006251Au);               /* 0x062512..0x062516 move.w #$1,-(a7) ; jsr $a86 */
L_06251A:
    r->a[7] += 2u;                                                 /* 0x06251A addq.l #$2,a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_062502;       /* 0x06251C btst.b #$5,$67c2(a5) ; 0x062522 bne.w $62502 */
    push_long(m, r, 0x00064074u);                                  /* 0x062526 move.l #$64074,-(a7) */
    push_word(m, r, 0x002Bu);                                      /* 0x06252C move.w #$2b,-(a7) */
    push_long(m, r, 0x00062534u);                                  /* 0x062530 jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;                                                 /* 0x062534 addq.l #$6,a7 */
L_062536:
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x00u;                     /* 0x062536 move.b #$0,d1 */
    push_long(m, r, 0x0006253Eu);                                  /* 0x06253A jsr $62882(pc) */
    if (Kk_062882(m, r) < 0) return -1;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x00u;                     /* 0x06253E move.b #$0,d1 */
    push_long(m, r, 0x00062546u);                                  /* 0x062542 jsr $62896(pc) */
    if (Kk_062896(m, r) < 0) return -1;
    return yield_0622A8(m, r, 0x0001u, 0x0006254Eu);               /* 0x062546..0x06254A move.w #$1,-(a7) ; jsr $a86 */
L_06254E:
    r->a[7] += 2u;                                                 /* 0x06254E addq.l #$2,a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_062536;       /* 0x062550 btst.b #$5,$67c2(a5) ; 0x062556 bne.w $62536 */
    r->a[0] = 0x00065316u;                                         /* 0x06255A lea.l $65316.l,a0 */
    r->d[0] = set_word(r->d[0], 0x0001u);                          /* 0x062560 move.w #$1,d0 */
    push_long(m, r, 0x0006256Au);                                  /* 0x062564 jsr $65640.l */
    if (Kk_065640(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0x0002u);                          /* 0x06256A move.w #$2,d0 */
    push_long(m, r, 0x00062574u);                                  /* 0x06256E jsr $65640.l */
    if (Kk_065640(m, r) < 0) return -1;
    return yield_0622A8(m, r, 0x0001u, 0x0006257Cu);               /* 0x062574..0x062578 move.w #$1,-(a7) ; jsr $a86 */
L_06257C:
    r->a[7] += 2u;                                                 /* 0x06257C addq.l #$2,a7 */
    r->d[0] = 0x18u;                                               /* 0x06257E moveq #$18,d0 */
    r->d[4] = 0x03u;                                               /* 0x062580 moveq #$3,d4 */
    push_long(m, r, 0x00062588u);                                  /* 0x062582 jsr $5fb48.l */
    if (Kk_05FB48(m, r) < 0) return -1;
    r->d[0] = 0x00010015u;                                         /* 0x062588 move.l #$10015,d0 */
    r->d[4] = 0xFFFF0001u;                                         /* 0x06258E move.l #$ffff0001,d4 */
    push_long(m, r, 0x0006259Au);                                  /* 0x062594 jsr $5fb48.l */
    if (Kk_05FB48(m, r) < 0) return -1;
    r->d[0] = 0x00020016u;                                         /* 0x06259A move.l #$20016,d0 */
    r->d[4] = 0x00u;                                               /* 0x0625A0 moveq #$0,d4 */
    push_long(m, r, 0x000625A8u);                                  /* 0x0625A2 jsr $5fb48.l */
    if (Kk_05FB48(m, r) < 0) return -1;
    return yield_0622A8(m, r, 0x0001u, 0x000625B0u);               /* 0x0625A8..0x0625AC move.w #$1,-(a7) ; jsr $a86 */
L_0625B0:
    r->a[7] += 2u;                                                 /* 0x0625B0 addq.l #$2,a7 */
    r->d[0] = 0x00050202u;                                         /* 0x0625B2 move.l #$50202,d0 */
    r->d[1] = 0x0000FFFFu;                                         /* 0x0625B8 move.l #$ffff,d1 */
    push_long(m, r, 0x000625C4u);                                  /* 0x0625BE jsr $5e63e.l */
    if (Kk_05E63E(m, r) < 0) return -1;
    r->d[0] = 0x80000000u;                                         /* 0x0625C4 move.l #$80000000,d0 */
    push_long(m, r, 0x000625D0u);                                  /* 0x0625CA jsr $5de70.l */
    if (Kk_05DE70(m, r) < 0) return -1;
    r->d[2] = 0x00u;                                               /* 0x0625D0 moveq #$0,d2 */
    push_long(m, r, 0x00064050u);                                  /* 0x0625D2 move.l #$64050,-(a7) */
    push_word(m, r, 0x002Bu);                                      /* 0x0625D8 move.w #$2b,-(a7) */
    push_long(m, r, 0x000625E0u);                                  /* 0x0625DC jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;                                                 /* 0x0625E0 addq.l #$6,a7 */
    r->a[2] = 0x000627CCu;                                         /* 0x0625E2 lea.l $627cc(pc),a2 */
    r->a[3] = 0x00062800u;                                         /* 0x0625E6 lea.l $62800(pc),a3 */
L_0625EA:
    push_long(m, r, 0x000625EEu);                                  /* 0x0625EA jsr $628ca(pc) */
    if (Kk_0628CA(m, r) < 0) return -1;
    push_long(m, r, 0x000625F2u);                                  /* 0x0625EE jsr $628e6(pc) */
    if (Kk_0628E6(m, r) < 0) return -1;
    push_long(m, r, 0x000625F6u);                                  /* 0x0625F2 jsr $62902(pc) */
    if (Kk_062902(m, r) < 0) return -1;
    return yield_0622A8(m, r, 0x0001u, 0x000625FEu);               /* 0x0625F6..0x0625FA move.w #$1,-(a7) ; jsr $a86 */
L_0625FE:
    r->a[7] += 2u;                                                 /* 0x0625FE addq.l #$2,a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_0625EA;       /* 0x062600 btst.b #$5,$67c2(a5) ; 0x062606 bne.w $625ea */
    r->d[0] = set_word(r->d[0], 0xFF18u);                          /* 0x06260A move.w #$ff18,d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                          /* 0x06260E move.w #$3,d1 */
    push_long(m, r, 0x00062618u);                                  /* 0x062612 jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_062618:
    r->d[0] = set_word(r->d[0], 0x0018u);                          /* 0x062618 move.w #$18,d0 */
    push_long(m, r, 0x00062622u);                                  /* 0x06261C jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_062622:
    if ((int16_t)r->d[0] < 0) goto L_062642;                       /* 0x062622 tst.w d0 ; 0x062624 bmi.w $62642 */
    push_long(m, r, 0x0006262Cu);                                  /* 0x062628 jsr $628ca(pc) */
    if (Kk_0628CA(m, r) < 0) return -1;
    push_long(m, r, 0x00062630u);                                  /* 0x06262C jsr $628e6(pc) */
    if (Kk_0628E6(m, r) < 0) return -1;
    push_long(m, r, 0x00062634u);                                  /* 0x062630 jsr $62902(pc) */
    if (Kk_062902(m, r) < 0) return -1;
    return yield_0622A8(m, r, 0x0001u, 0x0006263Cu);               /* 0x062634..0x062638 move.w #$1,-(a7) ; jsr $a86 */
L_06263C:
    r->a[7] += 2u;                                                 /* 0x06263C addq.l #$2,a7 */
    goto L_062618;                                                 /* 0x06263E bra.w $62618 */
L_062642:
    r->d[0] = set_word(r->d[0], 0x0040u);                          /* 0x062642 move.w #$40,d0 */
L_062646:
    push_long(m, r, r->d[0]);                                      /* 0x062646 movem.l d0,-(a7) */
    push_long(m, r, 0x0006264Eu);                                  /* 0x06264A jsr $628ca(pc) */
    if (Kk_0628CA(m, r) < 0) return -1;
    push_long(m, r, 0x00062652u);                                  /* 0x06264E jsr $628e6(pc) */
    if (Kk_0628E6(m, r) < 0) return -1;
    push_long(m, r, 0x00062656u);                                  /* 0x062652 jsr $62902(pc) */
    if (Kk_062902(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x062656 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    return yield_0622A8(m, r, 0x0001u, 0x00062662u);               /* 0x06265A..0x06265E move.w #$1,-(a7) ; jsr $a86 */
L_062662:
    r->a[7] += 2u;                                                 /* 0x062662 addq.l #$2,a7 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));         /* 0x062664 dbra d0,$62646 */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_062646;
    push_long(m, r, 0x00064104u);                                  /* 0x062668 move.l #$64104,-(a7) */
    push_word(m, r, 0x002Bu);                                      /* 0x06266E move.w #$2b,-(a7) */
    push_long(m, r, 0x00062676u);                                  /* 0x062672 jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;                                                 /* 0x062676 addq.l #$6,a7 */
L_062678:
    push_long(m, r, 0x0006267Cu);                                  /* 0x062678 jsr $628ae(pc) */
    if (Kk_0628AE(m, r) < 0) return -1;
    push_long(m, r, 0x00062680u);                                  /* 0x06267C jsr $628e6(pc) */
    if (Kk_0628E6(m, r) < 0) return -1;
    push_long(m, r, 0x00062684u);                                  /* 0x062680 jsr $62902(pc) */
    if (Kk_062902(m, r) < 0) return -1;
    return yield_0622A8(m, r, 0x0001u, 0x0006268Cu);               /* 0x062684..0x062688 move.w #$1,-(a7) ; jsr $a86 */
L_06268C:
    r->a[7] += 2u;                                                 /* 0x06268C addq.l #$2,a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_062678;       /* 0x06268E btst.b #$5,$67c2(a5) ; 0x062694 bne.w $62678 */
    r->d[0] = set_word(r->d[0], 0xFF19u);                          /* 0x062698 move.w #$ff19,d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                          /* 0x06269C move.w #$3,d1 */
    push_long(m, r, 0x000626A6u);                                  /* 0x0626A0 jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_0626A6:
    r->d[0] = set_word(r->d[0], 0x0019u);                          /* 0x0626A6 move.w #$19,d0 */
    push_long(m, r, 0x000626B0u);                                  /* 0x0626AA jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_0626B0:
    if ((int16_t)r->d[0] < 0) goto L_0626D0;                       /* 0x0626B0 tst.w d0 ; 0x0626B2 bmi.w $626d0 */
    push_long(m, r, 0x000626BAu);                                  /* 0x0626B6 jsr $628ca(pc) */
    if (Kk_0628CA(m, r) < 0) return -1;
    push_long(m, r, 0x000626BEu);                                  /* 0x0626BA jsr $628e6(pc) */
    if (Kk_0628E6(m, r) < 0) return -1;
    push_long(m, r, 0x000626C2u);                                  /* 0x0626BE jsr $62902(pc) */
    if (Kk_062902(m, r) < 0) return -1;
    return yield_0622A8(m, r, 0x0001u, 0x000626CAu);               /* 0x0626C2..0x0626C6 move.w #$1,-(a7) ; jsr $a86 */
L_0626CA:
    r->a[7] += 2u;                                                 /* 0x0626CA addq.l #$2,a7 */
    goto L_0626A6;                                                 /* 0x0626CC bra.w $626a6 */
L_0626D0:
    r->d[0] = set_word(r->d[0], 0x0048u);                          /* 0x0626D0 move.w #$48,d0 */
L_0626D4:
    push_long(m, r, r->d[0]);                                      /* 0x0626D4 movem.l d0,-(a7) */
    push_long(m, r, 0x000626DCu);                                  /* 0x0626D8 jsr $628ca(pc) */
    if (Kk_0628CA(m, r) < 0) return -1;
    push_long(m, r, 0x000626E0u);                                  /* 0x0626DC jsr $628e6(pc) */
    if (Kk_0628E6(m, r) < 0) return -1;
    push_long(m, r, 0x000626E4u);                                  /* 0x0626E0 jsr $62902(pc) */
    if (Kk_062902(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x0626E4 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    return yield_0622A8(m, r, 0x0001u, 0x000626F0u);               /* 0x0626E8..0x0626EC move.w #$1,-(a7) ; jsr $a86 */
L_0626F0:
    r->a[7] += 2u;                                                 /* 0x0626F0 addq.l #$2,a7 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));         /* 0x0626F2 dbra d0,$626d4 */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_0626D4;
    push_long(m, r, 0x00064104u);                                  /* 0x0626F6 move.l #$64104,-(a7) */
    push_word(m, r, 0x002Bu);                                      /* 0x0626FC move.w #$2b,-(a7) */
    push_long(m, r, 0x00062704u);                                  /* 0x062700 jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;                                                 /* 0x062704 addq.l #$6,a7 */
L_062706:
    push_long(m, r, 0x0006270Au);                                  /* 0x062706 jsr $628ae(pc) */
    if (Kk_0628AE(m, r) < 0) return -1;
    push_long(m, r, 0x0006270Eu);                                  /* 0x06270A jsr $628e6(pc) */
    if (Kk_0628E6(m, r) < 0) return -1;
    push_long(m, r, 0x00062712u);                                  /* 0x06270E jsr $62902(pc) */
    if (Kk_062902(m, r) < 0) return -1;
    return yield_0622A8(m, r, 0x0001u, 0x0006271Au);               /* 0x062712..0x062716 move.w #$1,-(a7) ; jsr $a86 */
L_06271A:
    r->a[7] += 2u;                                                 /* 0x06271A addq.l #$2,a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_062706;       /* 0x06271C btst.b #$5,$67c2(a5) ; 0x062722 bne.w $62706 */
    r->d[0] = set_word(r->d[0], 0xFF1Au);                          /* 0x062726 move.w #$ff1a,d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                          /* 0x06272A move.w #$3,d1 */
    push_long(m, r, 0x00062734u);                                  /* 0x06272E jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_062734:
    r->d[0] = 0x14u;                                               /* 0x062734 moveq #$14,d0 */
    r->d[4] = 0x00u;                                               /* 0x062736 moveq #$0,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;                     /* 0x062738 move.b #$ff,d1 */
    push_long(m, r, 0x00062742u);                                  /* 0x06273C jsr $5fb48.l */
    if (Kk_05FB48(m, r) < 0) return -1;
L_062742:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0x1Au;                     /* 0x062742 move.b #$1a,d0 */
    push_long(m, r, 0x0006274Cu);                                  /* 0x062746 jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_06274C:
    if ((int16_t)r->d[0] < 0) goto L_06276C;                       /* 0x06274C tst.w d0 ; 0x06274E bmi.w $6276c */
    push_long(m, r, 0x00062756u);                                  /* 0x062752 jsr $628ca(pc) */
    if (Kk_0628CA(m, r) < 0) return -1;
    push_long(m, r, 0x0006275Au);                                  /* 0x062756 jsr $628e6(pc) */
    if (Kk_0628E6(m, r) < 0) return -1;
    push_long(m, r, 0x0006275Eu);                                  /* 0x06275A jsr $62902(pc) */
    if (Kk_062902(m, r) < 0) return -1;
    return yield_0622A8(m, r, 0x0001u, 0x00062766u);               /* 0x06275E..0x062762 move.w #$1,-(a7) ; jsr $a86 */
L_062766:
    r->a[7] += 2u;                                                 /* 0x062766 addq.l #$2,a7 */
    goto L_062742;                                                 /* 0x062768 bra.w $62742 */
L_06276C:
    r->d[0] = set_word(r->d[0], 0x0024u);                          /* 0x06276C move.w #$24,d0 */
L_062770:
    push_long(m, r, r->d[0]);                                      /* 0x062770 movem.l d0,-(a7) */
    push_long(m, r, 0x00062778u);                                  /* 0x062774 jsr $628ca(pc) */
    if (Kk_0628CA(m, r) < 0) return -1;
    push_long(m, r, 0x0006277Cu);                                  /* 0x062778 jsr $628e6(pc) */
    if (Kk_0628E6(m, r) < 0) return -1;
    push_long(m, r, 0x00062780u);                                  /* 0x06277C jsr $62902(pc) */
    if (Kk_062902(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x062780 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    return yield_0622A8(m, r, 0x0001u, 0x0006278Cu);               /* 0x062784..0x062788 move.w #$1,-(a7) ; jsr $a86 */
L_06278C:
    r->a[7] += 2u;                                                 /* 0x06278C addq.l #$2,a7 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));         /* 0x06278E dbra d0,$62770 */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_062770;
    push_long(m, r, 0x00064104u);                                  /* 0x062792 move.l #$64104,-(a7) */
    push_word(m, r, 0x002Bu);                                      /* 0x062798 move.w #$2b,-(a7) */
    push_long(m, r, 0x000627A0u);                                  /* 0x06279C jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;                                                 /* 0x0627A0 addq.l #$6,a7 */
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) | 0x04u)); /* 0x0627A2 bset.b #$2,$67c2(a5) */
L_0627A8:
    push_long(m, r, 0x000627ACu);                                  /* 0x0627A8 jsr $628ca(pc) */
    if (Kk_0628CA(m, r) < 0) return -1;
    push_long(m, r, 0x000627B0u);                                  /* 0x0627AC jsr $628e6(pc) */
    if (Kk_0628E6(m, r) < 0) return -1;
    push_long(m, r, 0x000627B4u);                                  /* 0x0627B0 jsr $62902(pc) */
    if (Kk_062902(m, r) < 0) return -1;
    return yield_0622A8(m, r, 0x0001u, 0x000627BCu);               /* 0x0627B4..0x0627B8 move.w #$1,-(a7) ; jsr $a86 */
L_0627BC:
    r->a[7] += 2u;                                                 /* 0x0627BC addq.l #$2,a7 */
    goto L_0627A8;                                                 /* 0x0627BE bra.w $627a8 */
}
