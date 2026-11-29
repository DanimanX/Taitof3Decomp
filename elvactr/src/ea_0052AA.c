/* ROM 0x0052AA: one pass of the 0x005190 sprite-list flush's queue-6 record
 * loop.  Entered with the queue's remaining pass count as a word at (A7);
 * drains that queue through the 0x0052E2 (single-sprite) / 0x00531A (block,
 * four variants) descriptor emitters, then runs the A5+0x1CF0 queue
 * (0x0052B0..0x0052D2) and the 0x0052D8 epilogue: long[A5+0x1CE2] = A6,
 * movem.l (A7)+,D0-D7/A0-A4/A6 and rts.
 *
 *   0052AA  subq.w #1,(A7) ; bpl.b $529a ; addq.w #2,A7
 *   0052B0  D7 = 0x20 - word[A5+0x1CF0] ; beq $52d8
 *   0052BA  D7 -= 1 ; A4 = long[A5+0x1D00] ; push D7 ; pea $52d2
 *   0052C6  A0 = (A4)+ ; D7 = (A0)+ ; beq $52e2 ; bra $531a
 *   0052D2  subq.w #1,(A7) ; bpl $52c2 ; addq.w #2,A7
 *   0052D8  long[A5+0x1CE2] = A6 ; movem.l (A7)+,D0-D7/A0-A4/A6 ; rts
 *
 * The emitters end in their own rts, which pops the pea'd return address
 * back into the loop at 0x52AA / 0x52D2; each iteration consumes one
 * pointer from A4 and that record's first long is the row count D7 (zero
 * selects the single-sprite path).  The 0x5462 family keeps its row counter
 * as a word pushed on the stack, independent of the queue counter. */
#include "ea_auto.h"

static uint32_t swp32(uint32_t v)
{
    return (v << 16) | (v >> 16);
}

static uint32_t ror32(uint32_t v, unsigned n)
{
    n &= 31u;
    return n ? ((v >> n) | (v << (32u - n))) : v;
}

static uint32_t rol32(uint32_t v, unsigned n)
{
    n &= 31u;
    return n ? ((v << n) | (v >> (32u - n))) : v;
}

/* 0x005352 / 0x0053A4 / 0x0053EA / 0x00543A: five words at A6 (16 bytes per
 * sprite) - d0.w, w1, w2, w3, then swap(d0).w ^ xorw - and A6 += 16. */
static void emit_desc(const f3mem_t *m, f3regs_t *r, uint16_t w1, uint16_t w2,
                      uint16_t w3, uint16_t xorw)
{
    uint32_t a6 = r->a[6];
    uint32_t d0 = r->d[0];

    wr16(m, a6, (uint16_t)d0); a6 += 2u;
    wr16(m, a6, w1); a6 += 2u;
    wr16(m, a6, w2); a6 += 2u;
    wr16(m, a6, w3); a6 += 2u;
    d0 = swp32(d0);
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 ^ xorw));
    r->d[0] = d0;
    wr16(m, a6, (uint16_t)d0); a6 += 2u;
    r->a[6] = a6 + 6u;
}

/* 0x0052E2: row count 0 - one sprite from the long at (A0) and five words
 * plus a long at (A4).  A0 is not advanced. */
