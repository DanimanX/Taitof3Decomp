/* ROM 0x00525A: pass counter of queue 4 in the sprite-list flush begun at
 * 0x005190. The word at (A7) counts the queue's remaining records; each pass
 * takes the next record through the A4 cursor, reads its first long (row
 * count) and expands it into 16-byte sprite descriptors at A6 -- the 0x52E2
 * single-sprite path when the count is zero, the 0x531A block / tile-bank
 * grids otherwise. When the counter goes negative the flush continues with
 * queues 5..7, stores A6 to A5+0x1CE2 and restores D0-D7/A0-A4/A6 (0x0052D8).
 *
 * The label sits inside that loop, so this translation reproduces the whole
 * remainder (0x524A..0x568C), including the A7 pass words it keeps. */
#include "ea_auto.h"

/* The register file the flush runs on. A5 is the fixed F3 base and the
 * routine never writes it, so it stays in the caller's register. */
typedef struct {
    uint32_t d0, d1, d2, d3, d4, d5, d6, d7;
    uint32_t a0, a1, a2, a3, a4, a6;
    uint32_t sp;
} ea_st;

static uint32_t swap32(uint32_t v)
{
    return (v << 16) | (v >> 16);
}

static uint32_t ror32(uint32_t v, unsigned n)
{
    return (v >> n) | (v << (32u - n));
}

static uint32_t rol32(uint32_t v, unsigned n)
{
    return (v << n) | (v >> (32u - n));
}

static void st_push_w(const f3mem_t *m, ea_st *s, uint16_t w)
{
    s->sp -= 2u;
    wr16(m, s->sp, w);
}

static void st_push_l(const f3mem_t *m, ea_st *s, uint32_t v)
{
    s->sp -= 4u;
    wr32(m, s->sp, v);
}

/* 0x5352/0x53A4/0x53EA/0x543A/0x54D2/0x5552/0x55CA/0x564C: one descriptor --
 * d0.w, w1, w2, w3, swap(d0).w ^ xorw and three words of padding (16 bytes). */
static void put_sprite(const f3mem_t *m, ea_st *s, uint32_t d0, uint16_t w1,
                       uint16_t w2, uint16_t w3, uint16_t xorw)
{
    wr16(m, s->a6, (uint16_t)d0);
    s->a6 += 2u;
    wr16(m, s->a6, w1);
    s->a6 += 2u;
    wr16(m, s->a6, w2);
    s->a6 += 2u;
    wr16(m, s->a6, w3);
    s->a6 += 2u;
    wr16(m, s->a6, (uint16_t)((uint16_t)swap32(d0) ^ xorw));
    s->a6 += 2u;
    s->a6 += 6u;                                  /* 0x5360 addq.w #$6,a6 */
}

/* 0x52E2: row count 0 -- the record is one sprite: the long at (A0) (A0 is
 * not advanced) plus a long and five words at (A4). */
