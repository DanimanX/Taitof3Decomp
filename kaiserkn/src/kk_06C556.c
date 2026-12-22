/* ROM 0x06C556: scene before a CPU match (fighter number D5 from A5+0x3222/0x3422, 11 or 12 for the bosses): loads the palettes and
 * tiles, starts the scene task 0x56, plays the script and waits for the A5+0x67C2 flags, then fades out and frees everything. Yields
 * between the steps; the local routines 0x06C904, 0x06C918 and 0x06C94E yield too. */
#include "kk_auto.h"

static uint32_t set_byte(uint32_t reg, uint8_t byte)
{
    return (reg & 0xFFFFFF00u) | byte;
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

/* move.l #entry,-(a7) ; move.w #type,-(a7) ; jsr $c56.w ; addq.l #6,a7: start a task */
static int spawn(const f3mem_t *m, f3regs_t *r, uint32_t entry, uint16_t type, uint32_t ret)
{
    push_long(m, r, entry);
    push_word(m, r, type);
    if (call(m, r, ret, Kk_000C56) < 0) return -1;
    r->a[7] += 6u;
    return 0;
}

/* jsr to a routine that can yield inside: r->pc is 0xA86 afterwards when it did */
static int enter(const f3mem_t *m, f3regs_t *r, uint32_t ret, uint32_t entry, int (*fn)(const f3mem_t *, f3regs_t *))
{
    push_long(m, r, ret);
    r->pc = entry;
    return fn(m, r);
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

/* ROM 0x0024FE: clear the tile page at 0x611000 and its line table at 0x62A200. */
static int sKk_0024FE(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00611000u;                                          /* 0x0024FE lea.l $611000.l, a0 */
    r->d[1] = 0x00001000u;                                          /* 0x002504 move.l #$1000, d1 */
    push_long(m, r, 0x00002510u);                                   /* 0x00250A jsr $1fc4.l */
    if (Kk_001FC4(m, r) < 0) return -1;
    r->a[0] = 0x0062A200u;                                          /* 0x002510 lea.l $62a200.l, a0 */
    r->d[1] = 0x00000200u;                                          /* 0x002516 move.l #$200, d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                           /* 0x00251C move.w #$3f, d0 */
    return Kk_001FC6(m, r);                                         /* 0x002520 jmp $1fc6.l */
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

int Kk_06C556(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x06C598u: goto L_06C598;
    case 0x06C5C0u: goto L_06C5C0;
    case 0x06C5C8u: goto L_06C5C8;
    case 0x06C5D8u: goto L_06C5D8;
    case 0x06C5EAu: goto L_06C5EA;
    case 0x06C5FAu: goto L_06C5FA;
    case 0x06C602u: goto L_06C602;
    case 0x06C640u: goto L_06C640;
    case 0x06C646u: goto L_06C646;
    case 0x06C64Eu: goto L_06C64E;
    case 0x06C66Au: goto L_06C66A;
    case 0x06C6A4u: goto L_06C6A4;
    case 0x06C6BAu: goto L_06C6BA;
    case 0x06C6E8u: goto L_06C6E8;
    case 0x06C71Eu: goto L_06C71E;
    case 0x06C726u: goto L_06C726;
    case 0x06C782u: goto L_06C782;
    case 0x06C78Au: goto L_06C78A;
    case 0x06C7A2u: goto L_06C7A2;
    case 0x06C7DAu: goto L_06C7DA;
    case 0x06C800u: goto L_06C800;
    case 0x06C810u: goto L_06C810;
    case 0x06C82Cu: goto L_06C82C;
    case 0x06C83Cu: goto L_06C83C;
    case 0x06C87Au: goto L_06C87A;
    case 0x06C894u: goto L_06C894;
    case 0x06C89Eu: goto L_06C89E;
    case 0x06C8BAu: goto L_06C8BA;
    case 0x06C8DCu: goto L_06C8DC;
    case 0x06C900u: goto L_06C900;
    case 0x06C90Cu: goto L_06C90C;
    case 0x06C946u: goto L_06C946;
    case 0x06C97Cu: goto L_06C97C;
    default: goto L_06C556;
    }

L_06C556:
    r->d[7] = set_byte(r->d[7], 0u);                                /* 0x06C556 clr.b d7 */
    r->d[5] = set_word(r->d[5], 0u);                                /* 0x06C558 clr.w d5 */
    r->d[5] = set_word(r->d[5], rd16(m, a5 + 0x3222u));             /* 0x06C55A move.w $3222(a5), d5 */
    if (rd8(m, a5 + 0x32B1u) != 0u) goto L_06C56E;                  /* 0x06C55E..0x06C562 tst.b $32b1(a5) ; bne.w $6c56e */
    r->d[7] = set_byte(r->d[7], 0xFFu);                             /* 0x06C566 move.b #$ff, d7 */
    r->d[5] = set_word(r->d[5], rd16(m, a5 + 0x3422u));             /* 0x06C56A move.w $3422(a5), d5 */
L_06C56E:
    if (rd16(m, a5 + 0x45ACu) != 0x0009u) goto L_06C582;            /* 0x06C56E..0x06C574 cmpi.w #$9, $45ac(a5) ; bne.b $6c582 */
    r->d[5] = set_word(r->d[5], 0x000Bu);                           /* 0x06C576 move.w #$b, d5 */
    if (rd8(m, a5 + 0x13CDu) == 0u) goto L_06C582;                  /* 0x06C57A..0x06C57E tst.b $13cd(a5) ; beq.b $6c582 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] + 0x0001u)); /* 0x06C580 addq.w #$1, d5 */
L_06C582:
    push_long(m, r, r->d[7]);                                       /* 0x06C582 movem.l d5-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    wr8(m, a5 + 0x67C2u, 0u);                                       /* 0x06C586 clr.b $67c2(a5) */
    if (call(m, r, 0x0006C590u, Kk_0003D2) < 0) return -1;          /* 0x06C58A jsr $3d2.l */
    return yield(m, r, 0x0001u, 0x0006C598u);                       /* 0x06C590..0x06C594 move.w #$1, -(a7) ; jsr $a86.w */
L_06C598:
    r->a[7] += 2u;                                                  /* 0x06C598 addq.l #$2, a7 */
    pop_long(m, r, &r->d[5]);                                       /* 0x06C59A movem.l (a7)+, d5-d7 */
    pop_long(m, r, &r->d[6]);
    pop_long(m, r, &r->d[7]);
    push_long(m, r, r->d[7]);                                       /* 0x06C59E movem.l d5-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[5]);                 /* 0x06C5A2 move.w d5, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 2)); /* 0x06C5A4 lsl.w #$2, d0 */
    r->a[0] = 0x0006CA74u;                                          /* 0x06C5A6 lea.l $6ca74.l, a0 */
    r->a[1] = rd32(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[0]); /* 0x06C5AC movea.l (a0, d0.w), a1 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[5]);                 /* 0x06C5B0 move.w d5, d0 */
    r->d[1] = set_word(r->d[1], 0x003Au);                           /* 0x06C5B2 move.w #$3a, d1 */
    r->a[0] = 0x0006C9C6u;                                          /* 0x06C5B6 lea.l $6c9c6(pc), a0 */
    if (enter(m, r, 0x0006C5C0u, 0x00064F20u, Kk_064F20) < 0) return -1; /* 0x06C5BA jsr $64f20.l */
    if (r->pc == 0x00000A86u) return 0;
L_06C5C0:
    return yield(m, r, 0x0001u, 0x0006C5C8u);                       /* 0x06C5C0..0x06C5C4 move.w #$1, -(a7) ; jsr $a86.w */
L_06C5C8:
    r->a[7] += 2u;                                                  /* 0x06C5C8 addq.l #$2, a7 */
    if (call(m, r, 0x0006C5D0u, Kk_064F06) < 0) return -1;          /* 0x06C5CA jsr $64f06.l */
    return yield(m, r, 0x0001u, 0x0006C5D8u);                       /* 0x06C5D0..0x06C5D4 move.w #$1, -(a7) ; jsr $a86.w */
L_06C5D8:
    r->a[7] += 2u;                                                  /* 0x06C5D8 addq.l #$2, a7 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[5]);                 /* 0x06C5DA move.w d5, d0 */
    r->d[1] = set_word(r->d[1], 0x01C0u);                           /* 0x06C5DC move.w #$1c0, d1 */
    r->a[0] = 0x0006C9FAu;                                          /* 0x06C5E0 lea.l $6c9fa(pc), a0 */
    if (enter(m, r, 0x0006C5EAu, 0x00064F20u, Kk_064F20) < 0) return -1; /* 0x06C5E4 jsr $64f20.l */
    if (r->pc == 0x00000A86u) return 0;
L_06C5EA:
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[5]);                 /* 0x06C5EA move.w d5, d0 */
    r->d[1] = set_word(r->d[1], 0x0118u);                           /* 0x06C5EC move.w #$118, d1 */
    r->a[0] = 0x0006CA2Eu;                                          /* 0x06C5F0 lea.l $6ca2e(pc), a0 */
    if (enter(m, r, 0x0006C5FAu, 0x00064F20u, Kk_064F20) < 0) return -1; /* 0x06C5F4 jsr $64f20.l */
    if (r->pc == 0x00000A86u) return 0;
L_06C5FA:
    return yield(m, r, 0x0001u, 0x0006C602u);                       /* 0x06C5FA..0x06C5FE move.w #$1, -(a7) ; jsr $a86.w */
L_06C602:
    r->a[7] += 2u;                                                  /* 0x06C602 addq.l #$2, a7 */
    pop_long(m, r, &r->d[5]);                                       /* 0x06C604 movem.l (a7)+, d5-d7 */
    pop_long(m, r, &r->d[6]);
    pop_long(m, r, &r->d[7]);
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] & 0x000Fu)); /* 0x06C608 andi.w #$f, d5 */
    r->d[6] = 0x00000000u;                                          /* 0x06C60C moveq #$0, d6 */
    r->a[0] = 0x0006CA66u;                                          /* 0x06C60E lea.l $6ca66(pc), a0 */
    r->d[6] = set_byte(r->d[6], rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[5])); /* 0x06C612 move.b (a0, d5.w), d6 */
    push_long(m, r, r->d[7]);                                       /* 0x06C616 movem.l d5-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    if ((int8_t)(uint8_t)r->d[6] < 0) goto L_06C66C;                /* 0x06C61A..0x06C61C tst.b d6 ; bmi.b $6c66c */
    r->d[1] = set_word(r->d[1], 0x0000u);                           /* 0x06C61E move.w #$0, d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[5]);                 /* 0x06C622 move.w d5, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 2)); /* 0x06C624 lsl.w #$2, d0 */
    r->a[0] = 0x0006CA74u;                                          /* 0x06C626 lea.l $6ca74.l, a0 */
    r->a[0] = rd32(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[0]); /* 0x06C62C movea.l (a0, d0.w), a0 */
    if (r->a[0] == 0u) goto L_06C66C;                               /* 0x06C630..0x06C632 tst.l a0 ; beq.b $6c66c */
    r->d[0] = set_word(r->d[0], 0x0000u);                           /* 0x06C634 move.w #$0, d0 */
    if ((uint8_t)r->d[6] == 0u) goto L_06C642;                      /* 0x06C638..0x06C63A tst.b d6 ; beq.b $6c642 */
    push_long(m, r, 0x0006C640u); goto L_06C94E;                    /* 0x06C63C jsr $6c94e(pc) */
