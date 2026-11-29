/* ROM 0x0051E2: per-queue pass counter of the 0x005190 sprite-list flush.
 * 0x005190 walks six sprite queues (count word at A5+0x1CF0..0x1CFC, list
 * head long at A5+0x1D00..0x1D1C), feeding each queue's tile streams to the
 * descriptor emitters at 0x52E2 (row count 0: one 16-byte sprite) and 0x531A
 * (row count: the 0x5348/0x539A/0x53E0/0x5430 block families and, for the
 * 0x5462 tile-bank records, the four 0x54AE/0x5514/0x5594/0x560C variants),
 * which append descriptors at A6.  0x0051E2 is the "subq.w #1,(a7) ; bpl"
 * trampoline every queue comes back to from its emitter's rts: the pass
 * counter lives on the stack under the pushed return address.
 *
 *   0051E2  subq.w #1,(a7) ; bpl.b 0x51D2
 *   0051E6  addq.w #2,a7                              (queue exhausted)
 *   0051E8  d7 = 0x20 - (A5+0x1CFA) ; A4 = [A5+0x1D14] ; push d7 ; pea 0x520A
 *   0051FE  A0 = (A4)+ ; D7 = (A0)+ ; D7==0 -> 0x52E2 else 0x531A
 *   0x5210/0x5238/0x5260/0x5288/0x52B0: the same for queues 2..6
 *   0x52D8  [A5+0x1CE2] = A6 ; movem.l (A7)+,D0-D7/A0-A4/A6 ; rts
 *
 * Entering at 0x51E2 means the preceding queue (A5+0x1CFC / A5+0x1D18) left
 * its counter word on the stack, so the bpl path re-runs that queue's record
 * loop (0x51D2) with the A4 the caller had loaded.
 *
 * The capture's post state is taken at the 0x52E0 rts (PC breakpoint), i.e.
 * after the epilogue movem restored the 14 registers and before the rts pops
 * the return address, so the SP left here is entry+0x3A, as captured.
 *
 * Every register effect is reproduced; the memory output is the A6 descriptor
 * stream (16 bytes per sprite) plus the A5+0x1CE2 store. */
#include "ea_auto.h"

typedef struct {
    uint32_t d0, d1, d2, d3, d4, d5, d6, d7;
    uint32_t a0, a1, a2, a3, a4, a5, a6;
    uint32_t sp;
} ea_st;

static uint32_t ea_swap(uint32_t v)
{
    return (v << 16) | (v >> 16);
}

static uint32_t ea_ror(uint32_t v, unsigned n)
{
    n &= 31u;
    return n ? ((v >> n) | (v << (32u - n))) : v;
}

static uint32_t ea_rol(uint32_t v, unsigned n)
{
    n &= 31u;
    return n ? ((v << n) | (v >> (32u - n))) : v;
}

/* move.w <v>,(a6)+ */
static void ea_put(const f3mem_t *m, ea_st *s, uint32_t v)
{
    wr16(m, s->a6, (uint16_t)v);
    s->a6 += 2u;
}

/* 0x0052E2: row count 0 - one 16-byte sprite from the long at A0 and the
 * seven words at A4.  Ends with the rts at 0x5318. */
static void ea_em_52e2(const f3mem_t *m, ea_st *s)
{
    s->d1 = rd32(m, s->a0);                                   /* 0x0052E2 */
    ea_put(m, s, s->d1);                                      /* 0x0052E4 */

    s->d0 = rd32(m, s->a4); s->a4 += 4u;                      /* 0x0052E6 */
    s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 << 8));/* 0x0052E8 lsl.w #8 */
    s->d0 >>= 8u;                                             /* 0x0052EA lsr.l #8 */
    ea_put(m, s, s->d0);                                      /* 0x0052EC */

    s->d0 = set_word(s->d0, rd16(m, s->a4)); s->a4 += 2u;     /* 0x0052EE */
    s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 & 0x0FFFu)); /* 0x0052F0 */
    ea_put(m, s, s->d0);                                      /* 0x0052F4 */

    s->d0 = set_word(s->d0, rd16(m, s->a4)); s->a4 += 2u;     /* 0x0052F6 */
    s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 & 0x0FFFu)); /* 0x0052F8 */
    ea_put(m, s, s->d0);                                      /* 0x0052FC */

    s->d0 = set_word(s->d0, rd16(m, s->a4)); s->a4 += 2u;     /* 0x0052FE */
    s->d0 = ea_ror(s->d0, 8);                                 /* 0x005300 ror.l #8 */
    s->d0 = set_word(s->d0, rd16(m, s->a4)); s->a4 += 2u;     /* 0x005302 */
    s->d0 = ea_ror(s->d0, 1);                                 /* 0x005304 ror.l #1 */
    s->d0 = set_word(s->d0, rd16(m, s->a4)); s->a4 += 2u;     /* 0x005306 */
    s->d0 = ea_rol(s->d0, 1);                                 /* 0x005308 rol.l #1 */
    s->d0 = ea_rol(s->d0, 8);                                 /* 0x00530A rol.l #8 */
    s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 & 0x03FFu)); /* 0x00530C */
    s->d1 = ea_swap(s->d1);                                   /* 0x005310 swap d1 */
    s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 ^ (uint16_t)s->d1)); /* 0x005312 */
    ea_put(m, s, s->d0);                                      /* 0x005314 */
    s->a6 += 6u;                                              /* 0x005316 */
}

/* 0x00531A: a record with a row count.  D6 = 0: the D4-stepped block
 * families (0x5348 rising rows, 0x539A falling rows, 0x53E0/0x5430 with the
 * row/column offset folded into D5).  D6 != 0: the 0x5462 tile-bank family,
 * which pushes D7 as its outer counter (0x54AE/0x5514/0x5594/0x560C).
 * Every exit is an rts back to the queue's pea target. */