static void em_52e2(const f3mem_t *m, ea_st *s)
{
    s->d1 = rd32(m, s->a0);                       /* 0x52E2 move.l (a0),d1 */
    wr16(m, s->a6, (uint16_t)s->d1);              /* 0x52E4 */
    s->a6 += 2u;

    s->d0 = rd32(m, s->a4);                       /* 0x52E6 move.l (a4)+,d0 */
    s->a4 += 4u;
    s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 << 8)); /* 0x52E8 */
    s->d0 >>= 8;                                  /* 0x52EA lsr.l #8,d0 */
    wr16(m, s->a6, (uint16_t)s->d0);              /* 0x52EC */
    s->a6 += 2u;

    s->d0 = set_word(s->d0, rd16(m, s->a4));      /* 0x52EE move.w (a4)+,d0 */
    s->a4 += 2u;
    s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 & 0x0FFFu)); /* 0x52F0 */
    wr16(m, s->a6, (uint16_t)s->d0);              /* 0x52F4 */
    s->a6 += 2u;

    s->d0 = set_word(s->d0, rd16(m, s->a4));      /* 0x52F6 */
    s->a4 += 2u;
    s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 & 0x0FFFu)); /* 0x52F8 */
    wr16(m, s->a6, (uint16_t)s->d0);              /* 0x52FC */
    s->a6 += 2u;

    s->d0 = set_word(s->d0, rd16(m, s->a4));      /* 0x52FE */
    s->a4 += 2u;
    s->d0 = ror32(s->d0, 8);                      /* 0x5300 ror.l #8,d0 */
    s->d0 = set_word(s->d0, rd16(m, s->a4));      /* 0x5302 */
    s->a4 += 2u;
    s->d0 = ror32(s->d0, 1);                      /* 0x5304 ror.l #1,d0 */
    s->d0 = set_word(s->d0, rd16(m, s->a4));      /* 0x5306 */
    s->a4 += 2u;
    s->d0 = rol32(s->d0, 1);                      /* 0x5308 rol.l #1,d0 */
    s->d0 = rol32(s->d0, 8);                      /* 0x530A rol.l #8,d0 */
    s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 & 0x03FFu)); /* 0x530C */
    s->d1 = swap32(s->d1);                        /* 0x5310 swap d1 */
    s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 ^ (uint16_t)s->d1));
    wr16(m, s->a6, (uint16_t)s->d0);              /* 0x5314 */
    s->a6 += 2u;
    s->a6 += 6u;                                  /* 0x5316 */
}

/* 0x5348/0x539A/0x53E0/0x5430: rows = D7.w, columns = D6.w. D5 is the row
 * coordinate (swapped into its low word while a row is emitted), D2 the
 * column coordinate, D4 the step ($10). A zero long in the record uses up a
 * column slot without emitting a descriptor. */
static void grid_emit(const f3mem_t *m, ea_st *s, int col_add, int row_add)
{
    for (;;) {
        uint16_t n = (uint16_t)s->d6;             /* 0x5348 move.w d6,d1 */
        s->d2 = set_word(s->d2, (uint16_t)s->d5); /* 0x534A move.w d5,d2 */
        s->d5 = swap32(s->d5);                    /* 0x534C swap d5 */
        for (;;) {
            s->d0 = rd32(m, s->a0);               /* 0x534E move.l (a0)+,d0 */
            s->a0 += 4u;
            if (s->d0 != 0u)
                put_sprite(m, s, s->d0, 0u, (uint16_t)s->d5,
                           (uint16_t)s->d2, (uint16_t)s->d3);
            if (col_add)                          /* 0x5362 add.w d4,d2 */
                s->d2 = set_word(s->d2, (uint16_t)((uint16_t)s->d2 + (uint16_t)s->d4));
            else                                  /* 0x53FA sub.w d4,d2 */
                s->d2 = set_word(s->d2, (uint16_t)((uint16_t)s->d2 - (uint16_t)s->d4));
            s->d2 = set_word(s->d2, (uint16_t)((uint16_t)s->d2 & 0x0FFFu));
            if (n-- == 0u)                        /* 0x5368 dbra d1 */
                break;
        }
        s->d1 = set_word(s->d1, n);
        if (row_add)                              /* 0x536C add.w d4,d5 */
            s->d5 = set_word(s->d5, (uint16_t)((uint16_t)s->d5 + (uint16_t)s->d4));
        else                                      /* 0x53BE/0x5404/0x5454 sub */
            s->d5 = set_word(s->d5, (uint16_t)((uint16_t)s->d5 - (uint16_t)s->d4));
        s->d5 = set_word(s->d5, (uint16_t)((uint16_t)s->d5 & 0x0FFFu));
        s->d5 = swap32(s->d5);                    /* 0x5372 swap d5 */
        s->d7 = set_word(s->d7, (uint16_t)((uint16_t)s->d7 - 1u));
        if ((uint16_t)s->d7 == 0xFFFFu)           /* 0x5374 dbra d7 */
            break;
    }
}

/* 0x54BA/0x553A/0x55B2/0x5634: the shared prologue of the tile-bank passes --
 * the fixed point step registers become plain words in A1 (row) and D4
 * (column) and the pass starts from the D2 cursor. */
