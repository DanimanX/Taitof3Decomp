/* ROM 0x005282: tail of the sprite-list flush whose head is 0x005190.
 *
 * 0x005282 is a loop label, not a function entry: the 0x005190 flush walks
 * eight per-queue tile streams (A5+0x1CF0..0x1CFE are the counts, A5+0x1D00..
 * 0x1D1C the stream cursors, A5+0x1CE2 the sprite cursor A6).  Each queue
 * pushes a word counter plus `pea 0x0052AA` and emits one record per pass; the
 * emitter's rts returns to the pushed label, which counts the pass down and
 * loops.  Entering at 0x005282 therefore means: finish queue 6's record loop,
 * then queues 7 and 8, then the shared epilogue.
 *
 *   005282  subq.w #1,(a7) ; bpl 0x5272      finish one queue-6 pass
 *   005286  addq.w #2,a7
 *   005288  d7 = 0x20 - A5[0x1CF2] ; beq 0x52B0 ; queue 7 from A5[0x1D04]
 *   0052B0  d7 = 0x20 - A5[0x1CF0] ; beq 0x52D8 ; queue 8 from A5[0x1D00]
 *   0052D8  A5[0x1CE2] = a6 ; movem.l (a7)+,d0-d7/a0-a4/a6 ; rts
 *
 * A record's first long is its row count: 0 emits one 16-byte sprite
 * (0x52E2), non-zero the block emitters (0x531A: four 0x5348/0x539A/0x53E0/
 * 0x5430 row families, plus the 0x5462 tile-bank family with its own four
 * variants 0x54A6/0x5514/0x5594/0x560C).  Every one of them writes 16 bytes
 * per sprite at A6 and rts's back to the pushed loop label, so they are
 * reproduced here as static helpers. */
#include "ea_auto.h"

typedef struct {
    uint32_t d[8];
    uint32_t a[7];      /* a[0..6] = A0..A6 */
    uint32_t sp;
} ea_ctx;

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

/* 16-byte sprite: d0.w, zero, d5.w, d2.w, swap(d0).w ^ d3.w, then A6 += 6. */
static void desc_std(const f3mem_t *m, ea_ctx *g, uint32_t d0, uint32_t d5,
                     uint32_t d2, uint32_t d3)
{
    wr16(m, g->a[6], (uint16_t)d0); g->a[6] += 2u;
    wr16(m, g->a[6], 0u);           g->a[6] += 2u;
    wr16(m, g->a[6], (uint16_t)d5); g->a[6] += 2u;
    wr16(m, g->a[6], (uint16_t)d2); g->a[6] += 2u;
    wr16(m, g->a[6], (uint16_t)((uint16_t)swap32(d0) ^ (uint16_t)d3));
    g->a[6] += 8u;
}

/* Tile-bank 16-byte sprite: d0.w, a3.w, d3.w, d2.w, swap(d0).w ^ d1.w. */
static void desc_a3(const f3mem_t *m, ea_ctx *g, uint32_t d0, uint32_t a3,
                    uint32_t d3, uint32_t d2, uint32_t d1)
{
    wr16(m, g->a[6], (uint16_t)d0); g->a[6] += 2u;
    wr16(m, g->a[6], (uint16_t)a3); g->a[6] += 2u;
    wr16(m, g->a[6], (uint16_t)d3); g->a[6] += 2u;
    wr16(m, g->a[6], (uint16_t)d2); g->a[6] += 2u;
    wr16(m, g->a[6], (uint16_t)((uint16_t)swap32(d0) ^ (uint16_t)d1));
    g->a[6] += 8u;
}

/* 0x0052E2: row count 0 - one sprite from the long at A0 and five words at A4.
 * Ends with the rts at 0x005318. */
static void em_52e2(const f3mem_t *m, ea_ctx *g)
{
    uint32_t d0;

    g->d[1] = rd32(m, g->a[0]);                              /* 0x0052E2 */
    wr16(m, g->a[6], (uint16_t)g->d[1]); g->a[6] += 2u;      /* 0x0052E4 */
    d0 = rd32(m, g->a[4]); g->a[4] += 4u;                    /* 0x0052E6 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 << 8));        /* 0x0052E8 lsl.w #8 */
    d0 >>= 8;                                                /* 0x0052EA lsr.l #8 */
    wr16(m, g->a[6], (uint16_t)d0); g->a[6] += 2u;           /* 0x0052EC */
    d0 = set_word(d0, (uint16_t)(rd16(m, g->a[4]) & 0x0FFFu));
    g->a[4] += 2u;                                           /* 0x0052EE/0x0052F0 */
    wr16(m, g->a[6], (uint16_t)d0); g->a[6] += 2u;           /* 0x0052F4 */
    d0 = set_word(d0, (uint16_t)(rd16(m, g->a[4]) & 0x0FFFu));
    g->a[4] += 2u;                                           /* 0x0052F6/0x0052F8 */
    wr16(m, g->a[6], (uint16_t)d0); g->a[6] += 2u;           /* 0x0052FC */
    d0 = set_word(d0, rd16(m, g->a[4])); g->a[4] += 2u;      /* 0x0052FE */
    d0 = ror32(d0, 8);                                       /* 0x005300 ror.l #8 */
    d0 = set_word(d0, rd16(m, g->a[4])); g->a[4] += 2u;      /* 0x005302 */
    d0 = ror32(d0, 1);                                       /* 0x005304 ror.l #1 */
    d0 = set_word(d0, rd16(m, g->a[4])); g->a[4] += 2u;      /* 0x005306 */
    d0 = rol32(d0, 1);                                       /* 0x005308 rol.l #1 */
    d0 = rol32(d0, 8);                                       /* 0x00530A rol.l #8 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 & 0x03FFu));   /* 0x00530C andi.w */
    g->d[1] = swap32(g->d[1]);                               /* 0x005310 swap d1 */
    wr16(m, g->a[6], (uint16_t)((uint16_t)d0 ^ (uint16_t)g->d[1]));
    g->a[6] += 2u;                                           /* 0x005312/0x005314 */
    g->a[6] += 6u;                                           /* 0x005316 */
}