static void emit_52e2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0], d1 = r->d[1];

    d1 = rd32(m, r->a[0]);                                     /* 0x0052E2 */
    wr16(m, r->a[6], (uint16_t)d1); r->a[6] += 2u;             /* 0x0052E4 */
    d0 = rd32(m, r->a[4]); r->a[4] += 4u;                      /* 0x0052E6 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 << 8));          /* 0x0052E8 lsl.w #8 */
    d0 >>= 8;                                                  /* 0x0052EA lsr.l #8 */
    wr16(m, r->a[6], (uint16_t)d0); r->a[6] += 2u;             /* 0x0052EC */
    d0 = set_word(d0, rd16(m, r->a[4])); r->a[4] += 2u;        /* 0x0052EE */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 & 0x0FFFu));     /* 0x0052F0 */
    wr16(m, r->a[6], (uint16_t)d0); r->a[6] += 2u;             /* 0x0052F4 */
    d0 = set_word(d0, rd16(m, r->a[4])); r->a[4] += 2u;        /* 0x0052F6 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 & 0x0FFFu));     /* 0x0052F8 */
    wr16(m, r->a[6], (uint16_t)d0); r->a[6] += 2u;             /* 0x0052FC */
    d0 = set_word(d0, rd16(m, r->a[4])); r->a[4] += 2u;        /* 0x0052FE */
    d0 = ror32(d0, 8u);                                        /* 0x005300 */
    d0 = set_word(d0, rd16(m, r->a[4])); r->a[4] += 2u;        /* 0x005302 */
    d0 = ror32(d0, 1u);                                        /* 0x005304 */
    d0 = set_word(d0, rd16(m, r->a[4])); r->a[4] += 2u;        /* 0x005306 */
    d0 = rol32(d0, 1u);                                        /* 0x005308 */
    d0 = rol32(d0, 8u);                                        /* 0x00530A */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 & 0x03FFu));     /* 0x00530C */
    d1 = swp32(d1);                                            /* 0x005310 swap d1 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 ^ (uint16_t)d1));/* 0x005312 */
    wr16(m, r->a[6], (uint16_t)d0); r->a[6] += 2u;             /* 0x005314 */
    r->a[6] += 6u;                                             /* 0x005316 */
    r->d[0] = d0;
    r->d[1] = d1;
}

/* 0x00531A: the block emitter.  D6 = next record long; zero selects the
 * 0x005320..0x005460 families (tile word variants), non-zero jumps to the
 * 0x005462 tile-bank family with its own four variants
 * (0x005512 / 0x005592 / 0x00560A / 0x00568C rts). */
static void emit_531a(const f3mem_t *m, f3regs_t *r)
{
    r->d[6] = rd32(m, r->a[4]); r->a[4] += 4u;                 /* 0x00531A */
    if (r->d[6] != 0u) goto L5462;                             /* 0x00531C */

    /* 0x005320: tile word from D7, position long, D4 = 0x10 step */
    r->d[6] = r->d[7];                                         /* 0x005320 */
    r->d[6] = swp32(r->d[6]);                                  /* 0x005322 */
    r->d[5] = rd32(m, r->a[4]); r->a[4] += 4u;                 /* 0x005324 */
    r->d[4] = 0x00000010u;                                     /* 0x005326 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4])); r->a[4] += 2u; /* 0x005328 */
    r->d[3] = ror32(r->d[3], 8u);                              /* 0x00532A */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4])); r->a[4] += 2u; /* 0x00532C */
    if ((uint16_t)r->d[3] != 0u) goto L537A;                   /* 0x00532E */
    r->d[3] = ror32(r->d[3], 1u);                              /* 0x005332 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4])); r->a[4] += 2u; /* 0x005334 */
    if ((uint16_t)r->d[3] != 0u) goto L53CC;                   /* 0x005336 */
    r->d[3] = rol32(r->d[3], 1u);                              /* 0x00533A */
    r->d[3] = rol32(r->d[3], 8u);                              /* 0x00533C */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] & 0x03FFu)); /* 0x00533E */
    r->d[5] &= 0x0FFF0FFFu;                                    /* 0x005342 */

L5348:                                                         /* 0x005348 rows */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[6]);
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[5]);
    r->d[5] = swp32(r->d[5]);                                  /* 0x00534C */
L534E:                                                         /* 0x00534E columns */
    r->d[0] = rd32(m, r->a[0]); r->a[0] += 4u;
    if (r->d[0] != 0u)                                         /* 0x005350 */
        emit_desc(m, r, 0u, (uint16_t)r->d[5], (uint16_t)r->d[2], (uint16_t)r->d[3]);
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[4])); /* 0x005362 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0x0FFFu));  /* 0x005364 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 1u));       /* 0x005368 dbra */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L534E;
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] + (uint16_t)r->d[4])); /* 0x00536C */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] & 0x0FFFu));  /* 0x00536E */
    r->d[5] = swp32(r->d[5]);                                  /* 0x005372 */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] - 1u));       /* 0x005374 dbra */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L5348;
    return;                                                    /* 0x005378 rts */