static void tile_setup(ea_st *s)
{
    s->d5 = ror32(s->d5, 4);                      /* 0x54BA ror.l #4,d5 */
    s->d4 = ror32(s->d4, 4);                      /* 0x54BC ror.l #4,d4 */
    s->d5 = swap32(s->d5);                        /* 0x54BE */
    s->d4 = swap32(s->d4);                        /* 0x54C0 */
    s->a1 = s->d5;                                /* 0x54C2 movea.l d5,a1 */
    s->a2 = s->d2;                                /* 0x54C4 movea.l d2,a2 */
}

/* 0x54C6/0x5546/0x55BE/0x5640: one pass of the tile-bank grid. D5 counts the
 * row's cells (word at (A7)), D6 carries the column fraction and D2 the column
 * coordinate; at the end of a pass D3 steps by A1, the row step. */
static void tile_pass(const f3mem_t *m, ea_st *s, int col_add, int row_add)
{
    uint32_t t;

    for (;;) {
        s->d6 = swap32(s->a2);                    /* 0x54C6/0x54C8/0x54CA */
        s->d2 = s->a2;
        s->d5 = set_word(s->d5, (uint16_t)s->d7); /* 0x54CC move.w d7,d5 */
        for (;;) {
            s->d0 = rd32(m, s->a0);               /* 0x54CE move.l (a0)+,d0 */
            s->a0 += 4u;
            if (s->d0 != 0u)
                put_sprite(m, s, s->d0, (uint16_t)s->a3, (uint16_t)s->d3,
                           (uint16_t)s->d2, (uint16_t)s->d1);

            s->d0 = swap32(s->d4);                /* 0x54E2/0x54E4 */
            if (col_add) {                        /* 0x54E6 add.w d4,d6 */
                t = (uint32_t)(uint16_t)s->d6 + (uint32_t)(uint16_t)s->d4;
                s->d6 = set_word(s->d6, (uint16_t)t);
                if (t > 0xFFFFu)                  /* 0x54E8 bcc */
                    s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 + 1u));
                s->d2 = set_word(s->d2, (uint16_t)((uint16_t)s->d2 + (uint16_t)s->d0));
            } else {                              /* 0x55DE sub.w d4,d6 */
                t = (uint32_t)(uint16_t)s->d6 - (uint32_t)(uint16_t)s->d4;
                s->d6 = set_word(s->d6, (uint16_t)t);
                if (t > 0xFFFFu)
                    s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 + 1u));
                s->d2 = set_word(s->d2, (uint16_t)((uint16_t)s->d2 - (uint16_t)s->d0));
            }
            s->d2 = set_word(s->d2, (uint16_t)((uint16_t)s->d2 & 0x0FFFu));
            s->d5 = set_word(s->d5, (uint16_t)((uint16_t)s->d5 - 1u));
            if ((uint16_t)s->d5 == 0xFFFFu)       /* 0x54F4 dbra d5 */
                break;
        }

        s->d0 = swap32(s->a1);                    /* 0x54F8/0x54FA */
        s->d3 = swap32(s->d3);                    /* 0x54FC swap d3 */
        if (row_add) {                            /* 0x54FE add.w a1,d3 */
            t = (uint32_t)(uint16_t)s->d3 + (uint32_t)(uint16_t)s->a1;
            s->d3 = set_word(s->d3, (uint16_t)t);
            if (t > 0xFFFFu)
                s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 + 1u));
            s->d3 = swap32(s->d3);                /* 0x5504 */
            s->d3 = set_word(s->d3, (uint16_t)((uint16_t)s->d3 + (uint16_t)s->d0));
        } else {                                  /* 0x557E/0x5678 sub.w a1,d3 */
            t = (uint32_t)(uint16_t)s->d3 - (uint32_t)(uint16_t)s->a1;
            s->d3 = set_word(s->d3, (uint16_t)t);
            if (t > 0xFFFFu)
                s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 + 1u));
            s->d3 = swap32(s->d3);                /* 0x5584 */
            s->d3 = set_word(s->d3, (uint16_t)((uint16_t)s->d3 - (uint16_t)s->d0));
        }
        s->d3 = set_word(s->d3, (uint16_t)((uint16_t)s->d3 & 0x0FFFu));

        {                                         /* 0x550C subq.w #1,(a7) */
            uint16_t c = (uint16_t)(rd16(m, s->sp) - 1u);
            wr16(m, s->sp, c);
            if (c & 0x8000u)
                break;
        }
    }
    s->sp += 2u;                                  /* 0x5510 addq.w #2,a7 */
}