/* 0x005514: tile-bank variant entered when the third flag word is non-zero.
 * Row step adds, D3 steps down by A1.  Ends with the rts at 0x005512. */
static void blk_5514(const f3mem_t *m, ea_ctx *g)
{
    uint32_t w;

    g->d[1] = ror32(g->d[1], 1);                              /* 0x005514 */
    g->d[1] = set_word(g->d[1], rd16(m, g->a[4])); g->a[4] += 2u; /* 0x005516 */
    g->d[1] = rol32(g->d[1], 1);                              /* 0x00551C */
    g->d[1] = rol32(g->d[1], 8);                              /* 0x00551E */
    g->d[1] = set_word(g->d[1], (uint16_t)((uint16_t)g->d[1] & 0x03FFu)); /* 0x005520 */
    g->sp -= 2u; wr16(m, g->sp, (uint16_t)g->d[7]);           /* 0x005524 move.w d7,-(a7) */
    g->d[0] = set_word(g->d[0], (uint16_t)g->d[7]);           /* 0x005526 move.w d7,d0 */
    g->d[7] = swap32(g->d[7]);                                /* 0x005528 swap d7 */
    g->d[0] = (uint32_t)(uint16_t)g->d[0] * (uint32_t)(uint16_t)g->d[5]; /* 0x00552A mulu.w */
    g->d[0] = set_word(g->d[0], (uint16_t)((uint16_t)g->d[0] + 8u)); /* 0x00552C addq.w #8 */
    g->d[0] = set_word(g->d[0], (uint16_t)((uint16_t)g->d[0] >> 4)); /* 0x00552E lsr.w #4 */
    g->d[3] = set_word(g->d[3], (uint16_t)((uint16_t)g->d[3] + (uint16_t)g->d[0])); /* 0x005530 */
    g->d[3] = set_word(g->d[3], (uint16_t)((uint16_t)g->d[3] & 0x0FFFu)); /* 0x005532 */
    g->d[2] = set_word(g->d[2], (uint16_t)((uint16_t)g->d[2] & 0x0FFFu)); /* 0x005536 */
    g->d[5] = ror32(g->d[5], 4);                              /* 0x00553A */
    g->d[4] = ror32(g->d[4], 4);                              /* 0x00553C */
    g->d[5] = swap32(g->d[5]);                                /* 0x00553E */
    g->d[4] = swap32(g->d[4]);                                /* 0x005540 */
    g->a[1] = g->d[5];                                        /* 0x005542 movea.l d5,a1 */
    g->a[2] = g->d[2];                                        /* 0x005544 movea.l d2,a2 */
    for (;;) {
        g->d[6] = g->a[2];                                    /* 0x005546 move.l a2,d6 */
        g->d[2] = g->a[2];                                    /* 0x005548 */
        g->d[6] = swap32(g->d[6]);                            /* 0x00554A */
        g->d[5] = set_word(g->d[5], (uint16_t)g->d[7]);       /* 0x00554C move.w d7,d5 */
        for (;;) {
            g->d[0] = rd32(m, g->a[0]); g->a[0] += 4u;        /* 0x00554E */
            if (g->d[0] != 0u)                                /* 0x005550 beq */
                desc_a3(m, g, g->d[0], g->a[3], g->d[3], g->d[2], g->d[1]);
            g->d[0] = swap32(g->d[4]);                        /* 0x005562/0x005564 */
            w = (uint32_t)(uint16_t)g->d[6] + (uint32_t)(uint16_t)g->d[4];
            g->d[6] = set_word(g->d[6], (uint16_t)w);         /* 0x005566 add.w d4,d6 */
            if (w > 0xFFFFu)                                  /* 0x005568 bcc */
                g->d[0] = set_word(g->d[0], (uint16_t)((uint16_t)g->d[0] + 1u));
            g->d[2] = set_word(g->d[2], (uint16_t)((uint16_t)g->d[2] + (uint16_t)g->d[0]));
            g->d[2] = set_word(g->d[2], (uint16_t)((uint16_t)g->d[2] & 0x0FFFu));
            g->d[5] = set_word(g->d[5], (uint16_t)((uint16_t)g->d[5] - 1u)); /* 0x005574 dbra */
            if ((uint16_t)g->d[5] == 0xFFFFu)
                break;
        }
        g->d[0] = swap32(g->a[1]);                            /* 0x005578/0x00557A */
        g->d[3] = swap32(g->d[3]);                            /* 0x00557C */
        w = (uint32_t)(uint16_t)g->d[3] - (uint32_t)(uint16_t)g->a[1];
        g->d[3] = set_word(g->d[3], (uint16_t)w);             /* 0x00557E sub.w a1,d3 */
        if (w > 0xFFFFu)                                      /* borrow => bcc not taken */
            g->d[0] = set_word(g->d[0], (uint16_t)((uint16_t)g->d[0] + 1u));
        g->d[3] = swap32(g->d[3]);                            /* 0x005584 */
        g->d[3] = set_word(g->d[3], (uint16_t)((uint16_t)g->d[3] - (uint16_t)g->d[0]));
        g->d[3] = set_word(g->d[3], (uint16_t)((uint16_t)g->d[3] & 0x0FFFu));
        w = (uint16_t)(rd16(m, g->sp) - 1u);                  /* 0x00558C subq.w #1,(a7) */
        wr16(m, g->sp, (uint16_t)w);
        if ((w & 0x8000u) != 0u)                              /* 0x00558E bpl */
            break;
    }
    g->sp += 2u;                                              /* 0x005590 addq.w #2,a7 */
}

/* 0x005594: tile-bank variant entered when the third flag word is zero and the
 * fourth is non-zero.  Row step subtracts, D3 steps up by A1. */