static void ea_em_531a(const f3mem_t *m, ea_st *s)
{
    uint32_t t;
    uint16_t old;
    uint16_t w;

    s->d6 = rd32(m, s->a4); s->a4 += 4u;                      /* 0x00531A */
    if (s->d6 != 0u) goto L5462;                              /* 0x00531C */

    s->d6 = ea_swap(s->d7);                                   /* 0x005320/0x005322 */
    s->d5 = rd32(m, s->a4); s->a4 += 4u;                      /* 0x005324 */
    s->d4 = 0x10u;                                            /* 0x005326 moveq #$10 */
    s->d3 = set_word(s->d3, rd16(m, s->a4)); s->a4 += 2u;     /* 0x005328 */
    s->d3 = ea_ror(s->d3, 8);                                 /* 0x00532A */
    s->d3 = set_word(s->d3, rd16(m, s->a4)); s->a4 += 2u;     /* 0x00532C */
    if ((uint16_t)s->d3 != 0u) goto L537A;                    /* 0x00532E */
    s->d3 = ea_ror(s->d3, 1);                                 /* 0x005332 */
    s->d3 = set_word(s->d3, rd16(m, s->a4)); s->a4 += 2u;     /* 0x005334 */
    if ((uint16_t)s->d3 != 0u) goto L53CC;                    /* 0x005336 */
    s->d3 = ea_rol(s->d3, 1);                                 /* 0x00533A */
    s->d3 = ea_rol(s->d3, 8);                                 /* 0x00533C */
    s->d3 = set_word(s->d3, (uint16_t)((uint16_t)s->d3 & 0x03FFu)); /* 0x00533E */
    s->d5 &= 0x0FFF0FFFu;                                     /* 0x005342 */

L5348:                                                        /* 0x005348 */
    s->d1 = set_word(s->d1, (uint16_t)s->d6);                 /* 0x005348 */
    s->d2 = set_word(s->d2, (uint16_t)s->d5);
    s->d5 = ea_swap(s->d5);                                   /* 0x00534C */
L534E:                                                        /* 0x00534E */
    s->d0 = rd32(m, s->a0); s->a0 += 4u;
    if (s->d0 != 0u) {
        ea_put(m, s, s->d0);                                  /* 0x005352 */
        ea_put(m, s, 0u);                                     /* 0x005354 clr.w (a6)+ */
        ea_put(m, s, s->d5);                                  /* 0x005356 */
        ea_put(m, s, s->d2);                                  /* 0x005358 */
        s->d0 = ea_swap(s->d0);                               /* 0x00535A */
        s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 ^ (uint16_t)s->d3)); /* 0x00535C */
        ea_put(m, s, s->d0);                                  /* 0x00535E */
        s->a6 += 6u;                                          /* 0x005360 */
    }
    s->d2 = set_word(s->d2, (uint16_t)((uint16_t)s->d2 + (uint16_t)s->d4)); /* 0x005362 */
    s->d2 = set_word(s->d2, (uint16_t)((uint16_t)s->d2 & 0x0FFFu));         /* 0x005364 */
    s->d1 = set_word(s->d1, (uint16_t)((uint16_t)s->d1 - 1u));              /* 0x005368 dbra */
    if ((uint16_t)s->d1 != 0xFFFFu) goto L534E;
    s->d5 = set_word(s->d5, (uint16_t)((uint16_t)s->d5 + (uint16_t)s->d4)); /* 0x00536C */
    s->d5 = set_word(s->d5, (uint16_t)((uint16_t)s->d5 & 0x0FFFu));         /* 0x00536E */
    s->d5 = ea_swap(s->d5);                                   /* 0x005372 */
    s->d7 = set_word(s->d7, (uint16_t)((uint16_t)s->d7 - 1u)); /* 0x005374 dbra */
    if ((uint16_t)s->d7 != 0xFFFFu) goto L5348;
    return;                                                   /* 0x005378 rts */

L537A:                                                        /* 0x00537A */
    s->d3 = ea_ror(s->d3, 1);
    s->d3 = set_word(s->d3, rd16(m, s->a4)); s->a4 += 2u;     /* 0x00537C */
    if ((uint16_t)s->d3 != 0u) goto L5412;                    /* 0x00537E */
    s->d3 = ea_rol(s->d3, 1);                                 /* 0x005382 */
    s->d3 = ea_rol(s->d3, 8);                                 /* 0x005384 */
    s->d3 = set_word(s->d3, (uint16_t)((uint16_t)s->d3 & 0x03FFu)); /* 0x005386 */
    s->d0 = set_word(s->d0, (uint16_t)s->d7);                 /* 0x00538A move.w d7,d0 */
    s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 << 4));/* 0x00538C lsl.w #4 */
    s->d5 = ea_swap(s->d5);                                   /* 0x00538E */
    s->d5 = set_word(s->d5, (uint16_t)((uint16_t)s->d5 + (uint16_t)s->d0)); /* 0x005390 */
    s->d5 = ea_swap(s->d5);                                   /* 0x005392 */
    s->d5 &= 0x0FFF0FFFu;                                     /* 0x005394 */

L539A:                                                        /* 0x00539A */
    s->d1 = set_word(s->d1, (uint16_t)s->d6);
    s->d2 = set_word(s->d2, (uint16_t)s->d5);
    s->d5 = ea_swap(s->d5);                                   /* 0x00539E */
L53A0:                                                        /* 0x0053A0 */
    s->d0 = rd32(m, s->a0); s->a0 += 4u;
    if (s->d0 != 0u) {
        ea_put(m, s, s->d0);                                  /* 0x0053A4 */
        ea_put(m, s, 0u);                                     /* 0x0053A6 */
        ea_put(m, s, s->d5);                                  /* 0x0053A8 */
        ea_put(m, s, s->d2);                                  /* 0x0053AA */
        s->d0 = ea_swap(s->d0);                               /* 0x0053AC */
        s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 ^ (uint16_t)s->d3)); /* 0x0053AE */
        ea_put(m, s, s->d0);                                  /* 0x0053B0 */
        s->a6 += 6u;                                          /* 0x0053B2 */
    }
    s->d2 = set_word(s->d2, (uint16_t)((uint16_t)s->d2 + (uint16_t)s->d4)); /* 0x0053B4 */
    s->d2 = set_word(s->d2, (uint16_t)((uint16_t)s->d2 & 0x0FFFu));         /* 0x0053B6 */
    s->d1 = set_word(s->d1, (uint16_t)((uint16_t)s->d1 - 1u));              /* 0x0053BA dbra */
    if ((uint16_t)s->d1 != 0xFFFFu) goto L53A0;
    s->d5 = set_word(s->d5, (uint16_t)((uint16_t)s->d5 - (uint16_t)s->d4)); /* 0x0053BE */
    s->d5 = set_word(s->d5, (uint16_t)((uint16_t)s->d5 & 0x0FFFu));         /* 0x0053C0 */
    s->d5 = ea_swap(s->d5);                                   /* 0x0053C4 */
    s->d7 = set_word(s->d7, (uint16_t)((uint16_t)s->d7 - 1u)); /* 0x0053C6 dbra */
    if ((uint16_t)s->d7 != 0xFFFFu) goto L539A;
    return;                                                   /* 0x0053CA rts */