/* 0x54AE: no extra offset, then down / right. */
static void tile_a(const f3mem_t *m, ea_st *s)
{
    st_push_w(m, s, (uint16_t)s->d7);             /* 0x54AE move.w d7,-(a7) */
    s->d7 = swap32(s->d7);                        /* 0x54B0 swap d7 */
    s->d3 = set_word(s->d3, (uint16_t)((uint16_t)s->d3 & 0x0FFFu));
    s->d2 = set_word(s->d2, (uint16_t)((uint16_t)s->d2 & 0x0FFFu));
    tile_setup(s);
    tile_pass(m, s, 1, 1);
}

/* 0x5514: one offset row, then down / left. */
static void tile_b(const f3mem_t *m, ea_st *s)
{
    uint32_t p;

    s->d1 = rol32(s->d1, 1);                      /* 0x551C */
    s->d1 = rol32(s->d1, 8);                      /* 0x551E */
    s->d1 = set_word(s->d1, (uint16_t)((uint16_t)s->d1 & 0x03FFu));
    st_push_w(m, s, (uint16_t)s->d7);             /* 0x5524 */
    p = (uint32_t)(uint16_t)s->d7 * (uint32_t)(uint16_t)s->d5; /* 0x552A mulu.w */
    s->d7 = swap32(s->d7);                        /* 0x5528 swap d7 */
    p = (uint16_t)((uint16_t)p + 8u);             /* 0x552C addq.w #8,d0 */
    p = (uint16_t)(p >> 4);                       /* 0x552E lsr.w #4,d0 */
    s->d3 = set_word(s->d3, (uint16_t)((uint16_t)s->d3 + (uint16_t)p));
    s->d3 = set_word(s->d3, (uint16_t)((uint16_t)s->d3 & 0x0FFFu));
    s->d2 = set_word(s->d2, (uint16_t)((uint16_t)s->d2 & 0x0FFFu));
    tile_setup(s);
    tile_pass(m, s, 1, 0);
}

/* 0x5594: one offset column, then down / right. */
static void tile_c(const f3mem_t *m, ea_st *s)
{
    uint32_t p;

    s->d1 = rol32(s->d1, 1);                      /* 0x5594 */
    s->d1 = rol32(s->d1, 8);                      /* 0x5596 */
    s->d1 = set_word(s->d1, (uint16_t)((uint16_t)s->d1 & 0x03FFu));
    st_push_w(m, s, (uint16_t)s->d7);             /* 0x559C */
    s->d7 = swap32(s->d7);                        /* 0x559E */
    p = (uint32_t)(uint16_t)s->d7 * (uint32_t)(uint16_t)s->d4; /* 0x55A2 mulu.w */
    p = (uint16_t)((uint16_t)p + 8u);
    p = (uint16_t)(p >> 4);
    s->d2 = set_word(s->d2, (uint16_t)((uint16_t)s->d2 + (uint16_t)p));
    s->d3 = set_word(s->d3, (uint16_t)((uint16_t)s->d3 & 0x0FFFu));
    s->d2 = set_word(s->d2, (uint16_t)((uint16_t)s->d2 & 0x0FFFu));
    tile_setup(s);
    tile_pass(m, s, 0, 1);
}