L_06C640:
    goto L_06C662;                                                  /* 0x06C640 bra.b $6c662 */
L_06C642:
    push_long(m, r, 0x0006C646u); goto L_06C918;                    /* 0x06C642 jsr $6c918(pc) */
L_06C646:
    return yield(m, r, 0x0001u, 0x0006C64Eu);                       /* 0x06C646..0x06C64A move.w #$1, -(a7) ; jsr $a86.w */
L_06C64E:
    r->a[7] += 2u;                                                  /* 0x06C64E addq.l #$2, a7 */
    r->a[0] = 0x0006B9D2u;                                          /* 0x06C650 lea.l $6b9d2.l, a0 */
    r->d[0] = 0x03A0001Fu;                                          /* 0x06C656 move.l #$3a0001f, d0 */
    if (call(m, r, 0x0006C662u, Kk_0027FA) < 0) return -1;          /* 0x06C65C jsr $27fa.l */
L_06C662:
    return yield(m, r, 0x0001u, 0x0006C66Au);                       /* 0x06C662..0x06C666 move.w #$1, -(a7) ; jsr $a86.w */
L_06C66A:
    r->a[7] += 2u;                                                  /* 0x06C66A addq.l #$2, a7 */
L_06C66C:
    pop_long(m, r, &r->d[5]);                                       /* 0x06C66C movem.l (a7)+, d5-d7 */
    pop_long(m, r, &r->d[6]);
    pop_long(m, r, &r->d[7]);
    push_long(m, r, r->d[7]);                                       /* 0x06C670 movem.l d5-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    if ((int8_t)(uint8_t)r->d[6] < 0) goto L_06C67C;                /* 0x06C674..0x06C676 tst.b d6 ; bmi.b $6c67c */
    if ((uint8_t)r->d[6] == 0u) goto L_06C68C; else goto L_06C6A6;  /* 0x06C678..0x06C67A beq.b $6c68c ; bra.b $6c6a6 */