L53CC:                                                        /* 0x0053CC */
    s->d3 = ea_rol(s->d3, 1);
    s->d3 = ea_rol(s->d3, 8);
    s->d3 = set_word(s->d3, (uint16_t)((uint16_t)s->d3 & 0x03FFu)); /* 0x0053D0 */
    s->d0 = set_word(s->d0, (uint16_t)s->d6);                 /* 0x0053D4 move.w d6,d0 */
    s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 << 4));/* 0x0053D6 */
    s->d5 = set_word(s->d5, (uint16_t)((uint16_t)s->d5 + (uint16_t)s->d0)); /* 0x0053D8 */
    s->d5 &= 0x0FFF0FFFu;                                     /* 0x0053DA */

L53E0:                                                        /* 0x0053E0 */
    s->d1 = set_word(s->d1, (uint16_t)s->d6);
    s->d2 = set_word(s->d2, (uint16_t)s->d5);
    s->d5 = ea_swap(s->d5);                                   /* 0x0053E4 */
L53E6:                                                        /* 0x0053E6 */
    s->d0 = rd32(m, s->a0); s->a0 += 4u;
    if (s->d0 != 0u) {
        ea_put(m, s, s->d0);                                  /* 0x0053EA */
        ea_put(m, s, 0u);                                     /* 0x0053EC */
        ea_put(m, s, s->d5);                                  /* 0x0053EE */
        ea_put(m, s, s->d2);                                  /* 0x0053F0 */
        s->d0 = ea_swap(s->d0);                               /* 0x0053F2 */
        s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 ^ (uint16_t)s->d3)); /* 0x0053F4 */
        ea_put(m, s, s->d0);                                  /* 0x0053F6 */
        s->a6 += 6u;                                          /* 0x0053F8 */
    }
    s->d2 = set_word(s->d2, (uint16_t)((uint16_t)s->d2 - (uint16_t)s->d4)); /* 0x0053FA */
    s->d2 = set_word(s->d2, (uint16_t)((uint16_t)s->d2 & 0x0FFFu));         /* 0x0053FC */
    s->d1 = set_word(s->d1, (uint16_t)((uint16_t)s->d1 - 1u));              /* 0x005400 dbra */
    if ((uint16_t)s->d1 != 0xFFFFu) goto L53E6;
    s->d5 = set_word(s->d5, (uint16_t)((uint16_t)s->d5 + (uint16_t)s->d4)); /* 0x005404 */
    s->d5 = set_word(s->d5, (uint16_t)((uint16_t)s->d5 & 0x0FFFu));         /* 0x005406 */
    s->d5 = ea_swap(s->d5);                                   /* 0x00540A */
    s->d7 = set_word(s->d7, (uint16_t)((uint16_t)s->d7 - 1u)); /* 0x00540C dbra */
    if ((uint16_t)s->d7 != 0xFFFFu) goto L53E0;
    return;                                                   /* 0x005410 rts */

L5412:                                                        /* 0x005412 */
    s->d3 = ea_rol(s->d3, 1);
    s->d3 = ea_rol(s->d3, 8);
    s->d3 = set_word(s->d3, (uint16_t)((uint16_t)s->d3 & 0x03FFu)); /* 0x005416 */
    s->d0 = set_word(s->d0, (uint16_t)s->d7);                 /* 0x00541A move.w d7,d0 */
    s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 << 4));/* 0x00541C */
    s->d5 = ea_swap(s->d5);                                   /* 0x00541E */
    s->d5 = set_word(s->d5, (uint16_t)((uint16_t)s->d5 + (uint16_t)s->d0)); /* 0x005420 */
    s->d0 = set_word(s->d0, (uint16_t)s->d6);                 /* 0x005422 move.w d6,d0 */
    s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 << 4));/* 0x005424 */
    s->d5 = ea_swap(s->d5);                                   /* 0x005426 */
    s->d5 = set_word(s->d5, (uint16_t)((uint16_t)s->d5 + (uint16_t)s->d0)); /* 0x005428 */
    s->d5 &= 0x0FFF0FFFu;                                     /* 0x00542A */

L5430:                                                        /* 0x005430 */
    s->d1 = set_word(s->d1, (uint16_t)s->d6);
    s->d2 = set_word(s->d2, (uint16_t)s->d5);
    s->d5 = ea_swap(s->d5);                                   /* 0x005434 */
L5436:                                                        /* 0x005436 */
    s->d0 = rd32(m, s->a0); s->a0 += 4u;
    if (s->d0 != 0u) {
        ea_put(m, s, s->d0);                                  /* 0x00543A */
        ea_put(m, s, 0u);                                     /* 0x00543C */
        ea_put(m, s, s->d5);                                  /* 0x00543E */
        ea_put(m, s, s->d2);                                  /* 0x005440 */
        s->d0 = ea_swap(s->d0);                               /* 0x005442 */
        s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 ^ (uint16_t)s->d3)); /* 0x005444 */
        ea_put(m, s, s->d0);                                  /* 0x005446 */
        s->a6 += 6u;                                          /* 0x005448 */
    }
    s->d2 = set_word(s->d2, (uint16_t)((uint16_t)s->d2 - (uint16_t)s->d4)); /* 0x00544A */
    s->d2 = set_word(s->d2, (uint16_t)((uint16_t)s->d2 & 0x0FFFu));         /* 0x00544C */
    s->d1 = set_word(s->d1, (uint16_t)((uint16_t)s->d1 - 1u));              /* 0x005450 dbra */
    if ((uint16_t)s->d1 != 0xFFFFu) goto L5436;
    s->d5 = set_word(s->d5, (uint16_t)((uint16_t)s->d5 - (uint16_t)s->d4)); /* 0x005454 */
    s->d5 = set_word(s->d5, (uint16_t)((uint16_t)s->d5 & 0x0FFFu));         /* 0x005456 */
    s->d5 = ea_swap(s->d5);                                   /* 0x00545A */
    s->d7 = set_word(s->d7, (uint16_t)((uint16_t)s->d7 - 1u)); /* 0x00545C dbra */
    if ((uint16_t)s->d7 != 0xFFFFu) goto L5430;
    return;                                                   /* 0x005460 rts */