/* 0x560C: an offset row and column, then up / left. */
static void tile_d(const f3mem_t *m, ea_st *s)
{
    uint32_t p;

    s->d1 = rol32(s->d1, 1);                      /* 0x560C */
    s->d1 = rol32(s->d1, 8);                      /* 0x560E */
    s->d1 = set_word(s->d1, (uint16_t)((uint16_t)s->d1 & 0x03FFu));
    st_push_w(m, s, (uint16_t)s->d7);             /* 0x5614 */
    p = (uint32_t)(uint16_t)s->d7 * (uint32_t)(uint16_t)s->d5; /* 0x5618 mulu.w */
    p = (uint16_t)((uint16_t)p + 8u);
    p = (uint16_t)(p >> 4);
    s->d3 = set_word(s->d3, (uint16_t)((uint16_t)s->d3 + (uint16_t)p));
    s->d7 = swap32(s->d7);                        /* 0x5620 swap d7 */
    p = (uint32_t)(uint16_t)s->d7 * (uint32_t)(uint16_t)s->d4; /* 0x5624 mulu.w */
    p = (uint16_t)((uint16_t)p + 8u);
    p = (uint16_t)(p >> 4);
    s->d2 = set_word(s->d2, (uint16_t)((uint16_t)s->d2 + (uint16_t)p));
    s->d3 = set_word(s->d3, (uint16_t)((uint16_t)s->d3 & 0x0FFFu));
    s->d2 = set_word(s->d2, (uint16_t)((uint16_t)s->d2 & 0x0FFFu));
    tile_setup(s);
    tile_pass(m, s, 0, 0);
}

/* 0x5462: D6 != 0 -- tile-bank block. A3 is the bank word, D5/D4 the fixed
 * point step registers; the record's three words pick the pass variant. */
static void em_5462(const f3mem_t *m, ea_st *s)
{
    s->d5 = s->d6;                                /* 0x5462 move.l d6,d5 */
    s->d6 = set_word(s->d6, (uint16_t)((uint16_t)s->d6 << 8)); /* 0x5464 */
    s->d6 >>= 8;                                  /* 0x5466 lsr.l #8,d6 */
    s->d6 = set_word(s->d6, (uint16_t)((uint16_t)s->d6 & 0xFFF0u)); /* 0x5468 */
    s->a3 = (uint32_t)(int32_t)(int16_t)(uint16_t)s->d6; /* 0x546C movea.w */
    s->d5 &= 0x00FF00FFu;                         /* 0x546E andi.l */
    s->d4 = swap32(s->d5);                        /* 0x5474/0x5476 */
    s->d5 = (uint32_t)(int32_t)(int16_t)(uint16_t)s->d5; /* 0x5478 ext.l d5 */
    s->d4 = (uint32_t)(int32_t)(int16_t)(uint16_t)s->d4; /* 0x547A ext.l d4 */
    s->d5 = set_word(s->d5, (uint16_t)(uint8_t)~((uint8_t)s->d5)); /* 0x547C */
    s->d4 = set_word(s->d4, (uint16_t)(uint8_t)~((uint8_t)s->d4)); /* 0x547E */
    s->d5 = set_word(s->d5, (uint16_t)((uint16_t)s->d5 + 1u)); /* 0x5480 */
    s->d4 = set_word(s->d4, (uint16_t)((uint16_t)s->d4 + 1u)); /* 0x5482 */

    s->d3 = set_word(s->d3, 0x8000u);             /* 0x5484 */
    s->d2 = set_word(s->d2, 0x8000u);             /* 0x5488 */
    s->d3 = swap32(s->d3);                        /* 0x548C */
    s->d2 = swap32(s->d2);                        /* 0x548E */
    s->d3 = set_word(s->d3, rd16(m, s->a4));      /* 0x5490 move.w (a4)+,d3 */
    s->a4 += 2u;
    s->d2 = set_word(s->d2, rd16(m, s->a4));      /* 0x5492 */
    s->a4 += 2u;
    s->d1 = set_word(s->d1, rd16(m, s->a4));      /* 0x5494 */
    s->a4 += 2u;
    s->d1 = ror32(s->d1, 8);                      /* 0x5496 */
    s->d1 = set_word(s->d1, rd16(m, s->a4));      /* 0x5498 */
    s->a4 += 2u;
    if ((uint16_t)s->d1 != 0u) {                  /* 0x549A bne.w 0x5514 */
        s->d1 = ror32(s->d1, 1);                  /* 0x5514 ror.l #1,d1 */
        s->d1 = set_word(s->d1, rd16(m, s->a4));  /* 0x5516 */
        s->a4 += 2u;
        if ((uint16_t)s->d1 != 0u)                /* 0x5518 bne.w 0x560C */
            tile_d(m, s);
        else
            tile_b(m, s);
        return;
    }
    s->d1 = ror32(s->d1, 1);                      /* 0x549E ror.l #1,d1 */
    s->d1 = set_word(s->d1, rd16(m, s->a4));      /* 0x54A0 */
    s->a4 += 2u;
    if ((uint16_t)s->d1 != 0u) {                  /* 0x54A2 bne.w 0x5594 */
        tile_c(m, s);
        return;
    }
    s->d1 = rol32(s->d1, 1);                      /* 0x54A6 rol.l #1,d1 */
    s->d1 = rol32(s->d1, 8);                      /* 0x54A8 rol.l #8,d1 */
    s->d1 = set_word(s->d1, (uint16_t)((uint16_t)s->d1 & 0x03FFu));
    tile_a(m, s);
}

