/* ROM 0x06F3F0: set up the ending screen (flag A5+0x6AAA = 1): kill the tasks 5 and 9, clear the layers, one step per frame.
 * ROM 0x06F45C: the same for the other ending (A5+0x6AAA = 0xFF): fades the palettes to 0x06E46A instead. */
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

/* jsr: push the return address, run the callee */
static int call(const f3mem_t *m, f3regs_t *r, uint32_t ret, int (*fn)(const f3mem_t *, f3regs_t *))
{
    push_long(m, r, ret);
    return fn(m, r);
}

/* move.w #frames,-(a7) ; jsr $a86.w: end of the segment, the task goes on at resume */
static int yield(const f3mem_t *m, f3regs_t *r, uint16_t frames, uint32_t resume)
{
    push_word(m, r, frames);
    push_long(m, r, resume);
    r->pc = 0x00000A86u;
    return 0;
}

/* ROM 0x0024D6: clear the tile page at 0x610000 and its line table at 0x62A000. */
static int sKk_0024D6(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00610000u;                                          /* 0x0024D6 lea.l $610000.l, a0 */
    r->d[1] = 0x00001000u;                                          /* 0x0024DC move.l #$1000, d1 */
    push_long(m, r, 0x000024E8u);                                   /* 0x0024E2 jsr $1fc4.l */
    if (Kk_001FC4(m, r) < 0) return -1;
    r->a[0] = 0x0062A000u;                                          /* 0x0024E8 lea.l $62a000.l, a0 */
    r->d[1] = 0x00000200u;                                          /* 0x0024EE move.l #$200, d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                           /* 0x0024F4 move.w #$3f, d0 */
    return Kk_001FC6(m, r);                                         /* 0x0024F8 jmp $1fc6.l */
}

/* ROM 0x002526: clear the tile page at 0x612000, its line table, and the line attributes. */
static int sKk_002526(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00612000u;                                          /* 0x002526 lea.l $612000.l, a0 */
    r->d[1] = 0x00001000u;                                          /* 0x00252C move.l #$1000, d1 */
    push_long(m, r, 0x00002538u);                                   /* 0x002532 jsr $1fc4.l */
    if (Kk_001FC4(m, r) < 0) return -1;
    r->a[0] = 0x0062A400u;                                          /* 0x002538 lea.l $62a400.l, a0 */
    r->d[1] = 0x00000200u;                                          /* 0x00253E move.l #$200, d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                           /* 0x002544 move.w #$3f, d0 */
    push_long(m, r, 0x0000254Eu);                                   /* 0x002548 jsr $1fc6.l */
    if (Kk_001FC6(m, r) < 0) return -1;
    r->a[0] = 0x00624400u;                                          /* 0x00254E lea.l $624400.l, a0 */
    r->d[1] = 0x00000200u;                                          /* 0x002554 move.l #$200, d1 */
    push_long(m, r, 0x0000255Eu);                                   /* 0x00255A jsr $25ca(pc) */
    r->d[0] = set_word(r->d[0], 0xFE00u);                           /* 0x0025CA move.w #$fe00, d0 */
    r->d[1] = set_word(r->d[1] >> 1, (uint16_t)((r->d[1] >> 1) - 1u)); /* 0x0025CE..0x0025D0 lsr.l #$1, d1 ; subq.w #$1, d1 */
    do {
        wr16(m, r->a[0], (uint16_t)(rd16(m, r->a[0]) & r->d[0]));   /* 0x0025D2 and.w d0, (a0)+ */
        r->a[0] += 2u;
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));      /* 0x0025D4 dbra d1, $25d2 */
    } while ((uint16_t)r->d[1] != 0xFFFFu);
    r->a[7] += 4u;                                                  /* 0x0025D8 rts */
    r->a[0] = 0x00628400u + (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x7EF8u); /* 0x00255E..0x002564 */
    r->d[0] = set_word(r->d[0], 0x0080u);                           /* 0x002568 move.w #$80, d0 */
    r->d[1] = 0x000001C0u;                                          /* 0x00256C move.l #$1c0, d1 */
    return Kk_001FC6(m, r);                                         /* 0x002572 jmp $1fc6.l */
}