static void blk_5594(const f3mem_t *m, ea_ctx *g)
{
    uint32_t w;

    g->d[1] = rol32(g->d[1], 1);                              /* 0x005594 */
    g->d[1] = rol32(g->d[1], 8);                              /* 0x005596 */
    g->d[1] = set_word(g->d[1], (uint16_t)((uint16_t)g->d[1] & 0x03FFu)); /* 0x005598 */
    g->sp -= 2u; wr16(m, g->sp, (uint16_t)g->d[7]);           /* 0x00559C */
    g->d[7] = swap32(g->d[7]);                                /* 0x00559E */
    g->d[0] = set_word(g->d[0], (uint16_t)g->d[7]);           /* 0x0055A0 move.w d7,d0 */
    g->d[0] = (uint32_t)(uint16_t)g->d[0] * (uint32_t)(uint16_t)g->d[4]; /* 0x0055A2 mulu.w */
    g->d[0] = set_word(g->d[0], (uint16_t)((uint16_t)g->d[0] + 8u)); /* 0x0055A4 */
    g->d[0] = set_word(g->d[0], (uint16_t)((uint16_t)g->d[0] >> 4)); /* 0x0055A6 */
    g->d[2] = set_word(g->d[2], (uint16_t)((uint16_t)g->d[2] + (uint16_t)g->d[0])); /* 0x0055A8 */
    g->d[3] = set_word(g->d[3], (uint16_t)((uint16_t)g->d[3] & 0x0FFFu)); /* 0x0055AA */
    g->d[2] = set_word(g->d[2], (uint16_t)((uint16_t)g->d[2] & 0x0FFFu)); /* 0x0055AE */
    g->d[5] = ror32(g->d[5], 4);                              /* 0x0055B2 */
    g->d[4] = ror32(g->d[4], 4);                              /* 0x0055B4 */
    g->d[5] = swap32(g->d[5]);                                /* 0x0055B6 */
    g->d[4] = swap32(g->d[4]);                                /* 0x0055B8 */
    g->a[1] = g->d[5];                                        /* 0x0055BA */
    g->a[2] = g->d[2];                                        /* 0x0055BC */
    for (;;) {
        g->d[6] = g->a[2];                                    /* 0x0055BE */
        g->d[2] = g->a[2];                                    /* 0x0055C0 */
        g->d[6] = swap32(g->d[6]);                            /* 0x0055C2 */
        g->d[5] = set_word(g->d[5], (uint16_t)g->d[7]);       /* 0x0055C4 */
        for (;;) {
            g->d[0] = rd32(m, g->a[0]); g->a[0] += 4u;        /* 0x0055C6 */
            if (g->d[0] != 0u)                                /* 0x0055C8 beq */
                desc_a3(m, g, g->d[0], g->a[3], g->d[3], g->d[2], g->d[1]);
            g->d[0] = swap32(g->d[4]);                        /* 0x0055DA/0x0055DC */
            w = (uint32_t)(uint16_t)g->d[6] - (uint32_t)(uint16_t)g->d[4];
            g->d[6] = set_word(g->d[6], (uint16_t)w);         /* 0x0055DE sub.w d4,d6 */
            if (w > 0xFFFFu)                                  /* borrow => bcc not taken */
                g->d[0] = set_word(g->d[0], (uint16_t)((uint16_t)g->d[0] + 1u));
            g->d[2] = set_word(g->d[2], (uint16_t)((uint16_t)g->d[2] - (uint16_t)g->d[0]));
            g->d[2] = set_word(g->d[2], (uint16_t)((uint16_t)g->d[2] & 0x0FFFu));
            g->d[5] = set_word(g->d[5], (uint16_t)((uint16_t)g->d[5] - 1u)); /* 0x0055EC */
            if ((uint16_t)g->d[5] == 0xFFFFu)
                break;
        }
        g->d[0] = swap32(g->a[1]);                            /* 0x0055F0/0x0055F2 */
        g->d[3] = swap32(g->d[3]);                            /* 0x0055F4 */
        w = (uint32_t)(uint16_t)g->d[3] + (uint32_t)(uint16_t)g->a[1];
        g->d[3] = set_word(g->d[3], (uint16_t)w);             /* 0x0055F6 add.w a1,d3 */
        if (w > 0xFFFFu)                                      /* 0x0055F8 bcc */
            g->d[0] = set_word(g->d[0], (uint16_t)((uint16_t)g->d[0] + 1u));
        g->d[3] = swap32(g->d[3]);                            /* 0x0055FC */
        g->d[3] = set_word(g->d[3], (uint16_t)((uint16_t)g->d[3] + (uint16_t)g->d[0]));
        g->d[3] = set_word(g->d[3], (uint16_t)((uint16_t)g->d[3] & 0x0FFFu));
        w = (uint16_t)(rd16(m, g->sp) - 1u);                  /* 0x005604 */
        wr16(m, g->sp, (uint16_t)w);
        if ((w & 0x8000u) != 0u)                              /* 0x005606 bpl */
            break;
    }
    g->sp += 2u;                                              /* 0x005608 */
}

/* 0x00560C: tile-bank variant with both flag words non-zero (two mulu row
 * steps).  Ends with the rts at 0x00568C. */