L537A:                                                         /* 0x00537A second word set */
    r->d[3] = ror32(r->d[3], 1u);
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4])); r->a[4] += 2u;
    if ((uint16_t)r->d[3] != 0u) goto L5412;                   /* 0x00537E */
    r->d[3] = rol32(r->d[3], 1u);                              /* 0x005382 */
    r->d[3] = rol32(r->d[3], 8u);                              /* 0x005384 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] & 0x03FFu)); /* 0x005386 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[7]);            /* 0x00538A move.w d7,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 4)); /* 0x00538C lsl.w #4 */
    r->d[5] = swp32(r->d[5]);                                  /* 0x00538E */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] + (uint16_t)r->d[0])); /* 0x005390 */
    r->d[5] = swp32(r->d[5]);                                  /* 0x005392 */
    r->d[5] &= 0x0FFF0FFFu;                                    /* 0x005394 */

L539A:                                                         /* 0x00539A */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[6]);
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[5]);
    r->d[5] = swp32(r->d[5]);                                  /* 0x00539E */
L53A0:                                                         /* 0x0053A0 */
    r->d[0] = rd32(m, r->a[0]); r->a[0] += 4u;
    if (r->d[0] != 0u)                                         /* 0x0053A2 */
        emit_desc(m, r, 0u, (uint16_t)r->d[5], (uint16_t)r->d[2], (uint16_t)r->d[3]);
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[4])); /* 0x0053B4 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0x0FFFu));  /* 0x0053B6 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 1u));       /* 0x0053BA dbra */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L53A0;
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] - (uint16_t)r->d[4])); /* 0x0053BE */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] & 0x0FFFu));  /* 0x0053C0 */
    r->d[5] = swp32(r->d[5]);                                  /* 0x0053C4 */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] - 1u));       /* 0x0053C6 dbra */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L539A;
    return;                                                    /* 0x0053CA rts */

L53CC:                                                         /* 0x0053CC */
    r->d[3] = rol32(r->d[3], 1u);
    r->d[3] = rol32(r->d[3], 8u);
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] & 0x03FFu)); /* 0x0053D0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[6]);            /* 0x0053D4 move.w d6,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 4)); /* 0x0053D6 lsl.w #4 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] + (uint16_t)r->d[0])); /* 0x0053D8 */
    r->d[5] &= 0x0FFF0FFFu;                                    /* 0x0053DA */

L53E0:                                                         /* 0x0053E0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[6]);
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[5]);
    r->d[5] = swp32(r->d[5]);                                  /* 0x0053E4 */
L53E6:                                                         /* 0x0053E6 */
    r->d[0] = rd32(m, r->a[0]); r->a[0] += 4u;
    if (r->d[0] != 0u)                                         /* 0x0053E8 */
        emit_desc(m, r, 0u, (uint16_t)r->d[5], (uint16_t)r->d[2], (uint16_t)r->d[3]);
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - (uint16_t)r->d[4])); /* 0x0053FA */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0x0FFFu));  /* 0x0053FC */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 1u));       /* 0x005400 dbra */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L53E6;
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] + (uint16_t)r->d[4])); /* 0x005404 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] & 0x0FFFu));  /* 0x005406 */
    r->d[5] = swp32(r->d[5]);                                  /* 0x00540A */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] - 1u));       /* 0x00540C dbra */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L53E0;
    return;                                                    /* 0x005410 rts */

L5412:                                                         /* 0x005412 */
    r->d[3] = rol32(r->d[3], 1u);
    r->d[3] = rol32(r->d[3], 8u);
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] & 0x03FFu)); /* 0x005416 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[7]);            /* 0x00541A move.w d7,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 4)); /* 0x00541C */
    r->d[5] = swp32(r->d[5]);                                  /* 0x00541E */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] + (uint16_t)r->d[0])); /* 0x005420 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[6]);            /* 0x005422 move.w d6,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 4)); /* 0x005424 */
    r->d[5] = swp32(r->d[5]);                                  /* 0x005426 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] + (uint16_t)r->d[0])); /* 0x005428 */
    r->d[5] &= 0x0FFF0FFFu;                                    /* 0x00542A */

L5430:                                                         /* 0x005430 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[6]);
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[5]);
    r->d[5] = swp32(r->d[5]);                                  /* 0x005434 */