/* 0x531A: a record whose first long (row count) is not zero. */
static void em_531a(const f3mem_t *m, ea_st *s)
{
    s->d6 = rd32(m, s->a4);                       /* 0x531A move.l (a4)+,d6 */
    s->a4 += 4u;
    if (s->d6 != 0u) {                            /* 0x531C bne.w 0x5462 */
        em_5462(m, s);
        return;
    }

    s->d6 = swap32(s->d7);                        /* 0x5320/0x5322 swap d6 */
    s->d5 = rd32(m, s->a4);                       /* 0x5324 move.l (a4)+,d5 */
    s->a4 += 4u;
    s->d4 = 0x10u;                                /* 0x5326 moveq #$10,d4 */
    s->d3 = set_word(s->d3, rd16(m, s->a4));      /* 0x5328 move.w (a4)+,d3 */
    s->a4 += 2u;
    s->d3 = ror32(s->d3, 8);                      /* 0x532A ror.l #8,d3 */
    s->d3 = set_word(s->d3, rd16(m, s->a4));      /* 0x532C */
    s->a4 += 2u;
    if ((uint16_t)s->d3 != 0u) {                  /* 0x532E bne.w 0x537A */
        s->d3 = ror32(s->d3, 1);                  /* 0x537A ror.l #1,d3 */
        s->d3 = set_word(s->d3, rd16(m, s->a4));  /* 0x537C */
        s->a4 += 2u;
        if ((uint16_t)s->d3 != 0u) {              /* 0x537E bne.w 0x5412 */
            s->d3 = rol32(s->d3, 1);              /* 0x5412 rol.l #1,d3 */
            s->d3 = rol32(s->d3, 8);              /* 0x5414 rol.l #8,d3 */
            s->d3 = set_word(s->d3, (uint16_t)((uint16_t)s->d3 & 0x03FFu));
            s->d0 = set_word(s->d0, (uint16_t)s->d7);              /* 0x541A */
            s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 << 4));
            s->d5 = swap32(s->d5);                /* 0x541E swap d5 */
            s->d5 = set_word(s->d5, (uint16_t)((uint16_t)s->d5 + (uint16_t)s->d0));
            s->d0 = set_word(s->d0, (uint16_t)s->d6);              /* 0x5422 */
            s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 << 4));
            s->d5 = swap32(s->d5);                /* 0x5426 swap d5 */
            s->d5 = set_word(s->d5, (uint16_t)((uint16_t)s->d5 + (uint16_t)s->d0));
            s->d5 &= 0x0FFF0FFFu;                 /* 0x542A andi.l */
            grid_emit(m, s, 0, 0);                /* 0x5430 */
            return;
        }
        s->d3 = rol32(s->d3, 1);                  /* 0x5382 rol.l #1,d3 */
        s->d3 = rol32(s->d3, 8);                  /* 0x5384 rol.l #8,d3 */
        s->d3 = set_word(s->d3, (uint16_t)((uint16_t)s->d3 & 0x03FFu));
        s->d0 = set_word(s->d0, (uint16_t)s->d7);              /* 0x538A */
        s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 << 4));
        s->d5 = swap32(s->d5);                    /* 0x538E swap d5 */
        s->d5 = set_word(s->d5, (uint16_t)((uint16_t)s->d5 + (uint16_t)s->d0));
        s->d5 = swap32(s->d5);                    /* 0x5392 swap d5 */
        s->d5 &= 0x0FFF0FFFu;                     /* 0x5394 andi.l */
        grid_emit(m, s, 1, 0);                    /* 0x539A */
        return;
    }

    s->d3 = ror32(s->d3, 1);                      /* 0x5332 ror.l #1,d3 */
    s->d3 = set_word(s->d3, rd16(m, s->a4));      /* 0x5334 */
    s->a4 += 2u;
    if ((uint16_t)s->d3 != 0u) {                  /* 0x5336 bne.w 0x53CC */
        s->d3 = rol32(s->d3, 1);                  /* 0x53CC rol.l #1,d3 */
        s->d3 = rol32(s->d3, 8);                  /* 0x53CE rol.l #8,d3 */
        s->d3 = set_word(s->d3, (uint16_t)((uint16_t)s->d3 & 0x03FFu));
        s->d0 = set_word(s->d0, (uint16_t)s->d6);              /* 0x53D4 */
        s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 << 4));
        s->d5 = set_word(s->d5, (uint16_t)((uint16_t)s->d5 + (uint16_t)s->d0));
        s->d5 &= 0x0FFF0FFFu;                     /* 0x53DA andi.l */
        grid_emit(m, s, 0, 1);                    /* 0x53E0 */
        return;
    }

    s->d3 = rol32(s->d3, 1);                      /* 0x533A rol.l #1,d3 */
    s->d3 = rol32(s->d3, 8);                      /* 0x533C rol.l #8,d3 */
    s->d3 = set_word(s->d3, (uint16_t)((uint16_t)s->d3 & 0x03FFu));
    s->d5 &= 0x0FFF0FFFu;                         /* 0x5342 andi.l */
    grid_emit(m, s, 1, 1);                        /* 0x5348 */
}