static void blk_560c(const f3mem_t *m, ea_ctx *g)
{
    uint32_t w;

    g->d[1] = rol32(g->d[1], 1);                              /* 0x00560C */
    g->d[1] = rol32(g->d[1], 8);                              /* 0x00560E */
    g->d[1] = set_word(g->d[1], (uint16_t)((uint16_t)g->d[1] & 0x03FFu)); /* 0x005610 */
    g->sp -= 2u; wr16(m, g->sp, (uint16_t)g->d[7]);           /* 0x005614 */
    g->d[0] = set_word(g->d[0], (uint16_t)g->d[7]);           /* 0x005616 */
    g->d[0] = (uint32_t)(uint16_t)g->d[0] * (uint32_t)(uint16_t)g->d[5]; /* 0x005618 */
    g->d[0] = set_word(g->d[0], (uint16_t)((uint16_t)g->d[0] + 8u)); /* 0x00561A */
    g->d[0] = set_word(g->d[0], (uint16_t)((uint16_t)g->d[0] >> 4)); /* 0x00561C */
    g->d[3] = set_word(g->d[3], (uint16_t)((uint16_t)g->d[3] + (uint16_t)g->d[0])); /* 0x00561E */
    g->d[7] = swap32(g->d[7]);                                /* 0x005620 */
    g->d[0] = set_word(g->d[0], (uint16_t)g->d[7]);           /* 0x005622 */
    g->d[0] = (uint32_t)(uint16_t)g->d[0] * (uint32_t)(uint16_t)g->d[4]; /* 0x005624 */
    g->d[0] = set_word(g->d[0], (uint16_t)((uint16_t)g->d[0] + 8u)); /* 0x005626 */
    g->d[0] = set_word(g->d[0], (uint16_t)((uint16_t)g->d[0] >> 4)); /* 0x005628 */
    g->d[2] = set_word(g->d[2], (uint16_t)((uint16_t)g->d[2] + (uint16_t)g->d[0])); /* 0x00562A */
    g->d[3] = set_word(g->d[3], (uint16_t)((uint16_t)g->d[3] & 0x0FFFu)); /* 0x00562C */
    g->d[2] = set_word(g->d[2], (uint16_t)((uint16_t)g->d[2] & 0x0FFFu)); /* 0x005630 */
    g->d[5] = ror32(g->d[5], 4);                              /* 0x005634 */
    g->d[4] = ror32(g->d[4], 4);                              /* 0x005636 */
    g->d[5] = swap32(g->d[5]);                                /* 0x005638 */
    g->d[4] = swap32(g->d[4]);                                /* 0x00563A */
    g->a[1] = g->d[5];                                        /* 0x00563C */
    g->a[2] = g->d[2];                                        /* 0x00563E */
    for (;;) {
        g->d[6] = g->a[2];                                    /* 0x005640 */
        g->d[2] = g->a[2];                                    /* 0x005642 */
        g->d[6] = swap32(g->d[6]);                            /* 0x005644 */
        g->d[5] = set_word(g->d[5], (uint16_t)g->d[7]);       /* 0x005646 */
        for (;;) {
            g->d[0] = rd32(m, g->a[0]); g->a[0] += 4u;        /* 0x005648 */
            if (g->d[0] != 0u)                                /* 0x00564A beq */
                desc_a3(m, g, g->d[0], g->a[3], g->d[3], g->d[2], g->d[1]);
            g->d[0] = swap32(g->d[4]);                        /* 0x00565C/0x00565E */
            w = (uint32_t)(uint16_t)g->d[6] - (uint32_t)(uint16_t)g->d[4];
            g->d[6] = set_word(g->d[6], (uint16_t)w);         /* 0x005660 sub.w d4,d6 */
            if (w > 0xFFFFu)
                g->d[0] = set_word(g->d[0], (uint16_t)((uint16_t)g->d[0] + 1u));
            g->d[2] = set_word(g->d[2], (uint16_t)((uint16_t)g->d[2] - (uint16_t)g->d[0]));
            g->d[2] = set_word(g->d[2], (uint16_t)((uint16_t)g->d[2] & 0x0FFFu));
            g->d[5] = set_word(g->d[5], (uint16_t)((uint16_t)g->d[5] - 1u)); /* 0x00566E */
            if ((uint16_t)g->d[5] == 0xFFFFu)
                break;
        }
        g->d[0] = swap32(g->a[1]);                            /* 0x005672/0x005674 */
        g->d[3] = swap32(g->d[3]);                            /* 0x005676 */
        w = (uint32_t)(uint16_t)g->d[3] - (uint32_t)(uint16_t)g->a[1];
        g->d[3] = set_word(g->d[3], (uint16_t)w);             /* 0x005678 sub.w a1,d3 */
        if (w > 0xFFFFu)
            g->d[0] = set_word(g->d[0], (uint16_t)((uint16_t)g->d[0] + 1u));
        g->d[3] = swap32(g->d[3]);                            /* 0x00567E */
        g->d[3] = set_word(g->d[3], (uint16_t)((uint16_t)g->d[3] - (uint16_t)g->d[0]));
        g->d[3] = set_word(g->d[3], (uint16_t)((uint16_t)g->d[3] & 0x0FFFu));
        w = (uint16_t)(rd16(m, g->sp) - 1u);                  /* 0x005686 */
        wr16(m, g->sp, (uint16_t)w);
        if ((w & 0x8000u) != 0u)                              /* 0x005688 bpl */
            break;
    }
    g->sp += 2u;                                              /* 0x00568A */
}

/* 0x00531A: block emitter.  d6 = next long of the record; non-zero is the
 * 0x5462 tile-bank family, zero the four 0x5348/0x539A/0x53E0/0x5430 row
 * families selected by the flag words.  Each family's rts returns to the
 * caller's loop label. */