L5436:                                                         /* 0x005436 */
    r->d[0] = rd32(m, r->a[0]); r->a[0] += 4u;
    if (r->d[0] != 0u)                                         /* 0x005438 */
        emit_desc(m, r, 0u, (uint16_t)r->d[5], (uint16_t)r->d[2], (uint16_t)r->d[3]);
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - (uint16_t)r->d[4])); /* 0x00544A */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0x0FFFu));  /* 0x00544C */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 1u));       /* 0x005450 dbra */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L5436;
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] - (uint16_t)r->d[4])); /* 0x005454 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] & 0x0FFFu));  /* 0x005456 */
    r->d[5] = swp32(r->d[5]);                                  /* 0x00545A */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] - 1u));       /* 0x00545C dbra */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L5430;
    return;                                                    /* 0x005460 rts */

L5462:                                                         /* 0x005462 D6 != 0: tile bank */
    r->d[5] = r->d[6];                                         /* 0x005462 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] << 8)); /* 0x005464 lsl.w #8 */
    r->d[6] >>= 8;                                             /* 0x005466 lsr.l #8 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] & 0xFFF0u)); /* 0x005468 */
    r->a[3] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[6];   /* 0x00546C movea.w d6,a3 */
    r->d[5] &= 0x00FF00FFu;                                    /* 0x00546E */
    r->d[4] = r->d[5];                                         /* 0x005474 */
    r->d[4] = swp32(r->d[4]);                                  /* 0x005476 */
    r->d[5] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[5];   /* 0x005478 ext.l d5 */
    r->d[4] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[4];   /* 0x00547A ext.l d4 */
    r->d[5] = set_word(r->d[5], (uint16_t)(uint8_t)~((uint8_t)r->d[5])); /* 0x00547C not.b */
    r->d[4] = set_word(r->d[4], (uint16_t)(uint8_t)~((uint8_t)r->d[4])); /* 0x00547E not.b */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] + 1u));      /* 0x005480 */
    r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] + 1u));      /* 0x005482 */
    r->d[3] = set_word(r->d[3], 0x8000u);                      /* 0x005484 */
    r->d[2] = set_word(r->d[2], 0x8000u);                      /* 0x005488 */
    r->d[3] = swp32(r->d[3]);                                  /* 0x00548C */
    r->d[2] = swp32(r->d[2]);                                  /* 0x00548E */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4])); r->a[4] += 2u; /* 0x005490 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4])); r->a[4] += 2u; /* 0x005492 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4])); r->a[4] += 2u; /* 0x005494 */
    r->d[1] = ror32(r->d[1], 8u);                              /* 0x005496 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4])); r->a[4] += 2u; /* 0x005498 */
    if ((uint16_t)r->d[1] != 0u) goto L5514;                   /* 0x00549A */
    r->d[1] = ror32(r->d[1], 1u);                              /* 0x00549E */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4])); r->a[4] += 2u; /* 0x0054A0 */
    if ((uint16_t)r->d[1] != 0u) goto L5594;                   /* 0x0054A2 */
    r->d[1] = rol32(r->d[1], 1u);                              /* 0x0054A6 */
    r->d[1] = rol32(r->d[1], 8u);                              /* 0x0054A8 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x03FFu)); /* 0x0054AA */
    push_word(m, r, (uint16_t)r->d[7]);                        /* 0x0054AE */
    r->d[7] = swp32(r->d[7]);                                  /* 0x0054B0 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] & 0x0FFFu)); /* 0x0054B2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0x0FFFu)); /* 0x0054B6 */
    r->d[5] = ror32(r->d[5], 4u);                              /* 0x0054BA */
    r->d[4] = ror32(r->d[4], 4u);                              /* 0x0054BC */
    r->d[5] = swp32(r->d[5]);                                  /* 0x0054BE */
    r->d[4] = swp32(r->d[4]);                                  /* 0x0054C0 */
    r->a[1] = r->d[5];                                         /* 0x0054C2 */
    r->a[2] = r->d[2];                                         /* 0x0054C4 */

L54C6:                                                         /* 0x0054C6 rows */
    r->d[6] = r->a[2];
    r->d[2] = r->a[2];
    r->d[6] = swp32(r->d[6]);                                  /* 0x0054CA */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[7]);            /* 0x0054CC move.w d7,d5 */