/* 0x524A/0x5272/0x529A/0x52C2: one record loop of the flush. The pass word at
 * (A7) counts down; every pass pushes its return label, takes the next record
 * through the A4 cursor and emits it, then the emitter's rts comes back here. */
static void queue_pass(const f3mem_t *m, ea_st *s, uint32_t ret)
{
    for (;;) {
        st_push_l(m, s, ret);                     /* pea.l <label>(pc) */
        s->a0 = rd32(m, s->a4);                   /* 0x524E movea.l (a4)+,a0 */
        s->a4 += 4u;
        s->d7 = rd32(m, s->a0);                   /* 0x5250 move.l (a0)+,d7 */
        s->a0 += 4u;
        if (s->d7 == 0u)                          /* 0x5252 beq.w 0x52E2 */
            em_52e2(m, s);
        else
            em_531a(m, s);                        /* 0x5256 bra.w 0x531A */
        s->sp += 4u;                              /* the emitter's rts */
        {                                         /* 0x525A subq.w #1,(a7) */
            uint16_t c = (uint16_t)(rd16(m, s->sp) - 1u);
            wr16(m, s->sp, c);
            if (c & 0x8000u)                      /* bmi: this queue is done */
                break;
        }
    }
    s->sp += 2u;                                  /* 0x525E addq.w #2,a7 */
}