L_06C67C:
    if (call(m, r, 0x0006C682u, sKk_0024D6) < 0) return -1;         /* 0x06C67C jsr $24d6.l */
    wr32(m, a5 - 0x7EE4u, 0u);                                      /* 0x06C682 clr.l -$7ee4(a5) */
    wr32(m, a5 - 0x7EECu, 0u); goto L_06C6A6;                       /* 0x06C686 clr.l -$7eec(a5) ; 0x06C68A bra.b $6c6a6 */
L_06C68C:
    r->a[0] = 0x00065622u;                                          /* 0x06C68C lea.l $65622.l, a0 */
    r->d[0] = set_word(r->d[0], 0x8000u);                           /* 0x06C692 move.w #$8000, d0 */
    if (call(m, r, 0x0006C69Cu, Kk_065640) < 0) return -1;          /* 0x06C696 jsr $65640.l */
    return yield(m, r, 0x0001u, 0x0006C6A4u);                       /* 0x06C69C..0x06C6A0 move.w #$1, -(a7) ; jsr $a86.w */
L_06C6A4:
    r->a[7] += 2u;                                                  /* 0x06C6A4 addq.l #$2, a7 */
L_06C6A6:
    if (call(m, r, 0x0006C6ACu, Kk_055382) < 0) return -1;          /* 0x06C6A6 jsr $55382.l */
    if (call(m, r, 0x0006C6B2u, sKk_0024FE) < 0) return -1;         /* 0x06C6AC jsr $24fe.l */
    return yield(m, r, 0x0001u, 0x0006C6BAu);                       /* 0x06C6B2..0x06C6B6 move.w #$1, -(a7) ; jsr $a86.w */