L5462:                                                        /* 0x005462 */
    s->d5 = s->d6;                                            /* 0x005462 */
    s->d6 = set_word(s->d6, (uint16_t)((uint16_t)s->d6 << 8));/* 0x005464 lsl.w #8 */
    s->d6 >>= 8u;                                             /* 0x005466 lsr.l #8 */
    s->d6 = set_word(s->d6, (uint16_t)((uint16_t)s->d6 & 0xFFF0u)); /* 0x005468 */
    s->a3 = (uint32_t)(int32_t)(int16_t)(uint16_t)s->d6;      /* 0x00546C movea.w d6,a3 */
    s->d5 &= 0x00FF00FFu;                                     /* 0x00546E */
    s->d4 = s->d5;                                            /* 0x005474 */
    s->d4 = ea_swap(s->d4);                                   /* 0x005476 */
    s->d5 = (uint32_t)(int32_t)(int16_t)(uint16_t)s->d5;      /* 0x005478 ext.l */
    s->d4 = (uint32_t)(int32_t)(int16_t)(uint16_t)s->d4;      /* 0x00547A ext.l */
    s->d5 = set_word(s->d5, (uint16_t)(uint8_t)~(uint8_t)s->d5); /* 0x00547C not.b */
    s->d4 = set_word(s->d4, (uint16_t)(uint8_t)~(uint8_t)s->d4); /* 0x00547E not.b */
    s->d5 = set_word(s->d5, (uint16_t)((uint16_t)s->d5 + 1u)); /* 0x005480 addq.w #1 */
    s->d4 = set_word(s->d4, (uint16_t)((uint16_t)s->d4 + 1u)); /* 0x005482 addq.w #1 */
    s->d3 = set_word(s->d3, 0x8000u);                         /* 0x005484 */
    s->d2 = set_word(s->d2, 0x8000u);                         /* 0x005488 */
    s->d3 = ea_swap(s->d3);                                   /* 0x00548C */
    s->d2 = ea_swap(s->d2);                                   /* 0x00548E */
    s->d3 = set_word(s->d3, rd16(m, s->a4)); s->a4 += 2u;     /* 0x005490 */
    s->d2 = set_word(s->d2, rd16(m, s->a4)); s->a4 += 2u;     /* 0x005492 */
    s->d1 = set_word(s->d1, rd16(m, s->a4)); s->a4 += 2u;     /* 0x005494 */
    s->d1 = ea_ror(s->d1, 8);                                 /* 0x005496 */
    s->d1 = set_word(s->d1, rd16(m, s->a4)); s->a4 += 2u;     /* 0x005498 */
    if ((uint16_t)s->d1 != 0u) goto L5514;                    /* 0x00549A */
    s->d1 = ea_ror(s->d1, 1);                                 /* 0x00549E */
    s->d1 = set_word(s->d1, rd16(m, s->a4)); s->a4 += 2u;     /* 0x0054A0 */
    if ((uint16_t)s->d1 != 0u) goto L5594;                    /* 0x0054A2 */
    s->d1 = ea_rol(s->d1, 1);                                 /* 0x0054A6 */
    s->d1 = ea_rol(s->d1, 8);                                 /* 0x0054A8 */
    s->d1 = set_word(s->d1, (uint16_t)((uint16_t)s->d1 & 0x03FFu)); /* 0x0054AA */

    /* 0x0054AE: rows rising, columns rising. */
    s->sp -= 2u; wr16(m, s->sp, (uint16_t)s->d7);             /* 0x0054AE move.w d7,-(a7) */
    s->d7 = ea_swap(s->d7);                                   /* 0x0054B0 */
    s->d3 = set_word(s->d3, (uint16_t)((uint16_t)s->d3 & 0x0FFFu)); /* 0x0054B2 */
    s->d2 = set_word(s->d2, (uint16_t)((uint16_t)s->d2 & 0x0FFFu)); /* 0x0054B6 */
    s->d5 = ea_ror(s->d5, 4);                                 /* 0x0054BA */
    s->d4 = ea_ror(s->d4, 4);                                 /* 0x0054BC */
    s->d5 = ea_swap(s->d5);                                   /* 0x0054BE */
    s->d4 = ea_swap(s->d4);                                   /* 0x0054C0 */
    s->a1 = s->d5;                                            /* 0x0054C2 movea.l d5,a1 */
    s->a2 = s->d2;                                            /* 0x0054C4 movea.l d2,a2 */
L54C6:                                                        /* 0x0054C6 */
    s->d6 = s->a2;
    s->d2 = s->a2;
    s->d6 = ea_swap(s->d6);                                   /* 0x0054CA */
    s->d5 = set_word(s->d5, (uint16_t)s->d7);                 /* 0x0054CC move.w d7,d5 */