L54CE:                                                         /* 0x0054CE columns */
    r->d[0] = rd32(m, r->a[0]); r->a[0] += 4u;
    if (r->d[0] != 0u)                                         /* 0x0054D0 */
        emit_desc(m, r, (uint16_t)r->a[3], (uint16_t)r->d[3], (uint16_t)r->d[2], (uint16_t)r->d[1]);
    r->d[0] = r->d[4];                                         /* 0x0054E2 */
    r->d[0] = swp32(r->d[0]);                                  /* 0x0054E4 */
    {
        uint32_t s = (uint32_t)(uint16_t)r->d[6] + (uint32_t)(uint16_t)r->d[4];
        r->d[6] = set_word(r->d[6], (uint16_t)s);              /* 0x0054E6 add.w d4,d6 */
        if (s > 0xFFFFu)                                       /* 0x0054E8 bcc */
            r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 1u));
    }
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[0])); /* 0x0054EE */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0x0FFFu));  /* 0x0054F0 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] - 1u));       /* 0x0054F4 dbra */
    if ((uint16_t)r->d[5] != 0xFFFFu) goto L54CE;
    r->d[0] = r->a[1];                                         /* 0x0054F8 */
    r->d[0] = swp32(r->d[0]);                                  /* 0x0054FA */
    r->d[3] = swp32(r->d[3]);                                  /* 0x0054FC */
    {
        uint32_t s = (uint32_t)(uint16_t)r->d[3] + (uint32_t)(uint16_t)r->a[1];
        r->d[3] = set_word(r->d[3], (uint16_t)s);              /* 0x0054FE add.w a1,d3 */
        if (s > 0xFFFFu)                                       /* 0x005500 bcc */
            r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 1u));
    }
    r->d[3] = swp32(r->d[3]);                                  /* 0x005504 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[0])); /* 0x005506 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] & 0x0FFFu));  /* 0x005508 */
    {
        uint16_t w = (uint16_t)(rd16(m, r->a[7]) - 1u);
        wr16(m, r->a[7], w);                                   /* 0x00550C subq.w #1,(a7) */
        if ((int16_t)w >= 0) goto L54C6;                       /* 0x00550E bpl */
    }
    r->a[7] += 2u;                                             /* 0x005510 */
    return;                                                    /* 0x005512 rts */

L5514:                                                         /* 0x005514 */
    r->d[1] = ror32(r->d[1], 1u);
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4])); r->a[4] += 2u;
    if ((uint16_t)r->d[1] != 0u) goto L560C;                   /* 0x005518 */
    r->d[1] = rol32(r->d[1], 1u);                              /* 0x00551C */
    r->d[1] = rol32(r->d[1], 8u);                              /* 0x00551E */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x03FFu)); /* 0x005520 */
    push_word(m, r, (uint16_t)r->d[7]);                        /* 0x005524 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[7]);            /* 0x005526 move.w d7,d0 */
    r->d[7] = swp32(r->d[7]);                                  /* 0x005528 */
    r->d[0] = (uint32_t)(uint16_t)r->d[0] * (uint32_t)(uint16_t)r->d[5]; /* 0x00552A mulu.w */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 8u)); /* 0x00552C */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] >> 4)); /* 0x00552E lsr.w #4 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[0])); /* 0x005530 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] & 0x0FFFu));  /* 0x005532 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0x0FFFu));  /* 0x005536 */
    r->d[5] = ror32(r->d[5], 4u);                              /* 0x00553A */
    r->d[4] = ror32(r->d[4], 4u);                              /* 0x00553C */
    r->d[5] = swp32(r->d[5]);                                  /* 0x00553E */
    r->d[4] = swp32(r->d[4]);                                  /* 0x005540 */
    r->a[1] = r->d[5];                                         /* 0x005542 */
    r->a[2] = r->d[2];                                         /* 0x005544 */

L5546:                                                         /* 0x005546 */
    r->d[6] = r->a[2];
    r->d[2] = r->a[2];
    r->d[6] = swp32(r->d[6]);                                  /* 0x00554A */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[7]);            /* 0x00554C */