L_06C6BA:
    r->a[7] += 2u;                                                  /* 0x06C6BA addq.l #$2, a7 */
    if (call(m, r, 0x0006C6C2u, sKk_002526) < 0) return -1;         /* 0x06C6BC jsr $2526.l */
    if (call(m, r, 0x0006C6C8u, Kk_002578) < 0) return -1;          /* 0x06C6C2 jsr $2578.l */
    wr32(m, a5 - 0x7ED4u, 0u);                                      /* 0x06C6C8 clr.l -$7ed4(a5) */
    wr32(m, a5 - 0x7EDCu, 0u);                                      /* 0x06C6CC clr.l -$7edc(a5) */
    wr32(m, a5 - 0x7EC4u, 0u);                                      /* 0x06C6D0 clr.l -$7ec4(a5) */
    wr32(m, a5 - 0x7ECCu, 0u);                                      /* 0x06C6D4 clr.l -$7ecc(a5) */
    wr32(m, a5 - 0x7EB4u, 0u);                                      /* 0x06C6D8 clr.l -$7eb4(a5) */
    wr32(m, a5 - 0x7EBCu, 0u);                                      /* 0x06C6DC clr.l -$7ebc(a5) */
    return yield(m, r, 0x0001u, 0x0006C6E8u);                       /* 0x06C6E0..0x06C6E4 move.w #$1, -(a7) ; jsr $a86.w */
L_06C6E8:
    r->a[7] += 2u;                                                  /* 0x06C6E8 addq.l #$2, a7 */
    pop_long(m, r, &r->d[5]);                                       /* 0x06C6EA movem.l (a7)+, d5-d7 */
    pop_long(m, r, &r->d[6]);
    pop_long(m, r, &r->d[7]);
    push_long(m, r, r->d[7]);                                       /* 0x06C6EE movem.l d5-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    wr8(m, a5 + 0x6A63u, 0x00u);                                    /* 0x06C6F2 move.b #$0, $6a63(a5) */
    wr16(m, a5 + 0x6732u, 0x0028u);                                 /* 0x06C6F8 move.w #$28, $6732(a5) */
    wr16(m, a5 - 0x1E96u, 0u);                                      /* 0x06C6FE clr.w -$1e96(a5) */
    if (rd16(m, 0x001FFFFEu) == 0x0001u) goto L_06C718;             /* 0x06C702..0x06C70A cmpi.w #$1, $1ffffe.l ; beq.b $6c718 */
    wr16(m, a5 - 0x1E96u, 0x0001u);                                 /* 0x06C70C move.w #$1, -$1e96(a5) */
    wr16(m, a5 + 0x6732u, 0x004Au);                                 /* 0x06C712 move.w #$4a, $6732(a5) */
L_06C718:
    if (enter(m, r, 0x0006C71Eu, 0x0005C570u, Kk_05C570) < 0) return -1; /* 0x06C718 jsr $5c570.l */
    if (r->pc == 0x00000A86u) return 0;
