/* ROM 0x00520A: one pass of a queue of the sprite-list flush at 0x005190.
 *
 * 0x005190 saves d0-d7/a0-a4/a6, sets A6 = long[A5+0x1CE2] (the descriptor
 * write pointer) and then runs eight counted queues; each walks its record
 * stream (A5+0x1D00/0x1D04/... ) and appends 16-byte 68k sprite descriptors
 * at A6.  The queue this label belongs to is set up at 0x0051E8:
 *
 *   0051E8  move.w  #$20, d7 ; sub.w A5+0x1CFA, d7 ; beq 0x5210
 *   0051F2  subq.w  #$1, d7 ; movea.l A5+0x1D14, a4
 *   0051F8  move.w  d7, -(a7)        ; pass counter (word on the stack)
 *   0051FA  pea.l   $520A(pc)        ; loop label = this entry
 *   0051FE  movea.l (a4)+, a0 ; 005200 move.l (a0)+, d7
 *   005202  beq.w   $52E2           ; row count 0 -> one sprite
 *   005206  bra.w   $531A           ; else the block emitters
 *   00520A  subq.w  #$1, (a7) ; 00520C bpl.b $51FA   <-- entry
 *   00520E  addq.w  #$2, a7         ; drop the counter
 *
 * Entering at 0x00520A therefore resumes that queue's record loop with the
 * remaining count as the top stack word (so A7 here is not a return address).
 * When the count runs out the code falls through to the queues set up at
 * 0x005210/0x005238/0x005260/0x005288/0x0052B0 (loop labels 0x5232/0x525A/
 * 0x5282/0x52AA/0x52D2) and to the 0x0052D8 epilogue:
 * long[A5+0x1CE2] = A6, movem.l (a7)+,d0-d7/a0-a4/a6, rts.
 *
 * 0x52E2 emits one descriptor from the tile long at A0 and the inline words
 * at A4; 0x531A reads the next stream long and either runs the 0x5348/
 * 0x539A/0x53E0/0x5430 block emitters (four row/column variants) or, when
 * that long is non-zero, the 0x5462 tile-bank family with its four variants
 * at 0x54AE/0x5514/0x5594/0x560C.  Every path ends in an rts back to the
 * `pea` label the queue loop pushed.
 */
#include "ea_auto.h"

typedef struct {
    uint32_t d0, d1, d2, d3, d4, d5, d6, d7;
    uint32_t a0, a1, a2, a3, a4, a6;
} em_t;

static uint32_t swap32(uint32_t v)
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

/* 0x00534E-style descriptor: d0.w, w1, w2, w3, swap(d0).w ^ xorw, then a6 += 6
 * (16 bytes per sprite). */
static void put_desc(const f3mem_t *m, uint32_t *a6, uint32_t d0, uint32_t w1,
                     uint32_t w2, uint32_t w3, uint32_t xorw)
{
    wr16(m, *a6, (uint16_t)d0); *a6 += 2u;
    wr16(m, *a6, (uint16_t)w1); *a6 += 2u;
    wr16(m, *a6, (uint16_t)w2); *a6 += 2u;
    wr16(m, *a6, (uint16_t)w3); *a6 += 2u;
    d0 = swap32(d0);
    wr16(m, *a6, (uint16_t)((uint16_t)d0 ^ (uint16_t)xorw)); *a6 += 2u;
    *a6 += 6u;
}

/* 0x0052E2: row count 0 - a single sprite from the long at A0 and five words
 * at A4. */
static void em_52e2(const f3mem_t *m, em_t *e)
{
    e->d1 = rd32(m, e->a0);                          /* 0x0052E2 move.l (a0),d1 */
    wr16(m, e->a6, (uint16_t)e->d1); e->a6 += 2u;    /* 0x0052E4 */

    e->d0 = rd32(m, e->a4); e->a4 += 4u;             /* 0x0052E6 */
    e->d0 = set_word(e->d0, (uint16_t)((uint16_t)e->d0 << 8)); /* 0x0052E8 lsl.w #8 */
    e->d0 >>= 8;                                     /* 0x0052EA lsr.l #8 */
    wr16(m, e->a6, (uint16_t)e->d0); e->a6 += 2u;    /* 0x0052EC */

    e->d0 = set_word(e->d0, rd16(m, e->a4)); e->a4 += 2u;  /* 0x0052EE */
    e->d0 = set_word(e->d0, (uint16_t)((uint16_t)e->d0 & 0x0FFFu));
    wr16(m, e->a6, (uint16_t)e->d0); e->a6 += 2u;    /* 0x0052F4 */

    e->d0 = set_word(e->d0, rd16(m, e->a4)); e->a4 += 2u;  /* 0x0052F6 */
    e->d0 = set_word(e->d0, (uint16_t)((uint16_t)e->d0 & 0x0FFFu));
    wr16(m, e->a6, (uint16_t)e->d0); e->a6 += 2u;    /* 0x0052FC */

    e->d0 = set_word(e->d0, rd16(m, e->a4)); e->a4 += 2u;  /* 0x0052FE */
    e->d0 = ror32(e->d0, 8);                         /* 0x005300 */
    e->d0 = set_word(e->d0, rd16(m, e->a4)); e->a4 += 2u;  /* 0x005302 */
    e->d0 = ror32(e->d0, 1);                         /* 0x005304 */
    e->d0 = set_word(e->d0, rd16(m, e->a4)); e->a4 += 2u;  /* 0x005306 */
    e->d0 = rol32(e->d0, 1);                         /* 0x005308 */
    e->d0 = rol32(e->d0, 8);                         /* 0x00530A */
    e->d0 = set_word(e->d0, (uint16_t)((uint16_t)e->d0 & 0x03FFu));
    e->d1 = swap32(e->d1);                           /* 0x005310 swap d1 */
    e->d0 = set_word(e->d0, (uint16_t)((uint16_t)e->d0 ^ (uint16_t)e->d1));
    wr16(m, e->a6, (uint16_t)e->d0); e->a6 += 2u;    /* 0x005314 */
    e->a6 += 6u;                                     /* 0x005316 */
}

