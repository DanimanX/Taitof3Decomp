/* ROM 0x00F300: normal attacks of this character (2 buttons x 3 strengths): on the ground the common close/far routines 0x00EF8A.., in the air action 0x33-0x37 (straight jump) or 0x3D-0x41, then the common air attack. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_00F300(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x00F332u: goto L_00F332;          /* the other buttons and strengths */
    case 0x00F364u: goto L_00F364;          /* the other buttons and strengths */
    case 0x00F396u: goto L_00F396;          /* the other buttons and strengths */
    case 0x00F3F8u: goto L_00F3F8;          /* the other buttons and strengths */
    case 0x00F45Au: goto L_00F45A;          /* the other buttons and strengths */
    default: break;
    }
    if ((int8_t)rd8(m, r->a[2]) >= 0) { r->pc = 0x00EF8Au; return 0; } /* 0x00F300 tst.b (a2) ; 0x00F302 bpl.w $ef8a */
    push_long(m, r, r->d[0]);                                        /* 0x00F306 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0xABu);                              /* 0x00F30A move.w #$ab, d0 */
    CALL(Kk_007C16, 0x007C16u, 0x00F314u);                           /* 0x00F30E jsr $7c16.l */
    r->d[0] = rd32(m, r->a[7]);                                      /* 0x00F314 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    if (rd32(m, r->a[2] + 0x34u) != 0u) goto L_00F328;               /* 0x00F318 tst.l $34(a2) ; 0x00F31C bne.b $f328 */
    wr16(m, r->a[2] + 0x5Au, 0x33u);                                 /* 0x00F31E move.w #$33, $5a(a2) */
    r->pc = 0x005C9Au; return 0;                                     /* 0x00F324 jmp $5c9a.w */
L_00F328:
    wr16(m, r->a[2] + 0x5Au, 0x3Du);                                 /* 0x00F328 move.w #$3d, $5a(a2) */
    r->pc = 0x005C9Au; return 0;                                     /* 0x00F32E jmp $5c9a.w */
L_00F332:
    if ((int8_t)rd8(m, r->a[2]) >= 0) { r->pc = 0x00EFC6u; return 0; } /* 0x00F332 tst.b (a2) ; 0x00F334 bpl.w $efc6 */
    push_long(m, r, r->d[0]);                                        /* 0x00F338 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0xACu);                              /* 0x00F33C move.w #$ac, d0 */
    CALL(Kk_007C16, 0x007C16u, 0x00F346u);                           /* 0x00F340 jsr $7c16.l */
    r->d[0] = rd32(m, r->a[7]);                                      /* 0x00F346 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    if (rd32(m, r->a[2] + 0x34u) != 0u) goto L_00F35A;               /* 0x00F34A tst.l $34(a2) ; 0x00F34E bne.b $f35a */
    wr16(m, r->a[2] + 0x5Au, 0x34u);                                 /* 0x00F350 move.w #$34, $5a(a2) */
    r->pc = 0x005CA8u; return 0;                                     /* 0x00F356 jmp $5ca8.w */
L_00F35A:
    wr16(m, r->a[2] + 0x5Au, 0x3Eu);                                 /* 0x00F35A move.w #$3e, $5a(a2) */
    r->pc = 0x005CA8u; return 0;                                     /* 0x00F360 jmp $5ca8.w */
L_00F364:
    if ((int8_t)rd8(m, r->a[2]) >= 0) { r->pc = 0x00F04Au; return 0; } /* 0x00F364 tst.b (a2) ; 0x00F366 bpl.w $f04a */
    push_long(m, r, r->d[0]);                                        /* 0x00F36A movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0xADu);                              /* 0x00F36E move.w #$ad, d0 */
    CALL(Kk_007C16, 0x007C16u, 0x00F378u);                           /* 0x00F372 jsr $7c16.l */
    r->d[0] = rd32(m, r->a[7]);                                      /* 0x00F378 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    if (rd32(m, r->a[2] + 0x34u) != 0u) goto L_00F38C;               /* 0x00F37C tst.l $34(a2) ; 0x00F380 bne.b $f38c */
    wr16(m, r->a[2] + 0x5Au, 0x35u);                                 /* 0x00F382 move.w #$35, $5a(a2) */
    r->pc = 0x005CB4u; return 0;                                     /* 0x00F388 jmp $5cb4.w */
L_00F38C:
    wr16(m, r->a[2] + 0x5Au, 0x3Fu);                                 /* 0x00F38C move.w #$3f, $5a(a2) */
    r->pc = 0x005CB4u; return 0;                                     /* 0x00F392 jmp $5cb4.w */