L_06C71E:
    return yield(m, r, 0x0001u, 0x0006C726u);                       /* 0x06C71E..0x06C722 move.w #$1, -(a7) ; jsr $a86.w */
L_06C726:
    r->a[7] += 2u;                                                  /* 0x06C726 addq.l #$2, a7 */
    pop_long(m, r, &r->d[5]);                                       /* 0x06C728 movem.l (a7)+, d5-d7 */
    pop_long(m, r, &r->d[6]);
    pop_long(m, r, &r->d[7]);
    push_long(m, r, r->d[7]);                                       /* 0x06C72C movem.l d5-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    if ((int16_t)(uint16_t)r->d[5] >= (int16_t)0x000Bu) goto L_06C752; /* 0x06C730..0x06C734 cmpi.w #$b, d5 ; bge.b $6c752 */
    if ((uint8_t)r->d[6] == 0u) goto L_06C752;                      /* 0x06C736..0x06C738 tst.b d6 ; beq.b $6c752 */
    r->a[0] = 0x0006547Eu;                                          /* 0x06C73A lea.l $6547e.l, a0 */
    r->d[0] = set_word(r->d[0], 0x8000u);                           /* 0x06C740 move.w #$8000, d0 */
    if (call(m, r, 0x0006C74Au, Kk_065640) < 0) return -1;          /* 0x06C744 jsr $65640.l */
    wr32(m, a5 - 0x7EE4u, 0u);                                      /* 0x06C74A clr.l -$7ee4(a5) */
    wr32(m, a5 - 0x7EECu, 0u);                                      /* 0x06C74E clr.l -$7eec(a5) */
L_06C752:
    pop_long(m, r, &r->d[5]);                                       /* 0x06C752 movem.l (a7)+, d5-d7 */
    pop_long(m, r, &r->d[6]);
    pop_long(m, r, &r->d[7]);
    push_long(m, r, r->d[7]);                                       /* 0x06C756 movem.l d5-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[5]);                 /* 0x06C75A move.w d5, d0 */
    push_long(m, r, r->d[0]);                                       /* 0x06C75C move.l d0, -(a7) */
    push_word(m, r, 0x0056u);                                       /* 0x06C75E move.w #$56, -(a7) */
    if (call(m, r, 0x0006C766u, Kk_000C4C) < 0) return -1;          /* 0x06C762 jsr $c4c.w */
    r->a[7] += 6u;                                                  /* 0x06C766 addq.l #$6, a7 */
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) | 0x40u));  /* 0x06C768 bset.b #$6, $67c2(a5) */
    pop_long(m, r, &r->d[5]);                                       /* 0x06C76E movem.l (a7)+, d5-d7 */
    pop_long(m, r, &r->d[6]);
    pop_long(m, r, &r->d[7]);
    push_long(m, r, r->d[7]);                                       /* 0x06C772 movem.l d5-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    if ((int16_t)(uint16_t)r->d[5] < (int16_t)0x000Bu) goto L_06C78E; /* 0x06C776..0x06C77A cmpi.w #$b, d5 ; blt.b $6c78e */
    push_long(m, r, 0x0006C782u); r->pc = 0x0000A8FEu; return 0;    /* 0x06C77C jsr $a8fe.l */
L_06C782:
    return yield(m, r, 0x0010u, 0x0006C78Au);                       /* 0x06C782..0x06C786 move.w #$10, -(a7) ; jsr $a86.w */
L_06C78A:
    r->a[7] += 2u; goto L_06C7CC;                                   /* 0x06C78A addq.l #$2, a7 ; 0x06C78C bra.b $6c7cc */
L_06C78E:
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] + (uint16_t)r->d[5])); /* 0x06C78E add.w d5, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] + (uint16_t)r->d[5])); /* 0x06C790 add.w d5, d5 */
    r->a[0] = 0x0006CB00u;                                          /* 0x06C792 lea.l $6cb00.l, a0 */
    r->a[0] = rd32(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[5]); /* 0x06C798 movea.l (a0, d5.w), a0 */
    if (enter(m, r, 0x0006C7A2u, 0x0006A782u, Kk_06A782) < 0) return -1; /* 0x06C79C jsr $6a782.l */
    if (r->pc == 0x00000A86u) return 0;