/* ROM 0x002CCE: queue a fill of D0 + 1 words of D1 at A1 (handler 0x002DE2) */
static int sKk_002CCE(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    push_long(m, r, r->d[1]);                                       /* 0x002CCE move.l d1, -(a7) */
    push_long(m, r, 0x00002CD2u);                                   /* 0x002CD0 bsr.b $2c92 */
    pop_long(m, r, &r->d[1]);                                       /* 0x002C92 move.l (a7)+, d1 */
    push_long(m, r, r->a[1]);                                       /* 0x002C94 movem.l a0-a1, -(a7) */
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[1]);                                       /* 0x002C98 move.l d1, -(a7) */
    r->a[0] = a5 - 0x028Cu;                                         /* 0x002C9A lea.l -$28c(a5), a0 */
    r->d[1] = 0x0000000Fu;                                          /* 0x002C9E moveq #$f, d1 */
    while (rd32(m, r->a[0]) != 0u) {                                /* 0x002CA0..0x002CA2 tst.l (a0) ; beq.b $2cac */
        r->a[0] += 0x12u;                                           /* 0x002CA4 lea.l $12(a0), a0 */
        if (!dbra(&r->d[1])) {                                      /* 0x002CA8 dbra d1, $2ca0 */
            r->a[7] += 4u;                                          /* 0x002CAC rts, then 0x002CD2 bne.b $2cfa */
            pop_long(m, r, &r->a[0]);                               /* 0x002CFA movem.l (a7)+, a0-a1 */
            pop_long(m, r, &r->a[1]);
            pop_long(m, r, &r->d[1]);                               /* 0x002CFE movem.l (a7)+, d1 */
            r->a[7] += 4u;                                          /* 0x002D02 rts */
            return 0;
        }
    }
    r->a[7] += 4u;                                                  /* 0x002CAC rts */
    r->a[1] = 0x00002DE2u;                                          /* 0x002CD4 lea.l $2de2(pc), a1 */
    return Kk_002CD8(m, r);
}

int Kk_06F3F0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x06F45Cu: goto L_06F45C;
    case 0x06F42Cu: goto L_06F42C;
    case 0x06F448u: goto L_06F448;
    case 0x06F4B4u: goto L_06F4B4;
    case 0x06F500u: goto L_06F500;
    case 0x06F53Eu: goto L_06F53E;
    case 0x06F554u: goto L_06F554;
    default: goto L_06F3F0;
    }

L_06F3F0:
    wr8(m, a5 + 0x6AAAu, 0x01u);                                    /* 0x06F3F0 move.b #$1, $6aaa(a5) */
    push_word(m, r, 0x0005u);                                       /* 0x06F3F6 move.w #$5, -(a7) */
    if (call(m, r, 0x0006F3FEu, Kk_000CD2) < 0) return -1;          /* 0x06F3FA jsr $cd2.w */
    r->a[7] += 2u;                                                  /* 0x06F3FE addq.l #$2, a7 */
    push_word(m, r, 0x0009u);                                       /* 0x06F400 move.w #$9, -(a7) */
    if (call(m, r, 0x0006F408u, Kk_000CD2) < 0) return -1;          /* 0x06F404 jsr $cd2.w */
    r->a[7] += 2u;                                                  /* 0x06F408 addq.l #$2, a7 */
    r->a[1] = 0x00626200u;                                          /* 0x06F40A lea.l $626200.l, a1 */
    r->a[1] += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u);   /* 0x06F410 adda.w -$7ef8(a5), a1 */
    r->d[0] = 0x00000000u;                                          /* 0x06F414 moveq #$0, d0 */
    r->d[0] = set_word(r->d[0], 0x00DFu);                           /* 0x06F416 move.w #$df, d0 */
    r->d[1] = set_word(r->d[1], 0x0F00u);                           /* 0x06F41A move.w #$f00, d1 */
    if (call(m, r, 0x0006F424u, sKk_002CCE) < 0) return -1;         /* 0x06F41E jsr $2cce.l */
    return yield(m, r, 0x0001u, 0x0006F42Cu);                       /* 0x06F424..0x06F428 move.w #$1, -(a7) ; jsr $a86.w */