L_00F396:
    if ((int8_t)rd8(m, r->a[2]) >= 0) { r->pc = 0x00F0CEu; return 0; } /* 0x00F396 tst.b (a2) ; 0x00F398 bpl.w $f0ce */
    push_long(m, r, r->d[0]);                                        /* 0x00F39C movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0xAEu);                              /* 0x00F3A0 move.w #$ae, d0 */
    CALL(Kk_007C16, 0x007C16u, 0x00F3AAu);                           /* 0x00F3A4 jsr $7c16.l */
    r->d[0] = rd32(m, r->a[7]);                                      /* 0x00F3AA movem.l (a7)+, d0 */
    r->a[7] += 4u;
    push_long(m, r, r->d[0]);                                        /* 0x00F3AE movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x83u);                              /* 0x00F3B2 move.w #$83, d0 */
    CALL(Kk_007C16, 0x007C16u, 0x00F3BCu);                           /* 0x00F3B6 jsr $7c16.l */
    r->d[0] = rd32(m, r->a[7]);                                      /* 0x00F3BC movem.l (a7)+, d0 */
    r->a[7] += 4u;
    push_long(m, r, r->d[0]);                                        /* 0x00F3C0 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0xA5u);                              /* 0x00F3C4 move.w #$a5, d0 */
    CALL(Kk_007C16, 0x007C16u, 0x00F3CEu);                           /* 0x00F3C8 jsr $7c16.l */
    r->d[0] = rd32(m, r->a[7]);                                      /* 0x00F3CE movem.l (a7)+, d0 */
    r->a[7] += 4u;
    if (rd32(m, r->a[2] + 0x34u) != 0u) goto L_00F3E8;               /* 0x00F3D2 tst.l $34(a2) ; 0x00F3D6 bne.b $f3e8 */
    wr16(m, r->a[2] + 0x5Au, 0x36u);                                 /* 0x00F3D8 move.w #$36, $5a(a2) */
    wr16(m, r->a[2] + 0x5Cu, 0xBu);                                  /* 0x00F3DE move.w #$b, $5c(a2) */
    r->pc = 0x005CC0u; return 0;                                     /* 0x00F3E4 jmp $5cc0.w */
L_00F3E8:
    wr16(m, r->a[2] + 0x5Au, 0x40u);                                 /* 0x00F3E8 move.w #$40, $5a(a2) */
    wr16(m, r->a[2] + 0x5Cu, 0xBu);                                  /* 0x00F3EE move.w #$b, $5c(a2) */
    r->pc = 0x005CC0u; return 0;                                     /* 0x00F3F4 jmp $5cc0.w */
L_00F3F8:
    if ((int8_t)rd8(m, r->a[2]) >= 0) { r->pc = 0x00F134u; return 0; } /* 0x00F3F8 tst.b (a2) ; 0x00F3FA bpl.w $f134 */
    push_long(m, r, r->d[0]);                                        /* 0x00F3FE movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0xAEu);                              /* 0x00F402 move.w #$ae, d0 */
    CALL(Kk_007C16, 0x007C16u, 0x00F40Cu);                           /* 0x00F406 jsr $7c16.l */
    r->d[0] = rd32(m, r->a[7]);                                      /* 0x00F40C movem.l (a7)+, d0 */
    r->a[7] += 4u;
    push_long(m, r, r->d[0]);                                        /* 0x00F410 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x84u);                              /* 0x00F414 move.w #$84, d0 */
    CALL(Kk_007C16, 0x007C16u, 0x00F41Eu);                           /* 0x00F418 jsr $7c16.l */
    r->d[0] = rd32(m, r->a[7]);                                      /* 0x00F41E movem.l (a7)+, d0 */
    r->a[7] += 4u;
    push_long(m, r, r->d[0]);                                        /* 0x00F422 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0xA5u);                              /* 0x00F426 move.w #$a5, d0 */
    CALL(Kk_007C16, 0x007C16u, 0x00F430u);                           /* 0x00F42A jsr $7c16.l */
    r->d[0] = rd32(m, r->a[7]);                                      /* 0x00F430 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    if (rd32(m, r->a[2] + 0x34u) != 0u) goto L_00F44A;               /* 0x00F434 tst.l $34(a2) ; 0x00F438 bne.b $f44a */
    wr16(m, r->a[2] + 0x5Au, 0x37u);                                 /* 0x00F43A move.w #$37, $5a(a2) */
    wr16(m, r->a[2] + 0x5Cu, 0xBu);                                  /* 0x00F440 move.w #$b, $5c(a2) */
    r->pc = 0x005CCCu; return 0;                                     /* 0x00F446 jmp $5ccc.w */
L_00F44A:
    wr16(m, r->a[2] + 0x5Au, 0x41u);                                 /* 0x00F44A move.w #$41, $5a(a2) */
    wr16(m, r->a[2] + 0x5Cu, 0xBu);                                  /* 0x00F450 move.w #$b, $5c(a2) */
    r->pc = 0x005CCCu; return 0;                                     /* 0x00F456 jmp $5ccc.w */
L_00F45A:
    push_long(m, r, r->d[0]);                                        /* 0x00F45A movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0xABu);                              /* 0x00F45E move.w #$ab, d0 */
    CALL(Kk_007C16, 0x007C16u, 0x00F468u);                           /* 0x00F462 jsr $7c16.l */
    r->d[0] = rd32(m, r->a[7]);                                      /* 0x00F468 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    wr16(m, r->a[2] + 0x5Au, 0x1Au);                                 /* 0x00F46C move.w #$1a, $5a(a2) */
    r->pc = 0x005BF0u; return 0;                                     /* 0x00F472 jmp $5bf0.w */
}