int Ea_00525A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    ea_st s;

    s.d0 = r->d[0]; s.d1 = r->d[1]; s.d2 = r->d[2]; s.d3 = r->d[3];
    s.d4 = r->d[4]; s.d5 = r->d[5]; s.d6 = r->d[6]; s.d7 = r->d[7];
    s.a0 = r->a[0]; s.a1 = r->a[1]; s.a2 = r->a[2]; s.a3 = r->a[3];
    s.a4 = r->a[4]; s.a6 = r->a[6]; s.sp = r->a[7];

    /* 0x525A: subq.w #1,(A7) ; bpl.b 0x524A -- queue 4's pass word is already
     * on the stack, so only its decrement is left before the loop. */
    {
        uint16_t c = (uint16_t)(rd16(m, s.sp) - 1u);
        wr16(m, s.sp, c);
        if (c & 0x8000u)
            s.sp += 2u;                           /* 0x525E addq.w #2,a7 */
        else
            queue_pass(m, &s, 0x00525Au);
    }

    /* 0x5260: queue 5 -- table A5+0x1D08, count $40 - A5+0x1CF4 */
    s.d7 = set_word(s.d7, (uint16_t)(0x40u - rd16(m, a5 + 0x1CF4u)));
    if ((uint16_t)s.d7 != 0u) {                   /* 0x5268 beq.b 0x5288 */
        s.d7 = set_word(s.d7, (uint16_t)((uint16_t)s.d7 - 1u));
        s.a4 = rd32(m, a5 + 0x1D08u);
        st_push_w(m, &s, (uint16_t)s.d7);
        queue_pass(m, &s, 0x005282u);
    }

    /* 0x5288: queue 6 -- table A5+0x1D04, count $20 - A5+0x1CF2 */
    s.d7 = set_word(s.d7, (uint16_t)(0x20u - rd16(m, a5 + 0x1CF2u)));
    if ((uint16_t)s.d7 != 0u) {                   /* 0x5290 beq.b 0x52B0 */
        s.d7 = set_word(s.d7, (uint16_t)((uint16_t)s.d7 - 1u));
        s.a4 = rd32(m, a5 + 0x1D04u);
        st_push_w(m, &s, (uint16_t)s.d7);
        queue_pass(m, &s, 0x0052AAu);
    }

    /* 0x52B0: queue 7 -- table A5+0x1D00, count $20 - A5+0x1CF0 */
    s.d7 = set_word(s.d7, (uint16_t)(0x20u - rd16(m, a5 + 0x1CF0u)));
    if ((uint16_t)s.d7 != 0u) {                   /* 0x52B8 beq.b 0x52D8 */
        s.d7 = set_word(s.d7, (uint16_t)((uint16_t)s.d7 - 1u));
        s.a4 = rd32(m, a5 + 0x1D00u);
        st_push_w(m, &s, (uint16_t)s.d7);
        queue_pass(m, &s, 0x0052D2u);
    }

    /* 0x52D8: store the stream cursor, then restore the caller's registers
     * (the save list of 0x5190: D0-D7/A0-A4/A6 -- A5 stays the F3 base). */
    wr32(m, a5 + 0x1CE2u, s.a6);
    s.d0 = rd32(m, s.sp + 0u);
    s.d1 = rd32(m, s.sp + 4u);
    s.d2 = rd32(m, s.sp + 8u);
    s.d3 = rd32(m, s.sp + 12u);
    s.d4 = rd32(m, s.sp + 16u);
    s.d5 = rd32(m, s.sp + 20u);
    s.d6 = rd32(m, s.sp + 24u);
    s.d7 = rd32(m, s.sp + 28u);
    s.a0 = rd32(m, s.sp + 32u);
    s.a1 = rd32(m, s.sp + 36u);
    s.a2 = rd32(m, s.sp + 40u);
    s.a3 = rd32(m, s.sp + 44u);
    s.a4 = rd32(m, s.sp + 48u);
    s.a6 = rd32(m, s.sp + 52u);
    s.sp += 56u;
    /* 0x52E0 is the rts of 0x5190; the capture's post state is taken there,
     * so the outer return address is not popped here. */

    r->d[0] = s.d0; r->d[1] = s.d1; r->d[2] = s.d2; r->d[3] = s.d3;
    r->d[4] = s.d4; r->d[5] = s.d5; r->d[6] = s.d6; r->d[7] = s.d7;
    r->a[0] = s.a0; r->a[1] = s.a1; r->a[2] = s.a2; r->a[3] = s.a3;
    r->a[4] = s.a4; r->a[6] = s.a6; r->a[7] = s.sp;
    return 0;
}