L54CE:                                                        /* 0x0054CE */
    s->d0 = rd32(m, s->a0); s->a0 += 4u;
    if (s->d0 != 0u) {
        ea_put(m, s, s->d0);                                  /* 0x0054D2 */
        ea_put(m, s, s->a3);                                  /* 0x0054D4 move.w a3,(a6)+ */
        ea_put(m, s, s->d3);                                  /* 0x0054D6 */
        ea_put(m, s, s->d2);                                  /* 0x0054D8 */
        s->d0 = ea_swap(s->d0);                               /* 0x0054DA */
        s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 ^ (uint16_t)s->d1)); /* 0x0054DC */
        ea_put(m, s, s->d0);                                  /* 0x0054DE */
        s->a6 += 6u;                                          /* 0x0054E0 */
    }
    s->d0 = s->d4;                                            /* 0x0054E2 */
    s->d0 = ea_swap(s->d0);                                   /* 0x0054E4 */
    t = (uint32_t)(uint16_t)s->d6 + (uint32_t)(uint16_t)s->d4;/* 0x0054E6 add.w d4,d6 */
    s->d6 = set_word(s->d6, (uint16_t)t);
    if (t > 0xFFFFu)                                          /* 0x0054E8 bcc */
        s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 + 1u)); /* 0x0054EC */
    s->d2 = set_word(s->d2, (uint16_t)((uint16_t)s->d2 + (uint16_t)s->d0)); /* 0x0054EE */
    s->d2 = set_word(s->d2, (uint16_t)((uint16_t)s->d2 & 0x0FFFu));         /* 0x0054F0 */
    s->d5 = set_word(s->d5, (uint16_t)((uint16_t)s->d5 - 1u));              /* 0x0054F4 dbra */
    if ((uint16_t)s->d5 != 0xFFFFu) goto L54CE;
    s->d0 = s->a1;                                            /* 0x0054F8 */
    s->d0 = ea_swap(s->d0);                                   /* 0x0054FA */
    s->d3 = ea_swap(s->d3);                                   /* 0x0054FC */
    t = (uint32_t)(uint16_t)s->d3 + (uint32_t)(uint16_t)s->a1; /* 0x0054FE add.w a1,d3 */
    s->d3 = set_word(s->d3, (uint16_t)t);
    if (t > 0xFFFFu)                                          /* 0x005500 bcc */
        s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 + 1u)); /* 0x005502 */
    s->d3 = ea_swap(s->d3);                                   /* 0x005504 */
    s->d3 = set_word(s->d3, (uint16_t)((uint16_t)s->d3 + (uint16_t)s->d0)); /* 0x005506 */
    s->d3 = set_word(s->d3, (uint16_t)((uint16_t)s->d3 & 0x0FFFu));         /* 0x005508 */
    w = (uint16_t)(rd16(m, s->sp) - 1u);                      /* 0x00550C subq.w #1,(a7) */
    wr16(m, s->sp, w);
    if ((int16_t)w >= 0) goto L54C6;                          /* 0x00550E bpl */
    s->sp += 2u;                                              /* 0x005510 */
    return;                                                   /* 0x005512 rts */

L5514:                                                        /* 0x005514 */
    s->d1 = ea_ror(s->d1, 1);
    s->d1 = set_word(s->d1, rd16(m, s->a4)); s->a4 += 2u;     /* 0x005516 */
    if ((uint16_t)s->d1 != 0u) goto L560C;                    /* 0x005518 */
    s->d1 = ea_rol(s->d1, 1);                                 /* 0x00551C */
    s->d1 = ea_rol(s->d1, 8);                                 /* 0x00551E */
    s->d1 = set_word(s->d1, (uint16_t)((uint16_t)s->d1 & 0x03FFu)); /* 0x005520 */

    /* 0x005524: rows rising, columns falling. */
    s->sp -= 2u; wr16(m, s->sp, (uint16_t)s->d7);             /* 0x005524 move.w d7,-(a7) */
    s->d0 = set_word(s->d0, (uint16_t)s->d7);                 /* 0x005526 move.w d7,d0 */
    s->d7 = ea_swap(s->d7);                                   /* 0x005528 */
    s->d0 = (uint16_t)((uint16_t)s->d0 * (uint16_t)s->d5);    /* 0x00552A mulu.w d5,d0 */
    s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 + 8u));/* 0x00552C */
    s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 >> 4));/* 0x00552E lsr.w #4 */
    s->d3 = set_word(s->d3, (uint16_t)((uint16_t)s->d3 + (uint16_t)s->d0)); /* 0x005530 */
    s->d3 = set_word(s->d3, (uint16_t)((uint16_t)s->d3 & 0x0FFFu));         /* 0x005532 */
    s->d2 = set_word(s->d2, (uint16_t)((uint16_t)s->d2 & 0x0FFFu));         /* 0x005536 */
    s->d5 = ea_ror(s->d5, 4);                                 /* 0x00553A */
    s->d4 = ea_ror(s->d4, 4);                                 /* 0x00553C */
    s->d5 = ea_swap(s->d5);                                   /* 0x00553E */
    s->d4 = ea_swap(s->d4);                                   /* 0x005540 */
    s->a1 = s->d5;                                            /* 0x005542 */
    s->a2 = s->d2;                                            /* 0x005544 */
L5546:                                                        /* 0x005546 */
    s->d6 = s->a2;
    s->d2 = s->a2;
    s->d6 = ea_swap(s->d6);                                   /* 0x00554A */
    s->d5 = set_word(s->d5, (uint16_t)s->d7);                 /* 0x00554C */