L554E:                                                         /* 0x00554E */
    r->d[0] = rd32(m, r->a[0]); r->a[0] += 4u;
    if (r->d[0] != 0u)                                         /* 0x005550 */
        emit_desc(m, r, (uint16_t)r->a[3], (uint16_t)r->d[3], (uint16_t)r->d[2], (uint16_t)r->d[1]);
    r->d[0] = r->d[4];                                         /* 0x005562 */
    r->d[0] = swp32(r->d[0]);                                  /* 0x005564 */
    {
        uint32_t s = (uint32_t)(uint16_t)r->d[6] + (uint32_t)(uint16_t)r->d[4];
        r->d[6] = set_word(r->d[6], (uint16_t)s);              /* 0x005566 */
        if (s > 0xFFFFu)                                       /* 0x005568 */
            r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 1u));
    }
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[0])); /* 0x00556E */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0x0FFFu));  /* 0x005570 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] - 1u));       /* 0x005574 dbra */
    if ((uint16_t)r->d[5] != 0xFFFFu) goto L554E;
    r->d[0] = r->a[1];                                         /* 0x005578 */
    r->d[0] = swp32(r->d[0]);                                  /* 0x00557A */
    r->d[3] = swp32(r->d[3]);                                  /* 0x00557C */
    {
        uint16_t a = (uint16_t)r->d[3], b = (uint16_t)r->a[1];
        r->d[3] = set_word(r->d[3], (uint16_t)(a - b));        /* 0x00557E sub.w a1,d3 */
        if (a < b)                                             /* 0x005580 bcc */
            r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 1u));
    }
    r->d[3] = swp32(r->d[3]);                                  /* 0x005584 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] - (uint16_t)r->d[0])); /* 0x005586 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] & 0x0FFFu));  /* 0x005588 */
    {
        uint16_t w = (uint16_t)(rd16(m, r->a[7]) - 1u);
        wr16(m, r->a[7], w);                                   /* 0x00558C */
        if ((int16_t)w >= 0) goto L5546;                       /* 0x00558E */
    }
    r->a[7] += 2u;                                             /* 0x005590 */
    return;                                                    /* 0x005592 rts */

L5594:                                                         /* 0x005594 */
    r->d[1] = rol32(r->d[1], 1u);
    r->d[1] = rol32(r->d[1], 8u);
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x03FFu)); /* 0x005598 */
    push_word(m, r, (uint16_t)r->d[7]);                        /* 0x00559C */
    r->d[7] = swp32(r->d[7]);                                  /* 0x00559E */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[7]);            /* 0x0055A0 move.w d7,d0 */
    r->d[0] = (uint32_t)(uint16_t)r->d[0] * (uint32_t)(uint16_t)r->d[4]; /* 0x0055A2 mulu.w */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 8u)); /* 0x0055A4 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] >> 4)); /* 0x0055A6 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[0])); /* 0x0055A8 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] & 0x0FFFu));  /* 0x0055AA */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0x0FFFu));  /* 0x0055AE */
    r->d[5] = ror32(r->d[5], 4u);                              /* 0x0055B2 */
    r->d[4] = ror32(r->d[4], 4u);                              /* 0x0055B4 */
    r->d[5] = swp32(r->d[5]);                                  /* 0x0055B6 */
    r->d[4] = swp32(r->d[4]);                                  /* 0x0055B8 */
    r->a[1] = r->d[5];                                         /* 0x0055BA */
    r->a[2] = r->d[2];                                         /* 0x0055BC */

L55BE:                                                         /* 0x0055BE */
    r->d[6] = r->a[2];
    r->d[2] = r->a[2];
    r->d[6] = swp32(r->d[6]);                                  /* 0x0055C2 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[7]);            /* 0x0055C4 */
L55C6:                                                         /* 0x0055C6 */
    r->d[0] = rd32(m, r->a[0]); r->a[0] += 4u;
    if (r->d[0] != 0u)                                         /* 0x0055C8 */
        emit_desc(m, r, (uint16_t)r->a[3], (uint16_t)r->d[3], (uint16_t)r->d[2], (uint16_t)r->d[1]);
    r->d[0] = r->d[4];                                         /* 0x0055DA */
    r->d[0] = swp32(r->d[0]);                                  /* 0x0055DC */
    {
        uint16_t a = (uint16_t)r->d[6], b = (uint16_t)r->d[4];
        r->d[6] = set_word(r->d[6], (uint16_t)(a - b));        /* 0x0055DE sub.w d4,d6 */
        if (a < b)                                             /* 0x0055E0 bcc */
            r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 1u));
    }
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - (uint16_t)r->d[0])); /* 0x0055E6 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0x0FFFu));  /* 0x0055E8 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] - 1u));       /* 0x0055EC dbra */
    if ((uint16_t)r->d[5] != 0xFFFFu) goto L55C6;
    r->d[0] = r->a[1];                                         /* 0x0055F0 */
    r->d[0] = swp32(r->d[0]);                                  /* 0x0055F2 */
    r->d[3] = swp32(r->d[3]);                                  /* 0x0055F4 */
    {
        uint32_t s = (uint32_t)(uint16_t)r->d[3] + (uint32_t)(uint16_t)r->a[1];
        r->d[3] = set_word(r->d[3], (uint16_t)s);              /* 0x0055F6 add.w a1,d3 */
        if (s > 0xFFFFu)                                       /* 0x0055F8 bcc */
            r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 1u));
    }
    r->d[3] = swp32(r->d[3]);                                  /* 0x0055FC */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[0])); /* 0x0055FE */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] & 0x0FFFu));  /* 0x005600 */
    {
        uint16_t w = (uint16_t)(rd16(m, r->a[7]) - 1u);
        wr16(m, r->a[7], w);                                   /* 0x005604 */
        if ((int16_t)w >= 0) goto L55BE;                       /* 0x005606 */
    }
    r->a[7] += 2u;                                             /* 0x005608 */
    return;                                                    /* 0x00560A rts */