L_06F42C:
    r->a[7] += 2u;                                                  /* 0x06F42C addq.l #$2, a7 */
    r->a[0] = 0x000A2E80u;                                          /* 0x06F42E lea.l $a2e80.l, a0 */
    r->d[0] = 0x0740001Fu;                                          /* 0x06F434 move.l #$740001f, d0 */
    if (call(m, r, 0x0006F440u, Kk_0027FA) < 0) return -1;          /* 0x06F43A jsr $27fa.l */
    return yield(m, r, 0x0001u, 0x0006F448u);                       /* 0x06F440..0x06F444 move.w #$1, -(a7) ; jsr $a86.w */
L_06F448:
    r->a[7] += 2u;                                                  /* 0x06F448 addq.l #$2, a7 */
    r->a[0] = 0x0006562Cu;                                          /* 0x06F44A lea.l $6562c.l, a0 */
    r->d[0] = set_word(r->d[0], 0x8000u);                           /* 0x06F450 move.w #$8000, d0 */
    if (call(m, r, 0x0006F45Au, Kk_065640) < 0) return -1; else goto L_06F4B6; /* 0x06F454 jsr $65640.l ; 0x06F45A bra.b $6f4b6 */
L_06F45C:
    wr8(m, 0x00416AAAu, 0xFFu);                                     /* 0x06F45C move.b #$ff, $416aaa.l */
    r->a[0] = 0x0006E46Au;                                          /* 0x06F464 lea.l $6e46a.l, a0 */
    r->d[0] = 0x05E0001Fu;                                          /* 0x06F46A move.l #$5e0001f, d0 */
    if (call(m, r, 0x0006F476u, Kk_0027FA) < 0) return -1;          /* 0x06F470 jsr $27fa.l */
    r->a[0] = 0x0006E46Au;                                          /* 0x06F476 lea.l $6e46a.l, a0 */
    r->d[0] = 0x15A0001Fu;                                          /* 0x06F47C move.l #$15a0001f, d0 */
    if (call(m, r, 0x0006F488u, Kk_0027FA) < 0) return -1;          /* 0x06F482 jsr $27fa.l */
    r->a[0] = 0x0006E46Au;                                          /* 0x06F488 lea.l $6e46a.l, a0 */
    r->d[0] = 0x05C0001Fu;                                          /* 0x06F48E move.l #$5c0001f, d0 */
    if (call(m, r, 0x0006F49Au, Kk_0027FA) < 0) return -1;          /* 0x06F494 jsr $27fa.l */
    r->a[0] = 0x0006E46Au;                                          /* 0x06F49A lea.l $6e46a.l, a0 */
    r->d[0] = 0x15E0001Fu;                                          /* 0x06F4A0 move.l #$15e0001f, d0 */
    if (call(m, r, 0x0006F4ACu, Kk_0027FA) < 0) return -1;          /* 0x06F4A6 jsr $27fa.l */
    return yield(m, r, 0x0001u, 0x0006F4B4u);                       /* 0x06F4AC..0x06F4B0 move.w #$1, -(a7) ; jsr $a86.w */
L_06F4B4:
    r->a[7] += 2u;                                                  /* 0x06F4B4 addq.l #$2, a7 */