L554E:                                                        /* 0x00554E */
    s->d0 = rd32(m, s->a0); s->a0 += 4u;
    if (s->d0 != 0u) {
        ea_put(m, s, s->d0);                                  /* 0x005552 */
        ea_put(m, s, s->a3);                                  /* 0x005554 */
        ea_put(m, s, s->d3);                                  /* 0x005556 */
        ea_put(m, s, s->d2);                                  /* 0x005558 */
        s->d0 = ea_swap(s->d0);                               /* 0x00555A */
        s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 ^ (uint16_t)s->d1)); /* 0x00555C */
        ea_put(m, s, s->d0);                                  /* 0x00555E */
        s->a6 += 6u;                                          /* 0x005560 */
    }
    s->d0 = s->d4;                                            /* 0x005562 */
    s->d0 = ea_swap(s->d0);                                   /* 0x005564 */
    t = (uint32_t)(uint16_t)s->d6 + (uint32_t)(uint16_t)s->d4;/* 0x005566 add.w d4,d6 */
    s->d6 = set_word(s->d6, (uint16_t)t);
    if (t > 0xFFFFu)                                          /* 0x005568 bcc */
        s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 + 1u)); /* 0x00556C */
    s->d2 = set_word(s->d2, (uint16_t)((uint16_t)s->d2 + (uint16_t)s->d0)); /* 0x00556E */
    s->d2 = set_word(s->d2, (uint16_t)((uint16_t)s->d2 & 0x0FFFu));         /* 0x005570 */
    s->d5 = set_word(s->d5, (uint16_t)((uint16_t)s->d5 - 1u));              /* 0x005574 dbra */
    if ((uint16_t)s->d5 != 0xFFFFu) goto L554E;
    s->d0 = s->a1;                                            /* 0x005578 */
    s->d0 = ea_swap(s->d0);                                   /* 0x00557A */
    s->d3 = ea_swap(s->d3);                                   /* 0x00557C */
    old = (uint16_t)s->d3;
    t = (uint32_t)old - (uint32_t)(uint16_t)s->a1;            /* 0x00557E sub.w a1,d3 */
    s->d3 = set_word(s->d3, (uint16_t)t);
    if ((uint32_t)old < (uint32_t)(uint16_t)s->a1)            /* 0x005580 bcc */
        s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 + 1u)); /* 0x005582 */
    s->d3 = ea_swap(s->d3);                                   /* 0x005584 */
    s->d3 = set_word(s->d3, (uint16_t)((uint16_t)s->d3 - (uint16_t)s->d0)); /* 0x005586 */
    s->d3 = set_word(s->d3, (uint16_t)((uint16_t)s->d3 & 0x0FFFu));         /* 0x005588 */
    w = (uint16_t)(rd16(m, s->sp) - 1u);                      /* 0x00558C */
    wr16(m, s->sp, w);
    if ((int16_t)w >= 0) goto L5546;                          /* 0x00558E bpl */
    s->sp += 2u;                                              /* 0x005590 */
    return;                                                   /* 0x005592 rts */

L5594:                                                        /* 0x005594 */
    s->d1 = ea_rol(s->d1, 1);
    s->d1 = ea_rol(s->d1, 8);
    s->d1 = set_word(s->d1, (uint16_t)((uint16_t)s->d1 & 0x03FFu)); /* 0x005598 */

    /* 0x00559C: rows falling, columns rising. */
    s->sp -= 2u; wr16(m, s->sp, (uint16_t)s->d7);             /* 0x00559C move.w d7,-(a7) */
    s->d7 = ea_swap(s->d7);                                   /* 0x00559E */
    s->d0 = set_word(s->d0, (uint16_t)s->d7);                 /* 0x0055A0 move.w d7,d0 */
    s->d0 = (uint16_t)((uint16_t)s->d0 * (uint16_t)s->d4);    /* 0x0055A2 mulu.w d4,d0 */
    s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 + 8u));/* 0x0055A4 */
    s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 >> 4));/* 0x0055A6 lsr.w #4 */
    s->d2 = set_word(s->d2, (uint16_t)((uint16_t)s->d2 + (uint16_t)s->d0)); /* 0x0055A8 */
    s->d3 = set_word(s->d3, (uint16_t)((uint16_t)s->d3 & 0x0FFFu));         /* 0x0055AA */
    s->d2 = set_word(s->d2, (uint16_t)((uint16_t)s->d2 & 0x0FFFu));         /* 0x0055AE */
    s->d5 = ea_ror(s->d5, 4);                                 /* 0x0055B2 */
    s->d4 = ea_ror(s->d4, 4);                                 /* 0x0055B4 */
    s->d5 = ea_swap(s->d5);                                   /* 0x0055B6 */
    s->d4 = ea_swap(s->d4);                                   /* 0x0055B8 */
    s->a1 = s->d5;                                            /* 0x0055BA */
    s->a2 = s->d2;                                            /* 0x0055BC */
L55BE:                                                        /* 0x0055BE */
    s->d6 = s->a2;
    s->d2 = s->a2;
    s->d6 = ea_swap(s->d6);                                   /* 0x0055C2 */
    s->d5 = set_word(s->d5, (uint16_t)s->d7);                 /* 0x0055C4 */
L55C6:                                                        /* 0x0055C6 */
    s->d0 = rd32(m, s->a0); s->a0 += 4u;
    if (s->d0 != 0u) {
        ea_put(m, s, s->d0);                                  /* 0x0055CA */
        ea_put(m, s, s->a3);                                  /* 0x0055CC */
        ea_put(m, s, s->d3);                                  /* 0x0055CE */
        ea_put(m, s, s->d2);                                  /* 0x0055D0 */
        s->d0 = ea_swap(s->d0);                               /* 0x0055D2 */
        s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 ^ (uint16_t)s->d1)); /* 0x0055D4 */
        ea_put(m, s, s->d0);                                  /* 0x0055D6 */
        s->a6 += 6u;                                          /* 0x0055D8 */
    }
    s->d0 = s->d4;                                            /* 0x0055DA */
    s->d0 = ea_swap(s->d0);                                   /* 0x0055DC */
    old = (uint16_t)s->d6;
    t = (uint32_t)old - (uint32_t)(uint16_t)s->d4;            /* 0x0055DE sub.w d4,d6 */
    s->d6 = set_word(s->d6, (uint16_t)t);
    if ((uint32_t)old < (uint32_t)(uint16_t)s->d4)            /* 0x0055E0 bcc */
        s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 + 1u)); /* 0x0055E4 */
    s->d2 = set_word(s->d2, (uint16_t)((uint16_t)s->d2 - (uint16_t)s->d0)); /* 0x0055E6 */
    s->d2 = set_word(s->d2, (uint16_t)((uint16_t)s->d2 & 0x0FFFu));         /* 0x0055E8 */
    s->d5 = set_word(s->d5, (uint16_t)((uint16_t)s->d5 - 1u));              /* 0x0055EC dbra */
    if ((uint16_t)s->d5 != 0xFFFFu) goto L55C6;
    s->d0 = s->a1;                                            /* 0x0055F0 */
    s->d0 = ea_swap(s->d0);                                   /* 0x0055F2 */
    s->d3 = ea_swap(s->d3);                                   /* 0x0055F4 */
    t = (uint32_t)(uint16_t)s->d3 + (uint32_t)(uint16_t)s->a1; /* 0x0055F6 add.w a1,d3 */
    s->d3 = set_word(s->d3, (uint16_t)t);
    if (t > 0xFFFFu)                                          /* 0x0055F8 bcc */
        s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 + 1u)); /* 0x0055FA */
    s->d3 = ea_swap(s->d3);                                   /* 0x0055FC */
    s->d3 = set_word(s->d3, (uint16_t)((uint16_t)s->d3 + (uint16_t)s->d0)); /* 0x0055FE */
    s->d3 = set_word(s->d3, (uint16_t)((uint16_t)s->d3 & 0x0FFFu));         /* 0x005600 */
    w = (uint16_t)(rd16(m, s->sp) - 1u);                      /* 0x005604 */
    wr16(m, s->sp, w);
    if ((int16_t)w >= 0) goto L55BE;                          /* 0x005606 bpl */
    s->sp += 2u;                                              /* 0x005608 */
    return;                                                   /* 0x00560A rts */