L560C:                                                         /* 0x00560C */
    r->d[1] = rol32(r->d[1], 1u);
    r->d[1] = rol32(r->d[1], 8u);
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x03FFu)); /* 0x005610 */
    push_word(m, r, (uint16_t)r->d[7]);                        /* 0x005614 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[7]);            /* 0x005616 */
    r->d[0] = (uint32_t)(uint16_t)r->d[0] * (uint32_t)(uint16_t)r->d[5]; /* 0x005618 mulu.w */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 8u)); /* 0x00561A */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] >> 4)); /* 0x00561C */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[0])); /* 0x00561E */
    r->d[7] = swp32(r->d[7]);                                  /* 0x005620 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[7]);            /* 0x005622 */
    r->d[0] = (uint32_t)(uint16_t)r->d[0] * (uint32_t)(uint16_t)r->d[4]; /* 0x005624 mulu.w */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 8u)); /* 0x005626 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] >> 4)); /* 0x005628 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[0])); /* 0x00562A */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] & 0x0FFFu));  /* 0x00562C */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0x0FFFu));  /* 0x005630 */
    r->d[5] = ror32(r->d[5], 4u);                              /* 0x005634 */
    r->d[4] = ror32(r->d[4], 4u);                              /* 0x005636 */
    r->d[5] = swp32(r->d[5]);                                  /* 0x005638 */
    r->d[4] = swp32(r->d[4]);                                  /* 0x00563A */
    r->a[1] = r->d[5];                                         /* 0x00563C */
    r->a[2] = r->d[2];                                         /* 0x00563E */

L5640:                                                         /* 0x005640 */
    r->d[6] = r->a[2];
    r->d[2] = r->a[2];
    r->d[6] = swp32(r->d[6]);                                  /* 0x005644 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[7]);            /* 0x005646 */
L5648:                                                         /* 0x005648 */
    r->d[0] = rd32(m, r->a[0]); r->a[0] += 4u;
    if (r->d[0] != 0u)                                         /* 0x00564A */
        emit_desc(m, r, (uint16_t)r->a[3], (uint16_t)r->d[3], (uint16_t)r->d[2], (uint16_t)r->d[1]);
    r->d[0] = r->d[4];                                         /* 0x00565C */
    r->d[0] = swp32(r->d[0]);                                  /* 0x00565E */
    {
        uint16_t a = (uint16_t)r->d[6], b = (uint16_t)r->d[4];
        r->d[6] = set_word(r->d[6], (uint16_t)(a - b));        /* 0x005660 sub.w d4,d6 */
        if (a < b)                                             /* 0x005662 bcc */
            r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 1u));
    }
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - (uint16_t)r->d[0])); /* 0x005668 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0x0FFFu));  /* 0x00566A */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] - 1u));       /* 0x00566E dbra */
    if ((uint16_t)r->d[5] != 0xFFFFu) goto L5648;
    r->d[0] = r->a[1];                                         /* 0x005672 */
    r->d[0] = swp32(r->d[0]);                                  /* 0x005674 */
    r->d[3] = swp32(r->d[3]);                                  /* 0x005676 */
    {
        uint16_t a = (uint16_t)r->d[3], b = (uint16_t)r->a[1];
        r->d[3] = set_word(r->d[3], (uint16_t)(a - b));        /* 0x005678 sub.w a1,d3 */
        if (a < b)                                             /* 0x00567A bcc */
            r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 1u));
    }
    r->d[3] = swp32(r->d[3]);                                  /* 0x00567E */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] - (uint16_t)r->d[0])); /* 0x005680 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] & 0x0FFFu));  /* 0x005682 */
    {
        uint16_t w = (uint16_t)(rd16(m, r->a[7]) - 1u);
        wr16(m, r->a[7], w);                                   /* 0x005686 */
        if ((int16_t)w >= 0) goto L5640;                       /* 0x005688 */
    }
    r->a[7] += 2u;                                             /* 0x00568A */
    return;                                                    /* 0x00568C rts */
}