/* 0x00531A: the block emitter; see the two families and their variants. */
static void em_531a(const f3mem_t *m, em_t *e)
{
    int16_t outer;

    e->d6 = rd32(m, e->a4); e->a4 += 4u;             /* 0x00531A move.l (a4)+,d6 */
    if (e->d6 != 0u)                                 /* 0x00531C bne */
        goto L5462;

    e->d6 = e->d7;                                   /* 0x005320 move.l d7,d6 */
    e->d6 = swap32(e->d6);                           /* 0x005322 */
    e->d5 = rd32(m, e->a4); e->a4 += 4u;             /* 0x005324 */
    e->d4 = 0x10u;                                   /* 0x005326 moveq #$10,d4 */
    e->d3 = set_word(e->d3, rd16(m, e->a4)); e->a4 += 2u;  /* 0x005328 */
    e->d3 = ror32(e->d3, 8);                         /* 0x00532A */
    e->d3 = set_word(e->d3, rd16(m, e->a4)); e->a4 += 2u;  /* 0x00532C */
    if ((uint16_t)e->d3 != 0u)                       /* 0x00532E bne */
        goto L537A;
    e->d3 = ror32(e->d3, 1);                         /* 0x005332 */
    e->d3 = set_word(e->d3, rd16(m, e->a4)); e->a4 += 2u;  /* 0x005334 */
    if ((uint16_t)e->d3 != 0u)                       /* 0x005336 bne */
        goto L53CC;
    e->d3 = rol32(e->d3, 1);                         /* 0x00533A */
    e->d3 = rol32(e->d3, 8);                         /* 0x00533C */
    e->d3 = set_word(e->d3, (uint16_t)((uint16_t)e->d3 & 0x03FFu));
    e->d5 &= 0x0FFF0FFFu;                            /* 0x005342 andi.l */

L5348:                                              /* 0x005348 */
    e->d1 = set_word(e->d1, (uint16_t)e->d6);        /* move.w d6,d1 */
    e->d2 = set_word(e->d2, (uint16_t)e->d5);        /* move.w d5,d2 */
    e->d5 = swap32(e->d5);                           /* swap d5 */
L534E:                                              /* 0x00534E */
    e->d0 = rd32(m, e->a0); e->a0 += 4u;             /* move.l (a0)+,d0 */
    if (e->d0 != 0u)                                 /* 0x005350 beq */
        put_desc(m, &e->a6, e->d0, 0u, e->d5, e->d2, e->d3);
    e->d2 = set_word(e->d2, (uint16_t)((uint16_t)e->d2 + (uint16_t)e->d4)); /* 0x005362 add.w */
    e->d2 = set_word(e->d2, (uint16_t)((uint16_t)e->d2 & 0x0FFFu));  /* 0x005364 */
    e->d1 = set_word(e->d1, (uint16_t)((uint16_t)e->d1 - 1u));       /* 0x005368 dbra d1 */
    if ((uint16_t)e->d1 != 0xFFFFu)
        goto L534E;
    e->d5 = set_word(e->d5, (uint16_t)((uint16_t)e->d5 + (uint16_t)e->d4)); /* 0x00536C */
    e->d5 = set_word(e->d5, (uint16_t)((uint16_t)e->d5 & 0x0FFFu));  /* 0x00536E */
    e->d5 = swap32(e->d5);                           /* 0x005372 */
    e->d7 = set_word(e->d7, (uint16_t)((uint16_t)e->d7 - 1u));       /* 0x005374 dbra d7 */
    if ((uint16_t)e->d7 != 0xFFFFu)
        goto L5348;
    return;

L537A:                                              /* 0x00537A */
    e->d3 = ror32(e->d3, 1);
    e->d3 = set_word(e->d3, rd16(m, e->a4)); e->a4 += 2u;
    if ((uint16_t)e->d3 != 0u)                       /* 0x00537E bne */
        goto L5412;
    e->d3 = rol32(e->d3, 1);                         /* 0x005382 */
    e->d3 = rol32(e->d3, 8);                         /* 0x005384 */
    e->d3 = set_word(e->d3, (uint16_t)((uint16_t)e->d3 & 0x03FFu));
    e->d0 = set_word(e->d0, (uint16_t)e->d7);        /* 0x00538A move.w d7,d0 */
    e->d0 = set_word(e->d0, (uint16_t)((uint16_t)e->d0 << 4));  /* 0x00538C lsl.w #4 */
    e->d5 = swap32(e->d5);                           /* 0x00538E */
    e->d5 = set_word(e->d5, (uint16_t)((uint16_t)e->d5 + (uint16_t)e->d0)); /* 0x005390 */
    e->d5 = swap32(e->d5);                           /* 0x005392 */
    e->d5 &= 0x0FFF0FFFu;                            /* 0x005394 */

L539A:                                              /* 0x00539A */
    e->d1 = set_word(e->d1, (uint16_t)e->d6);
    e->d2 = set_word(e->d2, (uint16_t)e->d5);
    e->d5 = swap32(e->d5);
L53A0:                                              /* 0x0053A0 */
    e->d0 = rd32(m, e->a0); e->a0 += 4u;
    if (e->d0 != 0u)
        put_desc(m, &e->a6, e->d0, 0u, e->d5, e->d2, e->d3);
    e->d2 = set_word(e->d2, (uint16_t)((uint16_t)e->d2 + (uint16_t)e->d4)); /* 0x0053B4 */
    e->d2 = set_word(e->d2, (uint16_t)((uint16_t)e->d2 & 0x0FFFu));
    e->d1 = set_word(e->d1, (uint16_t)((uint16_t)e->d1 - 1u));       /* 0x0053BA */
    if ((uint16_t)e->d1 != 0xFFFFu)
        goto L53A0;
    e->d5 = set_word(e->d5, (uint16_t)((uint16_t)e->d5 - (uint16_t)e->d4)); /* 0x0053BE */
    e->d5 = set_word(e->d5, (uint16_t)((uint16_t)e->d5 & 0x0FFFu));
    e->d5 = swap32(e->d5);
    e->d7 = set_word(e->d7, (uint16_t)((uint16_t)e->d7 - 1u));       /* 0x0053C6 */
    if ((uint16_t)e->d7 != 0xFFFFu)
        goto L539A;
    return;

L53CC:                                              /* 0x0053CC */
    e->d3 = rol32(e->d3, 1);
    e->d3 = rol32(e->d3, 8);
    e->d3 = set_word(e->d3, (uint16_t)((uint16_t)e->d3 & 0x03FFu));
    e->d0 = set_word(e->d0, (uint16_t)e->d6);        /* 0x0053D4 move.w d6,d0 */
    e->d0 = set_word(e->d0, (uint16_t)((uint16_t)e->d0 << 4));
    e->d5 = set_word(e->d5, (uint16_t)((uint16_t)e->d5 + (uint16_t)e->d0)); /* 0x0053D8 */
    e->d5 &= 0x0FFF0FFFu;                            /* 0x0053DA */

L53E0:                                              /* 0x0053E0 */
    e->d1 = set_word(e->d1, (uint16_t)e->d6);
    e->d2 = set_word(e->d2, (uint16_t)e->d5);
    e->d5 = swap32(e->d5);
L53E6:                                              /* 0x0053E6 */
    e->d0 = rd32(m, e->a0); e->a0 += 4u;
    if (e->d0 != 0u)
        put_desc(m, &e->a6, e->d0, 0u, e->d5, e->d2, e->d3);
    e->d2 = set_word(e->d2, (uint16_t)((uint16_t)e->d2 - (uint16_t)e->d4)); /* 0x0053FA */
    e->d2 = set_word(e->d2, (uint16_t)((uint16_t)e->d2 & 0x0FFFu));
    e->d1 = set_word(e->d1, (uint16_t)((uint16_t)e->d1 - 1u));       /* 0x005400 */
    if ((uint16_t)e->d1 != 0xFFFFu)
        goto L53E6;
    e->d5 = set_word(e->d5, (uint16_t)((uint16_t)e->d5 + (uint16_t)e->d4)); /* 0x005404 */
    e->d5 = set_word(e->d5, (uint16_t)((uint16_t)e->d5 & 0x0FFFu));
    e->d5 = swap32(e->d5);
    e->d7 = set_word(e->d7, (uint16_t)((uint16_t)e->d7 - 1u));       /* 0x00540C */
    if ((uint16_t)e->d7 != 0xFFFFu)
        goto L53E0;
    return;

L5412:                                              /* 0x005412 */
    e->d3 = rol32(e->d3, 1);
    e->d3 = rol32(e->d3, 8);
    e->d3 = set_word(e->d3, (uint16_t)((uint16_t)e->d3 & 0x03FFu));
    e->d0 = set_word(e->d0, (uint16_t)e->d7);        /* 0x00541A move.w d7,d0 */
    e->d0 = set_word(e->d0, (uint16_t)((uint16_t)e->d0 << 4));
    e->d5 = swap32(e->d5);                           /* 0x00541E */
    e->d5 = set_word(e->d5, (uint16_t)((uint16_t)e->d5 + (uint16_t)e->d0)); /* 0x005420 */
    e->d0 = set_word(e->d0, (uint16_t)e->d6);        /* 0x005422 move.w d6,d0 */
    e->d0 = set_word(e->d0, (uint16_t)((uint16_t)e->d0 << 4));
    e->d5 = swap32(e->d5);                           /* 0x005426 */
    e->d5 = set_word(e->d5, (uint16_t)((uint16_t)e->d5 + (uint16_t)e->d0)); /* 0x005428 */
    e->d5 &= 0x0FFF0FFFu;                            /* 0x00542A */

L5430:                                              /* 0x005430 */
    e->d1 = set_word(e->d1, (uint16_t)e->d6);
    e->d2 = set_word(e->d2, (uint16_t)e->d5);
    e->d5 = swap32(e->d5);
L5436:                                              /* 0x005436 */
    e->d0 = rd32(m, e->a0); e->a0 += 4u;
    if (e->d0 != 0u)
        put_desc(m, &e->a6, e->d0, 0u, e->d5, e->d2, e->d3);
    e->d2 = set_word(e->d2, (uint16_t)((uint16_t)e->d2 - (uint16_t)e->d4)); /* 0x00544A */
    e->d2 = set_word(e->d2, (uint16_t)((uint16_t)e->d2 & 0x0FFFu));
    e->d1 = set_word(e->d1, (uint16_t)((uint16_t)e->d1 - 1u));       /* 0x005450 */
    if ((uint16_t)e->d1 != 0xFFFFu)
        goto L5436;
    e->d5 = set_word(e->d5, (uint16_t)((uint16_t)e->d5 - (uint16_t)e->d4)); /* 0x005454 */
    e->d5 = set_word(e->d5, (uint16_t)((uint16_t)e->d5 & 0x0FFFu));
    e->d5 = swap32(e->d5);
    e->d7 = set_word(e->d7, (uint16_t)((uint16_t)e->d7 - 1u));       /* 0x00545C */
    if ((uint16_t)e->d7 != 0xFFFFu)
        goto L5430;
    return;

L5462:                                              /* 0x005462 d6 != 0 */
    e->d5 = e->d6;                                   /* move.l d6,d5 */
    e->d6 = set_word(e->d6, (uint16_t)((uint16_t)e->d6 << 8)); /* 0x005464 lsl.w #8 */
    e->d6 >>= 8;                                     /* 0x005466 lsr.l #8 */
    e->d6 = set_word(e->d6, (uint16_t)((uint16_t)e->d6 & 0xFFF0u));  /* 0x005468 */
    e->a3 = (uint32_t)(int32_t)(int16_t)(uint16_t)e->d6;  /* 0x00546C movea.w d6,a3 */
    e->d5 &= 0x00FF00FFu;                            /* 0x00546E */
    e->d4 = e->d5;                                   /* 0x005474 */
    e->d4 = swap32(e->d4);                           /* 0x005476 */
    e->d5 = (uint32_t)(int32_t)(int16_t)(uint16_t)e->d5;  /* 0x005478 ext.l */
    e->d4 = (uint32_t)(int32_t)(int16_t)(uint16_t)e->d4;  /* 0x00547A ext.l */
    e->d5 = set_word(e->d5, (uint16_t)(uint8_t)~((uint8_t)e->d5));   /* 0x00547C not.b */
    e->d4 = set_word(e->d4, (uint16_t)(uint8_t)~((uint8_t)e->d4));   /* 0x00547E not.b */
    e->d5 = set_word(e->d5, (uint16_t)((uint16_t)e->d5 + 1u));       /* 0x005480 */
    e->d4 = set_word(e->d4, (uint16_t)((uint16_t)e->d4 + 1u));       /* 0x005482 */
    e->d3 = swap32(set_word(e->d3, 0x8000u));        /* 0x005484/0x00548C */
    e->d2 = swap32(set_word(e->d2, 0x8000u));        /* 0x005488/0x00548E */
    e->d3 = set_word(e->d3, rd16(m, e->a4)); e->a4 += 2u;  /* 0x005490 */
    e->d2 = set_word(e->d2, rd16(m, e->a4)); e->a4 += 2u;  /* 0x005492 */
    e->d1 = set_word(e->d1, rd16(m, e->a4)); e->a4 += 2u;  /* 0x005494 */
    e->d1 = ror32(e->d1, 8);                         /* 0x005496 */
    e->d1 = set_word(e->d1, rd16(m, e->a4)); e->a4 += 2u;  /* 0x005498 */
    if ((uint16_t)e->d1 != 0u)                       /* 0x00549A bne */
        goto L5514;
    e->d1 = ror32(e->d1, 1);                         /* 0x00549E */
    e->d1 = set_word(e->d1, rd16(m, e->a4)); e->a4 += 2u;  /* 0x0054A0 */
    if ((uint16_t)e->d1 != 0u)                       /* 0x0054A2 bne */
        goto L5594;
    e->d1 = rol32(e->d1, 1);                         /* 0x0054A6 */
    e->d1 = rol32(e->d1, 8);                         /* 0x0054A8 */
    e->d1 = set_word(e->d1, (uint16_t)((uint16_t)e->d1 & 0x03FFu));
    outer = (int16_t)(uint16_t)e->d7;                /* 0x0054AE move.w d7,-(a7) */
    e->d7 = swap32(e->d7);                           /* 0x0054B0 */
    e->d3 = set_word(e->d3, (uint16_t)((uint16_t)e->d3 & 0x0FFFu));  /* 0x0054B2 */
    e->d2 = set_word(e->d2, (uint16_t)((uint16_t)e->d2 & 0x0FFFu));  /* 0x0054B6 */
    e->d5 = ror32(e->d5, 4);                         /* 0x0054BA */
    e->d4 = ror32(e->d4, 4);                         /* 0x0054BC */
    e->d5 = swap32(e->d5);                           /* 0x0054BE */
    e->d4 = swap32(e->d4);                           /* 0x0054C0 */
    e->a1 = e->d5;                                   /* 0x0054C2 movea.l d5,a1 */
    e->a2 = e->d2;                                   /* 0x0054C4 movea.l d2,a2 */

L54C6:                                              /* 0x0054C6 */
    e->d6 = e->a2;                                   /* move.l a2,d6 */
    e->d2 = e->a2;                                   /* move.l a2,d2 */
    e->d6 = swap32(e->d6);
    e->d5 = set_word(e->d5, (uint16_t)e->d7);        /* 0x0054CC move.w d7,d5 */
L54CE:                                              /* 0x0054CE */
    e->d0 = rd32(m, e->a0); e->a0 += 4u;
    if (e->d0 != 0u)
        put_desc(m, &e->a6, e->d0, e->a3, e->d3, e->d2, e->d1);
    e->d0 = swap32(e->d4);                           /* 0x0054E2 move.l d4,d0 ; swap */
    {
        uint32_t s = (uint32_t)(uint16_t)e->d6 + (uint32_t)(uint16_t)e->d4;
        e->d6 = set_word(e->d6, (uint16_t)s);        /* 0x0054E6 add.w d4,d6 */
        if (s > 0xFFFFu)                             /* 0x0054E8 bcc */
            e->d0 = set_word(e->d0, (uint16_t)((uint16_t)e->d0 + 1u));
    }
    e->d2 = set_word(e->d2, (uint16_t)((uint16_t)e->d2 + (uint16_t)e->d0)); /* 0x0054EE */
    e->d2 = set_word(e->d2, (uint16_t)((uint16_t)e->d2 & 0x0FFFu));
    e->d5 = set_word(e->d5, (uint16_t)((uint16_t)e->d5 - 1u));       /* 0x0054F4 dbra d5 */
    if ((uint16_t)e->d5 != 0xFFFFu)
        goto L54CE;
    e->d0 = swap32(e->a1);                           /* 0x0054F8 move.l a1,d0 ; swap */
    e->d3 = swap32(e->d3);                           /* 0x0054FC */
    {
        uint32_t s = (uint32_t)(uint16_t)e->d3 + (uint32_t)(uint16_t)e->a1;
        e->d3 = set_word(e->d3, (uint16_t)s);        /* 0x0054FE add.w a1,d3 */
        if (s > 0xFFFFu)                             /* 0x005500 bcc */
            e->d0 = set_word(e->d0, (uint16_t)((uint16_t)e->d0 + 1u));
    }
    e->d3 = swap32(e->d3);                           /* 0x005504 */
    e->d3 = set_word(e->d3, (uint16_t)((uint16_t)e->d3 + (uint16_t)e->d0)); /* 0x005506 */
    e->d3 = set_word(e->d3, (uint16_t)((uint16_t)e->d3 & 0x0FFFu));
    outer = (int16_t)(uint16_t)((uint16_t)outer - 1u);  /* 0x00550C subq.w #1,(a7) */
    if (outer >= 0)                                  /* 0x00550E bpl */
        goto L54C6;
    return;

L5514:                                              /* 0x005514 */
    e->d1 = ror32(e->d1, 1);
    e->d1 = set_word(e->d1, rd16(m, e->a4)); e->a4 += 2u;
    if ((uint16_t)e->d1 != 0u)                       /* 0x005518 bne */
        goto L560C;
    e->d1 = rol32(e->d1, 1);                         /* 0x00551C */
    e->d1 = rol32(e->d1, 8);                         /* 0x00551E */
    e->d1 = set_word(e->d1, (uint16_t)((uint16_t)e->d1 & 0x03FFu));
    outer = (int16_t)(uint16_t)e->d7;                /* 0x005524 move.w d7,-(a7) */
    e->d0 = set_word(e->d0, (uint16_t)e->d7);        /* 0x005526 move.w d7,d0 */
    e->d7 = swap32(e->d7);                           /* 0x005528 */
    e->d0 = (uint32_t)(uint16_t)e->d0 * (uint32_t)(uint16_t)e->d5;  /* 0x00552A mulu.w d5,d0 */
    e->d0 = set_word(e->d0, (uint16_t)((uint16_t)e->d0 + 8u));       /* 0x00552C */
    e->d0 = set_word(e->d0, (uint16_t)((uint16_t)e->d0 >> 4));       /* 0x00552E */
    e->d3 = set_word(e->d3, (uint16_t)((uint16_t)e->d3 + (uint16_t)e->d0)); /* 0x005530 */
    e->d3 = set_word(e->d3, (uint16_t)((uint16_t)e->d3 & 0x0FFFu));
    e->d2 = set_word(e->d2, (uint16_t)((uint16_t)e->d2 & 0x0FFFu));  /* 0x005536 */
    e->d5 = ror32(e->d5, 4);                         /* 0x00553A */
    e->d4 = ror32(e->d4, 4);                         /* 0x00553C */
    e->d5 = swap32(e->d5);                           /* 0x00553E */
    e->d4 = swap32(e->d4);                           /* 0x005540 */
    e->a1 = e->d5;                                   /* 0x005542 */
    e->a2 = e->d2;                                   /* 0x005544 */

L5546:                                              /* 0x005546 */
    e->d6 = e->a2;
    e->d2 = e->a2;
    e->d6 = swap32(e->d6);
    e->d5 = set_word(e->d5, (uint16_t)e->d7);        /* 0x00554C */
L554E:                                              /* 0x00554E */
    e->d0 = rd32(m, e->a0); e->a0 += 4u;
    if (e->d0 != 0u)
        put_desc(m, &e->a6, e->d0, e->a3, e->d3, e->d2, e->d1);
    e->d0 = swap32(e->d4);                           /* 0x005562 move.l d4,d0 ; swap */
    {
        uint32_t s = (uint32_t)(uint16_t)e->d6 + (uint32_t)(uint16_t)e->d4;
        e->d6 = set_word(e->d6, (uint16_t)s);        /* 0x005566 add.w d4,d6 */
        if (s > 0xFFFFu)                             /* 0x005568 bcc */
            e->d0 = set_word(e->d0, (uint16_t)((uint16_t)e->d0 + 1u));
    }
    e->d2 = set_word(e->d2, (uint16_t)((uint16_t)e->d2 + (uint16_t)e->d0)); /* 0x00556E */
    e->d2 = set_word(e->d2, (uint16_t)((uint16_t)e->d2 & 0x0FFFu));
    e->d5 = set_word(e->d5, (uint16_t)((uint16_t)e->d5 - 1u));       /* 0x005574 dbra d5 */
    if ((uint16_t)e->d5 != 0xFFFFu)
        goto L554E;
    e->d0 = swap32(e->a1);                           /* 0x005578 move.l a1,d0 ; swap */
    e->d3 = swap32(e->d3);                           /* 0x00557C */
    {
        uint16_t x = (uint16_t)e->d3, y = (uint16_t)e->a1;
        e->d3 = set_word(e->d3, (uint16_t)(x - y));  /* 0x00557E sub.w a1,d3 */
        if (x < y)                                   /* 0x005580 bcc */
            e->d0 = set_word(e->d0, (uint16_t)((uint16_t)e->d0 + 1u));
    }
    e->d3 = swap32(e->d3);                           /* 0x005584 */
    e->d3 = set_word(e->d3, (uint16_t)((uint16_t)e->d3 - (uint16_t)e->d0)); /* 0x005586 */
    e->d3 = set_word(e->d3, (uint16_t)((uint16_t)e->d3 & 0x0FFFu));
    outer = (int16_t)(uint16_t)((uint16_t)outer - 1u);  /* 0x00558C */
    if (outer >= 0)                                  /* 0x00558E bpl */
        goto L5546;
    return;

L5594:                                              /* 0x005594 */
    e->d1 = rol32(e->d1, 1);
    e->d1 = rol32(e->d1, 8);
    e->d1 = set_word(e->d1, (uint16_t)((uint16_t)e->d1 & 0x03FFu));
    outer = (int16_t)(uint16_t)e->d7;                /* 0x00559C move.w d7,-(a7) */
    e->d7 = swap32(e->d7);                           /* 0x00559E */
    e->d0 = set_word(e->d0, (uint16_t)e->d7);        /* 0x0055A0 */
    e->d0 = (uint32_t)(uint16_t)e->d0 * (uint32_t)(uint16_t)e->d4;  /* 0x0055A2 mulu.w d4,d0 */
    e->d0 = set_word(e->d0, (uint16_t)((uint16_t)e->d0 + 8u));       /* 0x0055A4 */
    e->d0 = set_word(e->d0, (uint16_t)((uint16_t)e->d0 >> 4));       /* 0x0055A6 */
    e->d2 = set_word(e->d2, (uint16_t)((uint16_t)e->d2 + (uint16_t)e->d0)); /* 0x0055A8 */
    e->d3 = set_word(e->d3, (uint16_t)((uint16_t)e->d3 & 0x0FFFu));  /* 0x0055AA */
    e->d2 = set_word(e->d2, (uint16_t)((uint16_t)e->d2 & 0x0FFFu));  /* 0x0055AE */
    e->d5 = ror32(e->d5, 4);                         /* 0x0055B2 */
    e->d4 = ror32(e->d4, 4);                         /* 0x0055B4 */
    e->d5 = swap32(e->d5);                           /* 0x0055B6 */
    e->d4 = swap32(e->d4);                           /* 0x0055B8 */
    e->a1 = e->d5;                                   /* 0x0055BA */
    e->a2 = e->d2;                                   /* 0x0055BC */

L55BE:                                              /* 0x0055BE */
    e->d6 = e->a2;
    e->d2 = e->a2;
    e->d6 = swap32(e->d6);
    e->d5 = set_word(e->d5, (uint16_t)e->d7);        /* 0x0055C4 */
L55C6:                                              /* 0x0055C6 */
    e->d0 = rd32(m, e->a0); e->a0 += 4u;
    if (e->d0 != 0u)
        put_desc(m, &e->a6, e->d0, e->a3, e->d3, e->d2, e->d1);
    e->d0 = swap32(e->d4);                           /* 0x0055DA */
    {
        uint16_t x = (uint16_t)e->d6, y = (uint16_t)e->d4;
        e->d6 = set_word(e->d6, (uint16_t)(x - y));  /* 0x0055DE sub.w d4,d6 */
        if (x < y)                                   /* 0x0055E0 bcc */
            e->d0 = set_word(e->d0, (uint16_t)((uint16_t)e->d0 + 1u));
    }
    e->d2 = set_word(e->d2, (uint16_t)((uint16_t)e->d2 - (uint16_t)e->d0)); /* 0x0055E6 sub.w d0,d2 */
    e->d2 = set_word(e->d2, (uint16_t)((uint16_t)e->d2 & 0x0FFFu));
    e->d5 = set_word(e->d5, (uint16_t)((uint16_t)e->d5 - 1u));       /* 0x0055EC dbra d5 */
    if ((uint16_t)e->d5 != 0xFFFFu)
        goto L55C6;
    e->d0 = swap32(e->a1);                           /* 0x0055F0 */
    e->d3 = swap32(e->d3);                           /* 0x0055F4 */
    {
        uint32_t s = (uint32_t)(uint16_t)e->d3 + (uint32_t)(uint16_t)e->a1;
        e->d3 = set_word(e->d3, (uint16_t)s);        /* 0x0055F6 add.w a1,d3 */
        if (s > 0xFFFFu)                             /* 0x0055F8 bcc */
            e->d0 = set_word(e->d0, (uint16_t)((uint16_t)e->d0 + 1u));
    }
    e->d3 = swap32(e->d3);                           /* 0x0055FC */
    e->d3 = set_word(e->d3, (uint16_t)((uint16_t)e->d3 + (uint16_t)e->d0)); /* 0x0055FE */
    e->d3 = set_word(e->d3, (uint16_t)((uint16_t)e->d3 & 0x0FFFu));
    outer = (int16_t)(uint16_t)((uint16_t)outer - 1u);  /* 0x005604 */
    if (outer >= 0)                                  /* 0x005606 bpl */
        goto L55BE;
    return;

L560C:                                              /* 0x00560C */
    e->d1 = rol32(e->d1, 1);
    e->d1 = rol32(e->d1, 8);
    e->d1 = set_word(e->d1, (uint16_t)((uint16_t)e->d1 & 0x03FFu));
    outer = (int16_t)(uint16_t)e->d7;                /* 0x005614 move.w d7,-(a7) */
    e->d0 = set_word(e->d0, (uint16_t)e->d7);        /* 0x005616 */
    e->d0 = (uint32_t)(uint16_t)e->d0 * (uint32_t)(uint16_t)e->d5;  /* 0x005618 mulu.w d5,d0 */
    e->d0 = set_word(e->d0, (uint16_t)((uint16_t)e->d0 + 8u));       /* 0x00561A */
    e->d0 = set_word(e->d0, (uint16_t)((uint16_t)e->d0 >> 4));       /* 0x00561C */
    e->d3 = set_word(e->d3, (uint16_t)((uint16_t)e->d3 + (uint16_t)e->d0)); /* 0x00561E */
    e->d7 = swap32(e->d7);                           /* 0x005620 */
    e->d0 = set_word(e->d0, (uint16_t)e->d7);        /* 0x005622 */
    e->d0 = (uint32_t)(uint16_t)e->d0 * (uint32_t)(uint16_t)e->d4;  /* 0x005624 mulu.w d4,d0 */
    e->d0 = set_word(e->d0, (uint16_t)((uint16_t)e->d0 + 8u));       /* 0x005626 */
    e->d0 = set_word(e->d0, (uint16_t)((uint16_t)e->d0 >> 4));       /* 0x005628 */
    e->d2 = set_word(e->d2, (uint16_t)((uint16_t)e->d2 + (uint16_t)e->d0)); /* 0x00562A */
    e->d3 = set_word(e->d3, (uint16_t)((uint16_t)e->d3 & 0x0FFFu));  /* 0x00562C */
    e->d2 = set_word(e->d2, (uint16_t)((uint16_t)e->d2 & 0x0FFFu));  /* 0x005630 */
    e->d5 = ror32(e->d5, 4);                         /* 0x005634 */
    e->d4 = ror32(e->d4, 4);                         /* 0x005636 */
    e->d5 = swap32(e->d5);                           /* 0x005638 */
    e->d4 = swap32(e->d4);                           /* 0x00563A */
    e->a1 = e->d5;                                   /* 0x00563C */
    e->a2 = e->d2;                                   /* 0x00563E */

L5640:                                              /* 0x005640 */
    e->d6 = e->a2;
    e->d2 = e->a2;
    e->d6 = swap32(e->d6);
    e->d5 = set_word(e->d5, (uint16_t)e->d7);        /* 0x005646 */
L5648:                                              /* 0x005648 */
    e->d0 = rd32(m, e->a0); e->a0 += 4u;
    if (e->d0 != 0u)
        put_desc(m, &e->a6, e->d0, e->a3, e->d3, e->d2, e->d1);
    e->d0 = swap32(e->d4);                           /* 0x00565C */
    {
        uint16_t x = (uint16_t)e->d6, y = (uint16_t)e->d4;
        e->d6 = set_word(e->d6, (uint16_t)(x - y));  /* 0x005660 sub.w d4,d6 */
        if (x < y)                                   /* 0x005662 bcc */
            e->d0 = set_word(e->d0, (uint16_t)((uint16_t)e->d0 + 1u));
    }
    e->d2 = set_word(e->d2, (uint16_t)((uint16_t)e->d2 - (uint16_t)e->d0)); /* 0x005668 */
    e->d2 = set_word(e->d2, (uint16_t)((uint16_t)e->d2 & 0x0FFFu));
    e->d5 = set_word(e->d5, (uint16_t)((uint16_t)e->d5 - 1u));       /* 0x00566E dbra d5 */
    if ((uint16_t)e->d5 != 0xFFFFu)
        goto L5648;
    e->d0 = swap32(e->a1);                           /* 0x005672 */
    e->d3 = swap32(e->d3);                           /* 0x005676 */
    {
        uint16_t x = (uint16_t)e->d3, y = (uint16_t)e->a1;
        e->d3 = set_word(e->d3, (uint16_t)(x - y));  /* 0x005678 sub.w a1,d3 */
        if (x < y)                                   /* 0x00567A bcc */
            e->d0 = set_word(e->d0, (uint16_t)((uint16_t)e->d0 + 1u));
    }
    e->d3 = swap32(e->d3);                           /* 0x00567E */
    e->d3 = set_word(e->d3, (uint16_t)((uint16_t)e->d3 - (uint16_t)e->d0)); /* 0x005680 */
    e->d3 = set_word(e->d3, (uint16_t)((uint16_t)e->d3 & 0x0FFFu));
    outer = (int16_t)(uint16_t)((uint16_t)outer - 1u);  /* 0x005686 */
    if (outer >= 0)                                  /* 0x005688 bpl */
        goto L5640;
    return;
}