static void em_531a(const f3mem_t *m, ea_ctx *g)
{
    uint32_t w;

    g->d[6] = rd32(m, g->a[4]); g->a[4] += 4u;                /* 0x00531A move.l (a4)+,d6 */
    if (g->d[6] != 0u)                                        /* 0x00531C bne.w 0x5462 */
        goto L5462;

    g->d[6] = swap32(g->d[7]);                                /* 0x005320/0x005322 */
    g->d[5] = rd32(m, g->a[4]); g->a[4] += 4u;                /* 0x005324 */
    g->d[4] = 0x00000010u;                                    /* 0x005326 moveq #$10,d4 */
    g->d[3] = set_word(g->d[3], rd16(m, g->a[4])); g->a[4] += 2u; /* 0x005328 */
    g->d[3] = ror32(g->d[3], 8);                              /* 0x00532A */
    g->d[3] = set_word(g->d[3], rd16(m, g->a[4])); g->a[4] += 2u; /* 0x00532C */
    if ((uint16_t)g->d[3] != 0u)                              /* 0x00532E bne.w 0x537A */
        goto L537A;
    g->d[3] = ror32(g->d[3], 1);                              /* 0x005332 */
    g->d[3] = set_word(g->d[3], rd16(m, g->a[4])); g->a[4] += 2u; /* 0x005334 */
    if ((uint16_t)g->d[3] != 0u)                              /* 0x005336 bne.w 0x53CC */
        goto L53CC;
    g->d[3] = rol32(g->d[3], 1);                              /* 0x00533A */
    g->d[3] = rol32(g->d[3], 8);                              /* 0x00533C */
    g->d[3] = set_word(g->d[3], (uint16_t)((uint16_t)g->d[3] & 0x03FFu)); /* 0x00533E */
    g->d[5] &= 0x0FFF0FFFu;                                   /* 0x005342 andi.l */

    /* 0x005348: rows step D2 up, D5 up. */
    for (;;) {
        g->d[1] = set_word(g->d[1], (uint16_t)g->d[6]);       /* move.w d6,d1 */
        g->d[2] = set_word(g->d[2], (uint16_t)g->d[5]);       /* move.w d5,d2 */
        g->d[5] = swap32(g->d[5]);                            /* swap d5 */
        for (;;) {
            g->d[0] = rd32(m, g->a[0]); g->a[0] += 4u;        /* 0x00534E */
            if (g->d[0] != 0u)                                /* 0x005350 beq */
                desc_std(m, g, g->d[0], g->d[5], g->d[2], g->d[3]);
            g->d[2] = set_word(g->d[2], (uint16_t)((uint16_t)g->d[2] + (uint16_t)g->d[4]));
            g->d[2] = set_word(g->d[2], (uint16_t)((uint16_t)g->d[2] & 0x0FFFu));
            g->d[1] = set_word(g->d[1], (uint16_t)((uint16_t)g->d[1] - 1u)); /* 0x005368 dbra */
            if ((uint16_t)g->d[1] == 0xFFFFu)
                break;
        }
        g->d[5] = set_word(g->d[5], (uint16_t)((uint16_t)g->d[5] + (uint16_t)g->d[4]));
        g->d[5] = set_word(g->d[5], (uint16_t)((uint16_t)g->d[5] & 0x0FFFu));
        g->d[5] = swap32(g->d[5]);                            /* 0x005372 */
        g->d[7] = set_word(g->d[7], (uint16_t)((uint16_t)g->d[7] - 1u)); /* 0x005374 dbra */
        if ((uint16_t)g->d[7] == 0xFFFFu)
            break;
    }
    return;                                                   /* 0x005378 rts */

L537A:                                                        /* 0x00537A */
    g->d[3] = ror32(g->d[3], 1);                              /* 0x00537A */
    g->d[3] = set_word(g->d[3], rd16(m, g->a[4])); g->a[4] += 2u; /* 0x00537C */
    if ((uint16_t)g->d[3] != 0u)                              /* 0x00537E bne.w 0x5412 */
        goto L5412;
    g->d[3] = rol32(g->d[3], 1);                              /* 0x005382 */
    g->d[3] = rol32(g->d[3], 8);                              /* 0x005384 */
    g->d[3] = set_word(g->d[3], (uint16_t)((uint16_t)g->d[3] & 0x03FFu)); /* 0x005386 */
    g->d[0] = set_word(g->d[0], (uint16_t)g->d[7]);           /* 0x00538A move.w d7,d0 */
    g->d[0] = set_word(g->d[0], (uint16_t)((uint16_t)g->d[0] << 4)); /* 0x00538C lsl.w #4 */
    g->d[5] = swap32(g->d[5]);                                /* 0x00538E */
    g->d[5] = set_word(g->d[5], (uint16_t)((uint16_t)g->d[5] + (uint16_t)g->d[0]));
    g->d[5] = swap32(g->d[5]);                                /* 0x005392 */
    g->d[5] &= 0x0FFF0FFFu;                                   /* 0x005394 */

    /* 0x00539A: rows step D2 up, D5 down. */
    for (;;) {
        g->d[1] = set_word(g->d[1], (uint16_t)g->d[6]);
        g->d[2] = set_word(g->d[2], (uint16_t)g->d[5]);
        g->d[5] = swap32(g->d[5]);
        for (;;) {
            g->d[0] = rd32(m, g->a[0]); g->a[0] += 4u;        /* 0x0053A0 */
            if (g->d[0] != 0u)
                desc_std(m, g, g->d[0], g->d[5], g->d[2], g->d[3]);
            g->d[2] = set_word(g->d[2], (uint16_t)((uint16_t)g->d[2] + (uint16_t)g->d[4]));
            g->d[2] = set_word(g->d[2], (uint16_t)((uint16_t)g->d[2] & 0x0FFFu));
            g->d[1] = set_word(g->d[1], (uint16_t)((uint16_t)g->d[1] - 1u)); /* 0x0053BA */
            if ((uint16_t)g->d[1] == 0xFFFFu)
                break;
        }
        g->d[5] = set_word(g->d[5], (uint16_t)((uint16_t)g->d[5] - (uint16_t)g->d[4]));
        g->d[5] = set_word(g->d[5], (uint16_t)((uint16_t)g->d[5] & 0x0FFFu));
        g->d[5] = swap32(g->d[5]);                            /* 0x0053C4 */
        g->d[7] = set_word(g->d[7], (uint16_t)((uint16_t)g->d[7] - 1u)); /* 0x0053C6 */
        if ((uint16_t)g->d[7] == 0xFFFFu)
            break;
    }
    return;                                                   /* 0x0053CA rts */

L53CC:                                                        /* 0x0053CC */
    g->d[3] = rol32(g->d[3], 1);                              /* 0x0053CC */
    g->d[3] = rol32(g->d[3], 8);                              /* 0x0053CE */
    g->d[3] = set_word(g->d[3], (uint16_t)((uint16_t)g->d[3] & 0x03FFu)); /* 0x0053D0 */
    g->d[0] = set_word(g->d[0], (uint16_t)g->d[6]);           /* 0x0053D4 move.w d6,d0 */
    g->d[0] = set_word(g->d[0], (uint16_t)((uint16_t)g->d[0] << 4)); /* 0x0053D6 */
    g->d[5] = set_word(g->d[5], (uint16_t)((uint16_t)g->d[5] + (uint16_t)g->d[0]));
    g->d[5] &= 0x0FFF0FFFu;                                   /* 0x0053DA */

    /* 0x0053E0: rows step D2 down, D5 up. */
    for (;;) {
        g->d[1] = set_word(g->d[1], (uint16_t)g->d[6]);
        g->d[2] = set_word(g->d[2], (uint16_t)g->d[5]);
        g->d[5] = swap32(g->d[5]);
        for (;;) {
            g->d[0] = rd32(m, g->a[0]); g->a[0] += 4u;        /* 0x0053E6 */
            if (g->d[0] != 0u)
                desc_std(m, g, g->d[0], g->d[5], g->d[2], g->d[3]);
            g->d[2] = set_word(g->d[2], (uint16_t)((uint16_t)g->d[2] - (uint16_t)g->d[4]));
            g->d[2] = set_word(g->d[2], (uint16_t)((uint16_t)g->d[2] & 0x0FFFu));
            g->d[1] = set_word(g->d[1], (uint16_t)((uint16_t)g->d[1] - 1u)); /* 0x005400 */
            if ((uint16_t)g->d[1] == 0xFFFFu)
                break;
        }
        g->d[5] = set_word(g->d[5], (uint16_t)((uint16_t)g->d[5] + (uint16_t)g->d[4]));
        g->d[5] = set_word(g->d[5], (uint16_t)((uint16_t)g->d[5] & 0x0FFFu));
        g->d[5] = swap32(g->d[5]);                            /* 0x00540A */
        g->d[7] = set_word(g->d[7], (uint16_t)((uint16_t)g->d[7] - 1u)); /* 0x00540C */
        if ((uint16_t)g->d[7] == 0xFFFFu)
            break;
    }
    return;                                                   /* 0x005410 rts */

L5412:                                                        /* 0x005412 */
    g->d[3] = rol32(g->d[3], 1);                              /* 0x005412 */
    g->d[3] = rol32(g->d[3], 8);                              /* 0x005414 */
    g->d[3] = set_word(g->d[3], (uint16_t)((uint16_t)g->d[3] & 0x03FFu)); /* 0x005416 */
    g->d[0] = set_word(g->d[0], (uint16_t)g->d[7]);           /* 0x00541A */
    g->d[0] = set_word(g->d[0], (uint16_t)((uint16_t)g->d[0] << 4)); /* 0x00541C */
    g->d[5] = swap32(g->d[5]);                                /* 0x00541E */
    g->d[5] = set_word(g->d[5], (uint16_t)((uint16_t)g->d[5] + (uint16_t)g->d[0]));
    g->d[0] = set_word(g->d[0], (uint16_t)g->d[6]);           /* 0x005422 */
    g->d[0] = set_word(g->d[0], (uint16_t)((uint16_t)g->d[0] << 4)); /* 0x005424 */
    g->d[5] = swap32(g->d[5]);                                /* 0x005426 */
    g->d[5] = set_word(g->d[5], (uint16_t)((uint16_t)g->d[5] + (uint16_t)g->d[0]));
    g->d[5] &= 0x0FFF0FFFu;                                   /* 0x00542A */

    /* 0x005430: rows step D2 down, D5 down. */
    for (;;) {
        g->d[1] = set_word(g->d[1], (uint16_t)g->d[6]);
        g->d[2] = set_word(g->d[2], (uint16_t)g->d[5]);
        g->d[5] = swap32(g->d[5]);
        for (;;) {
            g->d[0] = rd32(m, g->a[0]); g->a[0] += 4u;        /* 0x005436 */
            if (g->d[0] != 0u)
                desc_std(m, g, g->d[0], g->d[5], g->d[2], g->d[3]);
            g->d[2] = set_word(g->d[2], (uint16_t)((uint16_t)g->d[2] - (uint16_t)g->d[4]));
            g->d[2] = set_word(g->d[2], (uint16_t)((uint16_t)g->d[2] & 0x0FFFu));
            g->d[1] = set_word(g->d[1], (uint16_t)((uint16_t)g->d[1] - 1u)); /* 0x005450 */
            if ((uint16_t)g->d[1] == 0xFFFFu)
                break;
        }
        g->d[5] = set_word(g->d[5], (uint16_t)((uint16_t)g->d[5] - (uint16_t)g->d[4]));
        g->d[5] = set_word(g->d[5], (uint16_t)((uint16_t)g->d[5] & 0x0FFFu));
        g->d[5] = swap32(g->d[5]);                            /* 0x00545A */
        g->d[7] = set_word(g->d[7], (uint16_t)((uint16_t)g->d[7] - 1u)); /* 0x00545C */
        if ((uint16_t)g->d[7] == 0xFFFFu)
            break;
    }
    return;                                                   /* 0x005460 rts */

L5462:                                                        /* 0x005462 d6 != 0 */
    g->d[5] = g->d[6];                                        /* 0x005462 move.l d6,d5 */
    g->d[6] = set_word(g->d[6], (uint16_t)((uint16_t)g->d[6] << 8)); /* 0x005464 lsl.w #8 */
    g->d[6] >>= 8;                                            /* 0x005466 lsr.l #8 */
    g->d[6] = set_word(g->d[6], (uint16_t)((uint16_t)g->d[6] & 0xFFF0u)); /* 0x005468 */
    g->a[3] = (uint32_t)(int32_t)(int16_t)(uint16_t)g->d[6];  /* 0x00546C movea.w d6,a3 */
    g->d[5] &= 0x00FF00FFu;                                   /* 0x00546E andi.l */
    g->d[4] = g->d[5];                                        /* 0x005474 move.l d5,d4 */
    g->d[4] = swap32(g->d[4]);                                /* 0x005476 swap d4 */
    g->d[5] = (uint32_t)(int32_t)(int16_t)(uint16_t)g->d[5];  /* 0x005478 ext.l d5 */
    g->d[4] = (uint32_t)(int32_t)(int16_t)(uint16_t)g->d[4];  /* 0x00547A ext.l d4 */
    g->d[5] = set_word(g->d[5], (uint16_t)(uint8_t)~(uint8_t)g->d[5]); /* 0x00547C not.b */
    g->d[4] = set_word(g->d[4], (uint16_t)(uint8_t)~(uint8_t)g->d[4]); /* 0x00547E not.b */
    g->d[5] = set_word(g->d[5], (uint16_t)((uint16_t)g->d[5] + 1u)); /* 0x005480 */
    g->d[4] = set_word(g->d[4], (uint16_t)((uint16_t)g->d[4] + 1u)); /* 0x005482 */
    g->d[3] = set_word(g->d[3], 0x8000u);                     /* 0x005484 */
    g->d[2] = set_word(g->d[2], 0x8000u);                     /* 0x005488 */
    g->d[3] = swap32(g->d[3]);                                /* 0x00548C */
    g->d[2] = swap32(g->d[2]);                                /* 0x00548E */
    g->d[3] = set_word(g->d[3], rd16(m, g->a[4])); g->a[4] += 2u; /* 0x005490 */
    g->d[2] = set_word(g->d[2], rd16(m, g->a[4])); g->a[4] += 2u; /* 0x005492 */
    g->d[1] = set_word(g->d[1], rd16(m, g->a[4])); g->a[4] += 2u; /* 0x005494 */
    g->d[1] = ror32(g->d[1], 8);                              /* 0x005496 */
    g->d[1] = set_word(g->d[1], rd16(m, g->a[4])); g->a[4] += 2u; /* 0x005498 */
    if ((uint16_t)g->d[1] != 0u) {                            /* 0x00549A bne.w 0x5514 */
        blk_5514(m, g);
        return;
    }
    g->d[1] = ror32(g->d[1], 1);                              /* 0x00549E */
    g->d[1] = set_word(g->d[1], rd16(m, g->a[4])); g->a[4] += 2u; /* 0x0054A0 */
    if ((uint16_t)g->d[1] != 0u) {                            /* 0x0054A2 bne.w 0x5594 */
        blk_5594(m, g);
        return;
    }
    g->d[1] = rol32(g->d[1], 1);                              /* 0x0054A6 */
    g->d[1] = rol32(g->d[1], 8);                              /* 0x0054A8 */
    g->d[1] = set_word(g->d[1], (uint16_t)((uint16_t)g->d[1] & 0x03FFu)); /* 0x0054AA */
    g->sp -= 2u; wr16(m, g->sp, (uint16_t)g->d[7]);           /* 0x0054AE */
    g->d[7] = swap32(g->d[7]);                                /* 0x0054B0 */
    g->d[3] = set_word(g->d[3], (uint16_t)((uint16_t)g->d[3] & 0x0FFFu)); /* 0x0054B2 */
    g->d[2] = set_word(g->d[2], (uint16_t)((uint16_t)g->d[2] & 0x0FFFu)); /* 0x0054B6 */
    g->d[5] = ror32(g->d[5], 4);                              /* 0x0054BA */
    g->d[4] = ror32(g->d[4], 4);                              /* 0x0054BC */
    g->d[5] = swap32(g->d[5]);                                /* 0x0054BE */
    g->d[4] = swap32(g->d[4]);                                /* 0x0054C0 */
    g->a[1] = g->d[5];                                        /* 0x0054C2 */
    g->a[2] = g->d[2];                                        /* 0x0054C4 */
    for (;;) {
        g->d[6] = g->a[2];                                    /* 0x0054C6 */
        g->d[2] = g->a[2];                                    /* 0x0054C8 */
        g->d[6] = swap32(g->d[6]);                            /* 0x0054CA */
        g->d[5] = set_word(g->d[5], (uint16_t)g->d[7]);       /* 0x0054CC */
        for (;;) {
            g->d[0] = rd32(m, g->a[0]); g->a[0] += 4u;        /* 0x0054CE */
            if (g->d[0] != 0u)                                /* 0x0054D0 beq */
                desc_a3(m, g, g->d[0], g->a[3], g->d[3], g->d[2], g->d[1]);
            g->d[0] = swap32(g->d[4]);                        /* 0x0054E2/0x0054E4 */
            w = (uint32_t)(uint16_t)g->d[6] + (uint32_t)(uint16_t)g->d[4];
            g->d[6] = set_word(g->d[6], (uint16_t)w);         /* 0x0054E6 add.w d4,d6 */
            if (w > 0xFFFFu)                                  /* 0x0054E8 bcc */
                g->d[0] = set_word(g->d[0], (uint16_t)((uint16_t)g->d[0] + 1u));
            g->d[2] = set_word(g->d[2], (uint16_t)((uint16_t)g->d[2] + (uint16_t)g->d[0]));
            g->d[2] = set_word(g->d[2], (uint16_t)((uint16_t)g->d[2] & 0x0FFFu));
            g->d[5] = set_word(g->d[5], (uint16_t)((uint16_t)g->d[5] - 1u)); /* 0x0054F4 */
            if ((uint16_t)g->d[5] == 0xFFFFu)
                break;
        }
        g->d[0] = swap32(g->a[1]);                            /* 0x0054F8/0x0054FA */
        g->d[3] = swap32(g->d[3]);                            /* 0x0054FC */
        w = (uint32_t)(uint16_t)g->d[3] + (uint32_t)(uint16_t)g->a[1];
        g->d[3] = set_word(g->d[3], (uint16_t)w);             /* 0x0054FE add.w a1,d3 */
        if (w > 0xFFFFu)                                      /* 0x005500 bcc */
            g->d[0] = set_word(g->d[0], (uint16_t)((uint16_t)g->d[0] + 1u));
        g->d[3] = swap32(g->d[3]);                            /* 0x005504 */
        g->d[3] = set_word(g->d[3], (uint16_t)((uint16_t)g->d[3] + (uint16_t)g->d[0]));
        g->d[3] = set_word(g->d[3], (uint16_t)((uint16_t)g->d[3] & 0x0FFFu));
        w = (uint16_t)(rd16(m, g->sp) - 1u);                  /* 0x00550C */
        wr16(m, g->sp, (uint16_t)w);
        if ((w & 0x8000u) != 0u)                              /* 0x00550E bpl 0x54C6 */
            break;
    }
    g->sp += 2u;                                              /* 0x005510 */
    /* 0x005512 rts */
}