L_06C7A2:
    pop_long(m, r, &r->d[5]);                                       /* 0x06C7A2 movem.l (a7)+, d5-d7 */
    pop_long(m, r, &r->d[6]);
    pop_long(m, r, &r->d[7]);
    push_long(m, r, r->d[7]);                                       /* 0x06C7A6 movem.l d5-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    if ((uint8_t)r->d[6] != 0u) goto L_06C7CC;                      /* 0x06C7AA..0x06C7AC tst.b d6 ; bne.b $6c7cc */
    wr32(m, a5 - 0x7EE4u, 0u);                                      /* 0x06C7AE clr.l -$7ee4(a5) */
    wr32(m, a5 - 0x7EECu, 0u);                                      /* 0x06C7B2 clr.l -$7eec(a5) */
    if (call(m, r, 0x0006C7BCu, sKk_0024D6) < 0) return -1;         /* 0x06C7B6 jsr $24d6.l */
    r->a[0] = 0x0006547Eu;                                          /* 0x06C7BC lea.l $6547e.l, a0 */
    r->d[0] = set_word(r->d[0], 0x8000u);                           /* 0x06C7C2 move.w #$8000, d0 */
    if (call(m, r, 0x0006C7CCu, Kk_065640) < 0) return -1;          /* 0x06C7C6 jsr $65640.l */
L_06C7CC:
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) & ~0x40u)); /* 0x06C7CC bclr.b #$6, $67c2(a5) */
    return yield(m, r, 0x0001u, 0x0006C7DAu);                       /* 0x06C7D2..0x06C7D6 move.w #$1, -(a7) ; jsr $a86.w */
L_06C7DA:
    r->a[7] += 2u;                                                  /* 0x06C7DA addq.l #$2, a7 */
    pop_long(m, r, &r->d[5]);                                       /* 0x06C7DC movem.l (a7)+, d5-d7 */
    pop_long(m, r, &r->d[6]);
    pop_long(m, r, &r->d[7]);
    push_long(m, r, r->d[7]);                                       /* 0x06C7E0 movem.l d5-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    r->d[0] = 0x00000000u;                                          /* 0x06C7E4 moveq #$0, d0 */
L_06C7E6:
    if ((rd8(m, a5 + 0x67C2u) & 0x04u) != 0u) goto L_06C806;        /* 0x06C7E6..0x06C7EC btst.b #$2, $67c2(a5) ; bne.b $6c806 */
    if (call(m, r, 0x0006C7F4u, Kk_05FC5E) < 0) return -1;          /* 0x06C7EE jsr $5fc5e.l */
    if ((uint8_t)r->d[0] == 0u) goto L_06C806;                      /* 0x06C7F4..0x06C7F6 tst.b d0 ; beq.b $6c806 */
    return yield(m, r, 0x0001u, 0x0006C800u);                       /* 0x06C7F8..0x06C7FC move.w #$1, -(a7) ; jsr $a86.w */
L_06C800:
    r->a[7] += 2u; goto L_06C7E6;                                   /* 0x06C800 addq.l #$2, a7 ; 0x06C802 bra.w $6c7e6 */
L_06C806:
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) | 0x80u));  /* 0x06C806 bset.b #$7, $67c2(a5) */
    push_long(m, r, 0x0006C810u); goto L_06C904;                    /* 0x06C80C jsr $6c904(pc) */
L_06C810:
    push_word(m, r, 0x0056u);                                       /* 0x06C810 move.w #$56, -(a7) */
    if (call(m, r, 0x0006C818u, Kk_000B98) < 0) return -1;          /* 0x06C814 jsr $b98.w */
    r->a[7] += 2u;                                                  /* 0x06C818 addq.l #$2, a7 */
    push_word(m, r, 0x0064u);                                       /* 0x06C81A move.w #$64, -(a7) */
    if (call(m, r, 0x0006C822u, Kk_000B56) < 0) return -1;          /* 0x06C81E jsr $b56.w */
    r->a[7] += 2u;                                                  /* 0x06C822 addq.l #$2, a7 */
    return yield(m, r, 0x0001u, 0x0006C82Cu);                       /* 0x06C824..0x06C828 move.w #$1, -(a7) ; jsr $a86.w */
L_06C82C:
    r->a[7] += 2u;                                                  /* 0x06C82C addq.l #$2, a7 */
    if (call(m, r, 0x0006C834u, Kk_00276A) < 0) return -1;          /* 0x06C82E jsr $276a.l */
    return yield(m, r, 0x0001u, 0x0006C83Cu);                       /* 0x06C834..0x06C838 move.w #$1, -(a7) ; jsr $a86.w */