L560C:                                                        /* 0x00560C */
    s->d1 = ea_rol(s->d1, 1);
    s->d1 = ea_rol(s->d1, 8);
    s->d1 = set_word(s->d1, (uint16_t)((uint16_t)s->d1 & 0x03FFu)); /* 0x005610 */

    /* 0x005614: rows falling, columns falling. */
    s->sp -= 2u; wr16(m, s->sp, (uint16_t)s->d7);             /* 0x005614 move.w d7,-(a7) */
    s->d0 = set_word(s->d0, (uint16_t)s->d7);                 /* 0x005616 move.w d7,d0 */
    s->d0 = (uint16_t)((uint16_t)s->d0 * (uint16_t)s->d5);    /* 0x005618 mulu.w d5,d0 */
    s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 + 8u));/* 0x00561A */
    s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 >> 4));/* 0x00561C lsr.w #4 */
    s->d3 = set_word(s->d3, (uint16_t)((uint16_t)s->d3 + (uint16_t)s->d0)); /* 0x00561E */
    s->d7 = ea_swap(s->d7);                                   /* 0x005620 */
    s->d0 = set_word(s->d0, (uint16_t)s->d7);                 /* 0x005622 move.w d7,d0 */
    s->d0 = (uint16_t)((uint16_t)s->d0 * (uint16_t)s->d4);    /* 0x005624 mulu.w d4,d0 */
    s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 + 8u));/* 0x005626 */
    s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 >> 4));/* 0x005628 */
    s->d2 = set_word(s->d2, (uint16_t)((uint16_t)s->d2 + (uint16_t)s->d0)); /* 0x00562A */
    s->d3 = set_word(s->d3, (uint16_t)((uint16_t)s->d3 & 0x0FFFu));         /* 0x00562C */
    s->d2 = set_word(s->d2, (uint16_t)((uint16_t)s->d2 & 0x0FFFu));         /* 0x005630 */
    s->d5 = ea_ror(s->d5, 4);                                 /* 0x005634 */
    s->d4 = ea_ror(s->d4, 4);                                 /* 0x005636 */
    s->d5 = ea_swap(s->d5);                                   /* 0x005638 */
    s->d4 = ea_swap(s->d4);                                   /* 0x00563A */
    s->a1 = s->d5;                                            /* 0x00563C */
    s->a2 = s->d2;                                            /* 0x00563E */
L5640:                                                        /* 0x005640 */
    s->d6 = s->a2;
    s->d2 = s->a2;
    s->d6 = ea_swap(s->d6);                                   /* 0x005644 */
    s->d5 = set_word(s->d5, (uint16_t)s->d7);                 /* 0x005646 */
L5648:                                                        /* 0x005648 */
    s->d0 = rd32(m, s->a0); s->a0 += 4u;
    if (s->d0 != 0u) {
        ea_put(m, s, s->d0);                                  /* 0x00564C */
        ea_put(m, s, s->a3);                                  /* 0x00564E */
        ea_put(m, s, s->d3);                                  /* 0x005650 */
        ea_put(m, s, s->d2);                                  /* 0x005652 */
        s->d0 = ea_swap(s->d0);                               /* 0x005654 */
        s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 ^ (uint16_t)s->d1)); /* 0x005656 */
        ea_put(m, s, s->d0);                                  /* 0x005658 */
        s->a6 += 6u;                                          /* 0x00565A */
    }
    s->d0 = s->d4;                                            /* 0x00565C */
    s->d0 = ea_swap(s->d0);                                   /* 0x00565E */
    old = (uint16_t)s->d6;
    t = (uint32_t)old - (uint32_t)(uint16_t)s->d4;            /* 0x005660 sub.w d4,d6 */
    s->d6 = set_word(s->d6, (uint16_t)t);
    if ((uint32_t)old < (uint32_t)(uint16_t)s->d4)            /* 0x005662 bcc */
        s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 + 1u)); /* 0x005666 */
    s->d2 = set_word(s->d2, (uint16_t)((uint16_t)s->d2 - (uint16_t)s->d0)); /* 0x005668 */
    s->d2 = set_word(s->d2, (uint16_t)((uint16_t)s->d2 & 0x0FFFu));         /* 0x00566A */
    s->d5 = set_word(s->d5, (uint16_t)((uint16_t)s->d5 - 1u));              /* 0x00566E dbra */
    if ((uint16_t)s->d5 != 0xFFFFu) goto L5648;
    s->d0 = s->a1;                                            /* 0x005672 */
    s->d0 = ea_swap(s->d0);                                   /* 0x005674 */
    s->d3 = ea_swap(s->d3);                                   /* 0x005676 */
    old = (uint16_t)s->d3;
    t = (uint32_t)old - (uint32_t)(uint16_t)s->a1;            /* 0x005678 sub.w a1,d3 */
    s->d3 = set_word(s->d3, (uint16_t)t);
    if ((uint32_t)old < (uint32_t)(uint16_t)s->a1)            /* 0x00567A bcc */
        s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 + 1u)); /* 0x00567C */
    s->d3 = ea_swap(s->d3);                                   /* 0x00567E */
    s->d3 = set_word(s->d3, (uint16_t)((uint16_t)s->d3 - (uint16_t)s->d0)); /* 0x005680 */
    s->d3 = set_word(s->d3, (uint16_t)((uint16_t)s->d3 & 0x0FFFu));         /* 0x005682 */
    w = (uint16_t)(rd16(m, s->sp) - 1u);                      /* 0x005686 */
    wr16(m, s->sp, w);
    if ((int16_t)w >= 0) goto L5640;                          /* 0x005688 bpl */
    s->sp += 2u;                                              /* 0x00568A */
    return;                                                   /* 0x00568C rts */
}