/* The 0x0051A2..0x0051BC / 0x0052D2..0x0052D6 loop of one queue: push the
 * count word, then per record the loop's `pea` (whose value lands in Work RAM),
 * one record, and the label's subq.w #1,(a7) ; bpl test. */
static void queue_run(const f3mem_t *m, em_t *e, uint32_t a5, uint32_t *sp,
                      uint16_t limit, uint16_t cnt_off, uint16_t list_off,
                      uint32_t label)
{
    uint16_t cnt;

    e->d7 = set_word(e->d7, (uint16_t)(limit - rd16(m, a5 + cnt_off)));
    if ((uint16_t)e->d7 == 0u)                       /* 0x0051A0 beq -> next */
        return;
    e->d7 = set_word(e->d7, (uint16_t)((uint16_t)e->d7 - 1u)); /* 0x0051A2 */
    e->a4 = rd32(m, a5 + list_off);                  /* 0x0051A4 movea.l <list>,a4 */
    *sp -= 2u;
    wr16(m, *sp, (uint16_t)e->d7);                   /* 0x0051A8 move.w d7,-(a7) */
    for (;;) {
        *sp -= 4u;
        wr32(m, *sp, label);                         /* pea.l <loop label> */
        e->a0 = rd32(m, e->a4); e->a4 += 4u;         /* movea.l (a4)+,a0 */
        e->d7 = rd32(m, e->a0); e->a0 += 4u;         /* move.l (a0)+,d7 */
        if (e->d7 == 0u)
            em_52e2(m, e);                           /* 0x52E2: one plain sprite */
        else
            em_531a(m, e);                           /* 0x531A: a block */
        *sp += 4u;                                   /* 0x005318 rts -> label */
        cnt = (uint16_t)(rd16(m, *sp) - 1u);
        wr16(m, *sp, cnt);                           /* subq.w #1,(a7) */
        if ((int16_t)cnt < 0)                        /* bpl.b loop head */
            break;
    }
    *sp += 2u;                                       /* addq.w #$2,a7 */
}