L_06C83C:
    r->a[7] += 2u;                                                  /* 0x06C83C addq.l #$2, a7 */
    pop_long(m, r, &r->d[5]);                                       /* 0x06C83E movem.l (a7)+, d5-d7 */
    pop_long(m, r, &r->d[6]);
    pop_long(m, r, &r->d[7]);
    if ((uint16_t)r->d[5] == 0x000Bu) goto L_06C8DE;                /* 0x06C842..0x06C846 cmpi.w #$b, d5 ; beq.w $6c8de */
    if (rd8(m, a5 + 0x6A63u) == 0u) goto L_06C862;                  /* 0x06C84A..0x06C84E tst.b $6a63(a5) ; beq.b $6c862 */
    if (spawn(m, r, 0x00064114u, 0x0003u, 0x0006C85Eu) < 0) return -1; else goto L_06C87C; /* 0x06C850..0x06C85E move.l #$64114, -(a7) ; move.w #$3, -(a7) ; jsr $c56.w ; addq.l #$6, a7 ; 0x06C860 bra.b $6c87c */
L_06C862:
    if (spawn(m, r, 0x00064104u, 0x0003u, 0x0006C870u) < 0) return -1; /* 0x06C862..0x06C870 move.l #$64104, -(a7) ; move.w #$3, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    return yield(m, r, 0x0010u, 0x0006C87Au);                       /* 0x06C872..0x06C876 move.w #$10, -(a7) ; jsr $a86.w */
L_06C87A:
    r->a[7] += 2u;                                                  /* 0x06C87A addq.l #$2, a7 */
L_06C87C:
    if (spawn(m, r, 0x0006A8DCu, 0x0003u, 0x0006C88Au) < 0) return -1; /* 0x06C87C..0x06C88A move.l #$6a8dc, -(a7) ; move.w #$3, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    return yield(m, r, 0x0001u, 0x0006C894u);                       /* 0x06C88C..0x06C890 move.w #$1, -(a7) ; jsr $a86.w */
L_06C894:
    r->a[7] += 2u;                                                  /* 0x06C894 addq.l #$2, a7 */
    return yield(m, r, 0x0040u, 0x0006C89Eu);                       /* 0x06C896..0x06C89A move.w #$40, -(a7) ; jsr $a86.w */
L_06C89E:
    r->a[7] += 2u;                                                  /* 0x06C89E addq.l #$2, a7 */
    r->a[0] = 0x0006B9D2u;                                          /* 0x06C8A0 lea.l $6b9d2.l, a0 */
    r->d[0] = 0x0740001Fu;                                          /* 0x06C8A6 move.l #$740001f, d0 */
    if (call(m, r, 0x0006C8B2u, Kk_0027FA) < 0) return -1;          /* 0x06C8AC jsr $27fa.l */
    return yield(m, r, 0x0001u, 0x0006C8BAu);                       /* 0x06C8B2..0x06C8B6 move.w #$1, -(a7) ; jsr $a86.w */
L_06C8BA:
    r->a[7] += 2u;                                                  /* 0x06C8BA addq.l #$2, a7 */
    wr32(m, a5 - 0x7ED4u, 0u);                                      /* 0x06C8BC clr.l -$7ed4(a5) */
    wr32(m, a5 - 0x7EDCu, 0u);                                      /* 0x06C8C0 clr.l -$7edc(a5) */
    r->a[0] = 0x0006562Cu;                                          /* 0x06C8C4 lea.l $6562c.l, a0 */
    r->d[0] = set_word(r->d[0], 0x8000u);                           /* 0x06C8CA move.w #$8000, d0 */
    if (call(m, r, 0x0006C8D4u, Kk_065640) < 0) return -1;          /* 0x06C8CE jsr $65640.l */
    return yield(m, r, 0x0001u, 0x0006C8DCu);                       /* 0x06C8D4..0x06C8D8 move.w #$1, -(a7) ; jsr $a86.w */
L_06C8DC:
    r->a[7] += 2u;                                                  /* 0x06C8DC addq.l #$2, a7 */
L_06C8DE:
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) & ~0x01u)); /* 0x06C8DE bclr.b #$0, $67c2(a5) */
    push_word(m, r, 0x0056u);                                       /* 0x06C8E4 move.w #$56, -(a7) */
    if (call(m, r, 0x0006C8ECu, Kk_000B56) < 0) return -1;          /* 0x06C8E8 jsr $b56.w */
    r->a[7] += 2u;                                                  /* 0x06C8EC addq.l #$2, a7 */
    push_word(m, r, 0x0003u);                                       /* 0x06C8EE move.w #$3, -(a7) */
    if (call(m, r, 0x0006C8F6u, Kk_000B56) < 0) return -1;          /* 0x06C8F2 jsr $b56.w */
    r->a[7] += 2u;                                                  /* 0x06C8F6 addq.l #$2, a7 */
    return yield(m, r, 0x0001u, 0x0006C900u);                       /* 0x06C8F8..0x06C8FC move.w #$1, -(a7) ; jsr $a86.w */