/* One queue pass, 0x51E8/0x5210/0x5238/0x5260/0x5288/0x52B0: the count word
 * at A5+CNT sets D7, the list head at A5+LIST loads A4, the pass counter is
 * pushed under the pea'd return address RET, and each record's pointer comes
 * from (A4)+ with its row count at (A0)+. */
static void ea_queue(const f3mem_t *m, ea_st *s, uint16_t base,
                     uint32_t cnt_addr, uint32_t list_addr, uint32_t ret)
{
    uint16_t w;

    s->d7 = set_word(s->d7, base);
    s->d7 = set_word(s->d7, (uint16_t)((uint16_t)s->d7 - rd16(m, cnt_addr)));
    if ((uint16_t)s->d7 == 0u)
        return;
    s->d7 = set_word(s->d7, (uint16_t)((uint16_t)s->d7 - 1u));
    s->a4 = rd32(m, list_addr);
    s->sp -= 2u;
    wr16(m, s->sp, (uint16_t)s->d7);
    for (;;) {
        s->sp -= 4u;
        wr32(m, s->sp, ret);                       /* pea */
        s->a0 = rd32(m, s->a4);
        s->a4 += 4u;
        s->d7 = rd32(m, s->a0);
        s->a0 += 4u;
        if (s->d7 == 0u)
            ea_em_52e2(m, s);
        else
            ea_em_531a(m, s);
        s->sp += 4u;                               /* the emitter's rts pops it */
        w = (uint16_t)(rd16(m, s->sp) - 1u);       /* subq.w #1,(a7) */
        wr16(m, s->sp, w);
        if ((int16_t)w < 0)
            break;
    }
    s->sp += 2u;
}

int Ea_0051E2(const f3mem_t *m, f3regs_t *r)
{
    ea_st s;

    s.d0 = r->d[0]; s.d1 = r->d[1]; s.d2 = r->d[2]; s.d3 = r->d[3];
    s.d4 = r->d[4]; s.d5 = r->d[5]; s.d6 = r->d[6]; s.d7 = r->d[7];
    s.a0 = r->a[0]; s.a1 = r->a[1]; s.a2 = r->a[2]; s.a3 = r->a[3];
    s.a4 = r->a[4]; s.a5 = r->a[5]; s.a6 = r->a[6];
    s.sp = r->a[7];

    /* 0x0051E2: the pass counter of the preceding queue (A5+0x1CFC /
     * A5+0x1D18) sits at the top of the stack. */
    for (;;) {
        uint16_t w = (uint16_t)(rd16(m, s.sp) - 1u);   /* 0x0051E2 */
        wr16(m, s.sp, w);
        if ((int16_t)w >= 0) {                          /* 0x0051E4 bpl */
            s.sp -= 4u;                                 /* 0x0051D2 pea.l 0x51E2 */
            wr32(m, s.sp, 0x0051E2u);
            s.a0 = rd32(m, s.a4);                       /* 0x0051D6 movea.l (a4)+,a0 */
            s.a4 += 4u;
            s.d7 = rd32(m, s.a0);                       /* 0x0051D8 move.l (a0)+,d7 */
            s.a0 += 4u;
            if (s.d7 == 0u)
                ea_em_52e2(m, &s);
            else
                ea_em_531a(m, &s);
            s.sp += 4u;                                 /* rts back to 0x51E2 */
            continue;
        }
        s.sp += 2u;                                     /* 0x0051E6 addq.w #2,a7 */
        break;
    }

    ea_queue(m, &s, 0x20u, s.a5 + 0x1CFAu, s.a5 + 0x1D14u, 0x00520Au); /* 0x0051E8 */
    ea_queue(m, &s, 0x20u, s.a5 + 0x1CF8u, s.a5 + 0x1D10u, 0x005232u); /* 0x005210 */
    ea_queue(m, &s, 0x40u, s.a5 + 0x1CF6u, s.a5 + 0x1D0Cu, 0x00525Au); /* 0x005238 */
    ea_queue(m, &s, 0x40u, s.a5 + 0x1CF4u, s.a5 + 0x1D08u, 0x005282u); /* 0x005260 */
    ea_queue(m, &s, 0x20u, s.a5 + 0x1CF2u, s.a5 + 0x1D04u, 0x0052AAu); /* 0x005288 */
    ea_queue(m, &s, 0x20u, s.a5 + 0x1CF0u, s.a5 + 0x1D00u, 0x0052D2u); /* 0x0052B0 */

    wr32(m, s.a5 + 0x1CE2u, s.a6);                      /* 0x0052D8 */
    r->d[0] = rd32(m, s.sp + 0u);                       /* 0x0052DC movem.l (a7)+ */
    r->d[1] = rd32(m, s.sp + 4u);
    r->d[2] = rd32(m, s.sp + 8u);
    r->d[3] = rd32(m, s.sp + 12u);
    r->d[4] = rd32(m, s.sp + 16u);
    r->d[5] = rd32(m, s.sp + 20u);
    r->d[6] = rd32(m, s.sp + 24u);
    r->d[7] = rd32(m, s.sp + 28u);
    r->a[0] = rd32(m, s.sp + 32u);
    r->a[1] = rd32(m, s.sp + 36u);
    r->a[2] = rd32(m, s.sp + 40u);
    r->a[3] = rd32(m, s.sp + 44u);
    r->a[4] = rd32(m, s.sp + 48u);
    r->a[6] = rd32(m, s.sp + 52u);
    s.sp += 56u;                                        /* 14 longs */

    /* 0x0052E0 is the rts; the capture's post state is taken there, so the
     * return address is not popped here. */
    r->a[7] = s.sp;
    return 0;
}