/* 0x00529A / 0x0052C2: push the emitter's return address, take the next
 * record pointer from (A4), load its row count into D7 and emit it. */
static void next_record(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    push_long(m, r, ret);                                      /* 0x00529A / 0x0052C2 pea */
    r->a[0] = rd32(m, r->a[4]); r->a[4] += 4u;                 /* 0x00529E / 0x0052C6 */
    r->d[7] = rd32(m, r->a[0]); r->a[0] += 4u;                 /* 0x0052A0 / 0x0052C8 */
    if (r->d[7] == 0u)                                         /* 0x0052A2 / 0x0052CA beq $52e2 */
        emit_52e2(m, r);
    else
        emit_531a(m, r);                                       /* 0x0052A6 / 0x0052CE bra $531a */
    r->a[7] += 4u;                                             /* the emitter's rts pops the pea */
}

int Ea_0052AA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp;

    /* 0x0052AA: one pass of the entry queue's record loop; the emitters' rts
     * comes back here with the pass count at (A7). */
    for (;;) {
        uint16_t w = (uint16_t)(rd16(m, r->a[7]) - 1u);        /* 0x0052AA subq.w #1,(a7) */
        wr16(m, r->a[7], w);
        if ((int16_t)w < 0) break;                             /* 0x0052AC bpl.b $529a */
        next_record(m, r, 0x0052AAu);                          /* 0x00529A */
    }

    r->a[7] += 2u;                                             /* 0x0052AE addq.w #2,a7 */
    r->d[7] = set_word(r->d[7], 0x0020u);                      /* 0x0052B0 move.w #$20,d7 */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] - rd16(m, a5 + 0x1CF0u))); /* 0x0052B4 */
    if ((uint16_t)r->d[7] != 0u) {                             /* 0x0052B8 beq.b $52d8 */
        r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] - 1u)); /* 0x0052BA */
        r->a[4] = rd32(m, a5 + 0x1D00u);                       /* 0x0052BC */
        push_word(m, r, (uint16_t)r->d[7]);                    /* 0x0052C0 move.w d7,-(a7) */
        for (;;) {
            next_record(m, r, 0x0052D2u);                      /* 0x0052C2..0x0052CE */
            {
                uint16_t w = (uint16_t)(rd16(m, r->a[7]) - 1u); /* 0x0052D2 */
                wr16(m, r->a[7], w);
                if ((int16_t)w < 0) break;                     /* 0x0052D4 bpl.b $52c2 */
            }
        }
        r->a[7] += 2u;                                         /* 0x0052D6 addq.w #2,a7 */
    }

    wr32(m, a5 + 0x1CE2u, r->a[6]);                            /* 0x0052D8 move.l a6,$1ce2(a5) */
    sp = r->a[7];                                              /* 0x0052DC movem.l (a7)+ */
    r->d[0] = rd32(m, sp + 0u);
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->d[3] = rd32(m, sp + 12u);
    r->d[4] = rd32(m, sp + 16u);
    r->d[5] = rd32(m, sp + 20u);
    r->d[6] = rd32(m, sp + 24u);
    r->d[7] = rd32(m, sp + 28u);
    r->a[0] = rd32(m, sp + 32u);
    r->a[1] = rd32(m, sp + 36u);
    r->a[2] = rd32(m, sp + 40u);
    r->a[3] = rd32(m, sp + 44u);
    r->a[4] = rd32(m, sp + 48u);
    r->a[6] = rd32(m, sp + 52u);
    r->a[7] = sp + 60u;                                        /* 14 longs + 0x0052E0 rts */
    return 0;
}