int Ea_005282(const f3mem_t *m, f3regs_t *r)
{
    ea_ctx g;
    int i;
    uint32_t cnt;
    uint32_t a5;

    for (i = 0; i < 8; i++)
        g.d[i] = r->d[i];
    for (i = 0; i < 7; i++)
        g.a[i] = r->a[i];
    g.sp = r->a[7];
    a5 = g.a[5];

    /* 0x005282: count the pass just emitted by queue 6; while the word on the
     * stack stays non-negative the 0x5272 loop emits the next record. */
    for (;;) {
        cnt = (uint16_t)(rd16(m, g.sp) - 1u);                 /* 0x005282 subq.w #1,(a7) */
        wr16(m, g.sp, (uint16_t)cnt);
        if ((cnt & 0x8000u) != 0u)                            /* 0x005284 bpl 0x5272 */
            break;
        g.sp -= 4u;                                           /* 0x005272 pea.l 0x005282 */
        wr32(m, g.sp, 0x005282u);
        g.a[0] = rd32(m, g.a[4]); g.a[4] += 4u;               /* 0x00529E movea.l (a4)+,a0 */
        g.d[7] = rd32(m, g.a[0]); g.a[0] += 4u;               /* 0x0052A0 move.l (a0)+,d7 */
        if (g.d[7] == 0u)                                     /* 0x0052A2 beq.w 0x52E2 */
            em_52e2(m, &g);
        else                                                  /* 0x0052A6 bra.w 0x531A */
            em_531a(m, &g);
        g.sp += 4u;                                           /* the emitter's rts pops the label */
    }
    g.sp += 2u;                                               /* 0x005286 addq.w #2,a7 */

    /* 0x005288: queue 7, cursor at A5+0x1D04, count 0x20 - A5[0x1CF2]. */
    g.d[7] = set_word(g.d[7], 0x0020u);                       /* 0x005288 move.w #$20,d7 */
    g.d[7] = set_word(g.d[7], (uint16_t)((uint16_t)g.d[7] - rd16(m, a5 + 0x1CF2u)));
    if ((uint16_t)g.d[7] != 0u) {                             /* 0x005290 beq.b 0x52B0 */
        g.d[7] = set_word(g.d[7], (uint16_t)((uint16_t)g.d[7] - 1u)); /* 0x005292 */
        g.a[4] = rd32(m, a5 + 0x1D04u);                       /* 0x005294 */
        g.sp -= 2u; wr16(m, g.sp, (uint16_t)g.d[7]);          /* 0x005298 move.w d7,-(a7) */
        for (;;) {
            g.sp -= 4u; wr32(m, g.sp, 0x0052AAu);             /* 0x00529A pea.l 0x0052AA */
            g.a[0] = rd32(m, g.a[4]); g.a[4] += 4u;           /* 0x00529E */
            g.d[7] = rd32(m, g.a[0]); g.a[0] += 4u;           /* 0x0052A0 */
            if (g.d[7] == 0u)
                em_52e2(m, &g);
            else
                em_531a(m, &g);
            g.sp += 4u;                                       /* the emitter's rts */
            cnt = (uint16_t)(rd16(m, g.sp) - 1u);             /* 0x0052AA subq.w #1,(a7) */
            wr16(m, g.sp, (uint16_t)cnt);
            if ((cnt & 0x8000u) != 0u)                        /* 0x0052AC bpl 0x529A */
                break;
        }
        g.sp += 2u;                                           /* 0x0052AE addq.w #2,a7 */
    }

    /* 0x0052B0: queue 8, cursor at A5+0x1D00, count 0x20 - A5[0x1CF0]. */
    g.d[7] = set_word(g.d[7], 0x0020u);                       /* 0x0052B0 move.w #$20,d7 */
    g.d[7] = set_word(g.d[7], (uint16_t)((uint16_t)g.d[7] - rd16(m, a5 + 0x1CF0u)));
    if ((uint16_t)g.d[7] != 0u) {                             /* 0x0052B8 beq.b 0x52D8 */
        g.d[7] = set_word(g.d[7], (uint16_t)((uint16_t)g.d[7] - 1u)); /* 0x0052BA */
        g.a[4] = rd32(m, a5 + 0x1D00u);                       /* 0x0052BC */
        g.sp -= 2u; wr16(m, g.sp, (uint16_t)g.d[7]);          /* 0x0052C0 */
        for (;;) {
            g.sp -= 4u; wr32(m, g.sp, 0x0052D2u);             /* 0x0052C2 pea.l 0x0052D2 */
            g.a[0] = rd32(m, g.a[4]); g.a[4] += 4u;           /* 0x0052C6 */
            g.d[7] = rd32(m, g.a[0]); g.a[0] += 4u;           /* 0x0052C8 */
            if (g.d[7] == 0u)
                em_52e2(m, &g);
            else
                em_531a(m, &g);
            g.sp += 4u;
            cnt = (uint16_t)(rd16(m, g.sp) - 1u);             /* 0x0052D2 */
            wr16(m, g.sp, (uint16_t)cnt);
            if ((cnt & 0x8000u) != 0u)                        /* 0x0052D4 bpl 0x52C2 */
                break;
        }
        g.sp += 2u;                                           /* 0x0052D6 addq.w #2,a7 */
    }

    /* 0x0052D8: store the sprite cursor and restore D0-D7/A0-A4/A6. */
    wr32(m, a5 + 0x1CE2u, g.a[6]);                            /* 0x0052D8 move.l a6,$1ce2(a5) */
    for (i = 0; i < 8; i++) {                                 /* 0x0052DC movem.l (a7)+,d0-d7 */
        g.d[i] = rd32(m, g.sp);
        g.sp += 4u;
    }
    for (i = 0; i < 5; i++) {                                 /* ... a0-a4 */
        g.a[i] = rd32(m, g.sp);
        g.sp += 4u;
    }
    g.a[6] = rd32(m, g.sp);                                   /* ... a6 */
    g.sp += 4u;
    g.sp += 4u;                                               /* 0x0052E0 rts */

    for (i = 0; i < 8; i++)
        r->d[i] = g.d[i];
    for (i = 0; i < 7; i++)
        r->a[i] = g.a[i];
    r->a[7] = g.sp;
    return 0;
}