L_06C900:
    r->a[7] += 2u;                                                  /* 0x06C900 addq.l #$2, a7 */
    goto RTS;                                                       /* 0x06C902 rts */
L_06C904:
    return yield(m, r, 0x0001u, 0x0006C90Cu);                       /* 0x06C904..0x06C908 move.w #$1, -(a7) ; jsr $a86.w */
L_06C90C:
    r->a[7] += 2u;                                                  /* 0x06C90C addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x40u) != 0u) goto L_06C904;        /* 0x06C90E..0x06C914 btst.b #$6, $67c2(a5) ; bne.b $6c904 */
    goto RTS;                                                       /* 0x06C916 rts */
L_06C918:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0])); r->a[0] += 2u;   /* 0x06C918 move.w (a0)+, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_06C94C;                     /* 0x06C91A beq.b $6c94c */
    push_long(m, r, r->a[0]);                                       /* 0x06C91C movem.l d1/a0, -(a7) */
    push_long(m, r, r->d[1]);
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                    /* 0x06C920 swap d0 */
    r->d[0] = set_word(r->d[0], 0x001Fu);                           /* 0x06C922 move.w #$1f, d0 */
    r->a[0] = 0x0006BA12u;                                          /* 0x06C926 lea.l $6ba12.l, a0 */
    if (call(m, r, 0x0006C932u, Kk_0027FA) < 0) return -1;          /* 0x06C92C jsr $27fa.l */
    pop_long(m, r, &r->d[1]);                                       /* 0x06C932 movem.l (a7)+, d1/a0 */
    pop_long(m, r, &r->a[0]);
    r->d[1] = set_byte(r->d[1], (uint8_t)~(uint8_t)r->d[1]);        /* 0x06C936 not.b d1 */
    if (((uint8_t)r->d[1] & 0x02u) == 0u) goto L_06C918;            /* 0x06C938..0x06C93C btst.b #$1, d1 ; beq.b $6c918 */
    return yield(m, r, 0x0001u, 0x0006C946u);                       /* 0x06C93E..0x06C942 move.w #$1, -(a7) ; jsr $a86.w */
L_06C946:
    r->a[7] += 2u; goto L_06C918;                                   /* 0x06C946 addq.l #$2, a7 ; 0x06C948 bra.w $6c918 */
L_06C94C:
    goto RTS;                                                       /* 0x06C94C rts */
L_06C94E:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0])); r->a[0] += 2u;   /* 0x06C94E move.w (a0)+, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_06C982;                     /* 0x06C950 beq.b $6c982 */
    push_long(m, r, r->a[0]);                                       /* 0x06C952 movem.l d1/a0, -(a7) */
    push_long(m, r, r->d[1]);
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                    /* 0x06C956 swap d0 */
    r->d[0] = set_word(r->d[0], 0x001Fu);                           /* 0x06C958 move.w #$1f, d0 */
    r->a[0] = 0x0006B9D2u;                                          /* 0x06C95C lea.l $6b9d2.l, a0 */
    if (call(m, r, 0x0006C968u, Kk_0027FA) < 0) return -1;          /* 0x06C962 jsr $27fa.l */
    pop_long(m, r, &r->d[1]);                                       /* 0x06C968 movem.l (a7)+, d1/a0 */
    pop_long(m, r, &r->a[0]);
    r->d[1] = set_byte(r->d[1], (uint8_t)~(uint8_t)r->d[1]);        /* 0x06C96C not.b d1 */
    if (((uint8_t)r->d[1] & 0x02u) == 0u) goto L_06C94E;            /* 0x06C96E..0x06C972 btst.b #$1, d1 ; beq.b $6c94e */
    return yield(m, r, 0x0001u, 0x0006C97Cu);                       /* 0x06C974..0x06C978 move.w #$1, -(a7) ; jsr $a86.w */
L_06C97C:
    r->a[7] += 2u; goto L_06C94E;                                   /* 0x06C97C addq.l #$2, a7 ; 0x06C97E bra.w $6c94e */
L_06C982:
    goto RTS;                                                       /* 0x06C982 rts */
RTS:
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;
    switch (r->pc) {                                                /* back to a caller inside this routine */
    case 0x06C640u: goto L_06C640;
    case 0x06C646u: goto L_06C646;
    case 0x06C810u: goto L_06C810;
    default: return 0;
    }
}