L_06F4B6:
    wr32(m, a5 - 0x7ED4u, 0u);                                      /* 0x06F4B6 clr.l -$7ed4(a5) */
    wr32(m, a5 - 0x7EDCu, 0u);                                      /* 0x06F4BA clr.l -$7edc(a5) */
    if (call(m, r, 0x0006F4C4u, sKk_0024D6) < 0) return -1;         /* 0x06F4BE jsr $24d6.l */
    r->a[1] = 0x00628000u;                                          /* 0x06F4C4 lea.l $628000.l, a1 */
    r->a[1] += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u);   /* 0x06F4CA adda.w -$7ef8(a5), a1 */
    r->d[0] = 0x000000DFu;                                          /* 0x06F4CE move.l #$df, d0 */
    r->d[1] = set_word(r->d[1], 0x0080u);                           /* 0x06F4D4 move.w #$80, d1 */
    if (call(m, r, 0x0006F4DEu, sKk_002CCE) < 0) return -1;         /* 0x06F4D8 jsr $2cce.l */
    r->a[1] = 0x00628200u;                                          /* 0x06F4DE lea.l $628200.l, a1 */
    r->a[1] += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u);   /* 0x06F4E4 adda.w -$7ef8(a5), a1 */
    r->d[0] = 0x000000DFu;                                          /* 0x06F4E8 move.l #$df, d0 */
    r->d[1] = set_word(r->d[1], 0x0080u);                           /* 0x06F4EE move.w #$80, d1 */
    if (call(m, r, 0x0006F4F8u, sKk_002CCE) < 0) return -1;         /* 0x06F4F2 jsr $2cce.l */
    return yield(m, r, 0x0001u, 0x0006F500u);                       /* 0x06F4F8..0x06F4FC move.w #$1, -(a7) ; jsr $a86.w */
L_06F500:
    r->a[7] += 2u;                                                  /* 0x06F500 addq.l #$2, a7 */
    r->a[1] = 0x0062B200u;                                          /* 0x06F502 lea.l $62b200.l, a1 */
    r->a[1] += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u);   /* 0x06F508 adda.w -$7ef8(a5), a1 */
    r->d[0] = 0x000000DFu;                                          /* 0x06F50C move.l #$df, d0 */
    r->d[1] = set_word(r->d[1], 0x700Bu);                           /* 0x06F512 move.w #$700b, d1 */
    if (call(m, r, 0x0006F51Cu, sKk_002CCE) < 0) return -1;         /* 0x06F516 jsr $2cce.l */
    r->a[1] = 0x0062B000u;                                          /* 0x06F51C lea.l $62b000.l, a1 */
    r->a[1] += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u);   /* 0x06F522 adda.w -$7ef8(a5), a1 */
    r->d[0] = 0x000000DFu;                                          /* 0x06F526 move.l #$df, d0 */
    r->d[1] = set_word(r->d[1], 0x700Cu);                           /* 0x06F52C move.w #$700c, d1 */
    if (call(m, r, 0x0006F536u, sKk_002CCE) < 0) return -1;         /* 0x06F530 jsr $2cce.l */
    return yield(m, r, 0x0001u, 0x0006F53Eu);                       /* 0x06F536..0x06F53A move.w #$1, -(a7) ; jsr $a86.w */
L_06F53E:
    r->a[7] += 2u;                                                  /* 0x06F53E addq.l #$2, a7 */
    if (call(m, r, 0x0006F546u, sKk_002526) < 0) return -1;         /* 0x06F540 jsr $2526.l */
    if (call(m, r, 0x0006F54Cu, Kk_002578) < 0) return -1;          /* 0x06F546 jsr $2578.l */
    return yield(m, r, 0x0001u, 0x0006F554u);                       /* 0x06F54C..0x06F550 move.w #$1, -(a7) ; jsr $a86.w */
L_06F554:
    r->a[7] += 2u;                                                  /* 0x06F554 addq.l #$2, a7 */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;              /* 0x06F556 rts */
}