int Ea_00520A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    em_t e;
    uint16_t cnt;

    /* the working set starts from the caller's registers (saved once by the
     * 0x005190 movem.l and restored by the 0x0052DC movem.l) */
    e.d0 = r->d[0]; e.d1 = r->d[1]; e.d2 = r->d[2]; e.d3 = r->d[3];
    e.d4 = r->d[4]; e.d5 = r->d[5]; e.d6 = r->d[6]; e.d7 = r->d[7];
    e.a0 = r->a[0]; e.a1 = r->a[1]; e.a2 = r->a[2]; e.a3 = r->a[3];
    e.a4 = r->a[4];
    e.a6 = r->a[6];                                  /* sprite write pointer */

    /* 0x00520A subq.w #1,(a7) ; 0x00520C bpl.b $51FA (loop label = this
     * entry, so the body re-reads the record at 0x51FE..0x5206) */
    cnt = (uint16_t)(rd16(m, sp) - 1u);
    wr16(m, sp, cnt);
    while ((int16_t)cnt >= 0) {
        sp -= 4u;
        wr32(m, sp, 0x00520Au);                        /* 0x51FA pea.l $520a(pc) */
        e.a0 = rd32(m, e.a4); e.a4 += 4u;
        e.d7 = rd32(m, e.a0); e.a0 += 4u;
        if (e.d7 == 0u)
            em_52e2(m, &e);
        else
            em_531a(m, &e);
        sp += 4u;
        cnt = (uint16_t)(rd16(m, sp) - 1u);
        wr16(m, sp, cnt);
    }
    sp += 2u;                                        /* 0x00520E addq.w #$2,a7 */

    /* queue 4: loop label 0x005232, capacity 0x20, used A5+0x1CF8,
     * record stream A5+0x1D10 */
    queue_run(m, &e, a5, &sp, 0x20u, 0x1CF8u, 0x1D10u, 0x005232u);
    /* queue 5: loop label 0x00525A, capacity 0x40, used A5+0x1CF6,
     * record stream A5+0x1D0C */
    queue_run(m, &e, a5, &sp, 0x40u, 0x1CF6u, 0x1D0Cu, 0x00525Au);
    /* queue 6: loop label 0x005282, capacity 0x40, used A5+0x1CF4,
     * record stream A5+0x1D08 */
    queue_run(m, &e, a5, &sp, 0x40u, 0x1CF4u, 0x1D08u, 0x005282u);
    /* queue 7: loop label 0x0052AA, capacity 0x20, used A5+0x1CF2,
     * record stream A5+0x1D04 */
    queue_run(m, &e, a5, &sp, 0x20u, 0x1CF2u, 0x1D04u, 0x0052AAu);
    /* queue 8: loop label 0x0052D2, capacity 0x20, used A5+0x1CF0,
     * record stream A5+0x1D00 */
    queue_run(m, &e, a5, &sp, 0x20u, 0x1CF0u, 0x1D00u, 0x0052D2u);

    /* 0x0052D8 move.l a6,$1ce2(a5) ; 0x0052DC movem.l (a7)+,d0-d7/a0-a4/a6
     * (d0..d7 then a0..a4, a6: 14 longs).  A5 is not restored. */
    wr32(m, a5 + 0x1CE2u, e.a6);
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
    r->a[7] = sp + 56u;                              /* 0x0052E0 rts: the capture's post
     * state is the movem.l unwind (entry SP+0x3A); the pop of 4 is the
     * flush caller's frame, not part of this entry's observed state */
    return 0;
}
