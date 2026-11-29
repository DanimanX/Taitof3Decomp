/* ROM 0x005232: continuation point of queue 4 of the 8-queue sprite-list
 * flush at 0x005190.  The flush walks, per queue, a pointer list of records
 * (long[A5+0x1D1C..0x1D00]); each record is a row count followed by the tile
 * stream that 0x0052E2 (count == 0: one 8-word sprite) or 0x00531A (count != 0:
 * a block of 8-word sprites) converts into 68k sprite descriptors at A6.
 * Entering at 0x005232 means the counter word pushed by 0x005220 is on top of
 * the stack and the last record of that queue just returned through 0x005232:
 *
 *   005232  subq.w #1,(A7) ; bpl 0x5222   (next record of queue 4)
 *   005236  addq.w #2,A7
 *   005238  queues 5..8 (0x005238/0x005260/0x005288/0x0052B0) then
 *   0052D8  long[A5+0x1CE2] = A6 ; movem.l (A7)+,D0-D7/A0-A4/A6 ; rts
 *
 * Queue block p: D7 = capacity - w[A5+count] ; if 0 skip ; D7 -= 1 ;
 * A4 = long[A5+list] ; push D7 ; each iteration pushes the loop's own address,
 * loads A0 = (A4)+ and D7 = (A0)+ and tail-branches into an emitter, whose rts
 * comes back to that address, which decrements the pushed counter and loops
 * while it stays >= 0.  The working registers D0-D7/A0-A4/A6 carry over from
 * one record to the next, so every emitter continues where the previous one
 * stopped; only the epilogue's movem restores them. */
#include "ea_auto.h"

typedef struct {
    uint32_t d0, d1, d2, d3, d4, d5, d6, d7;
    uint32_t a0, a1, a2, a3, a4, a6, a7;
} st_t;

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

/* not.b Dn: invert the low byte, leave the rest of the word alone. */
static uint32_t not_b(uint32_t v)
{
    return (v & 0xFFFFFF00u) | (0xFFu ^ (v & 0xFFu));
}

static void em_52e2(const f3mem_t *m, st_t *s);
static void em_531a(const f3mem_t *m, st_t *s);
static void fam_5514(const f3mem_t *m, st_t *s);
static void fam_5594(const f3mem_t *m, st_t *s);
static void fam_560c(const f3mem_t *m, st_t *s);

/* 0x005352: one 68k sprite descriptor: D0.w, 0, D5.w, D2.w, swap(D0).w ^ D3.w,
 * then A6 += 6 (16 bytes per sprite). */
static void put_sprite(const f3mem_t *m, st_t *s)
{
    wr16(m, s->a6, (uint16_t)s->d0); s->a6 += 2u;    /* 0x005352 move.w d0,(a6)+ */
    wr16(m, s->a6, 0u);              s->a6 += 2u;    /* 0x005354 clr.w (a6)+ */
    wr16(m, s->a6, (uint16_t)s->d5); s->a6 += 2u;    /* 0x005356 */
    wr16(m, s->a6, (uint16_t)s->d2); s->a6 += 2u;    /* 0x005358 */
    s->d0 = swap32(s->d0);                           /* 0x00535A swap d0 */
    wr16(m, s->a6, (uint16_t)((uint16_t)s->d0 ^ (uint16_t)s->d3)); /* 0x00535C */
    s->a6 += 2u;                                     /* 0x00535E */
    s->a6 += 6u;                                     /* 0x005360 addq.w #6,a6 */
}

/* 0x0054D2: same descriptor but with the tile bank word A3.w in slot 2. */
static void put_tile(const f3mem_t *m, st_t *s)
{
    wr16(m, s->a6, (uint16_t)s->d0); s->a6 += 2u;    /* 0x0054D2 */
    wr16(m, s->a6, (uint16_t)s->a3); s->a6 += 2u;    /* 0x0054D4 move.w a3,(a6)+ */
    wr16(m, s->a6, (uint16_t)s->d3); s->a6 += 2u;    /* 0x0054D6 */
    wr16(m, s->a6, (uint16_t)s->d2); s->a6 += 2u;    /* 0x0054D8 */
    s->d0 = swap32(s->d0);                           /* 0x0054DA */
    wr16(m, s->a6, (uint16_t)((uint16_t)s->d0 ^ (uint16_t)s->d1)); /* 0x0054DC */
    s->a6 += 2u;                                     /* 0x0054DE */
    s->a6 += 6u;                                     /* 0x0054E0 */
}

/* 0x0052E2: row count 0 - a single sprite from the long at A0 and six words
 * at A4. */
static void em_52e2(const f3mem_t *m, st_t *s)
{
    s->d1 = rd32(m, s->a0);                          /* 0x0052E2 move.l (a0),d1 */
    wr16(m, s->a6, (uint16_t)s->d1); s->a6 += 2u;    /* 0x0052E4 */

    s->d0 = rd32(m, s->a4); s->a4 += 4u;             /* 0x0052E6 move.l (a4)+,d0 */
    s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 << 8)); /* 0x0052E8 lsl.w #8 */
    s->d0 >>= 8;                                     /* 0x0052EA lsr.l #8 */
    wr16(m, s->a6, (uint16_t)s->d0); s->a6 += 2u;    /* 0x0052EC */

    s->d0 = set_word(s->d0, rd16(m, s->a4)); s->a4 += 2u;   /* 0x0052EE */
    s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 & 0x0FFFu)); /* 0x0052F0 */
    wr16(m, s->a6, (uint16_t)s->d0); s->a6 += 2u;    /* 0x0052F4 */

    s->d0 = set_word(s->d0, rd16(m, s->a4)); s->a4 += 2u;   /* 0x0052F6 */
    s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 & 0x0FFFu)); /* 0x0052F8 */
    wr16(m, s->a6, (uint16_t)s->d0); s->a6 += 2u;    /* 0x0052FC */

    s->d0 = set_word(s->d0, rd16(m, s->a4)); s->a4 += 2u;   /* 0x0052FE */
    s->d0 = ror32(s->d0, 8);                         /* 0x005300 */
    s->d0 = set_word(s->d0, rd16(m, s->a4)); s->a4 += 2u;   /* 0x005302 */
    s->d0 = ror32(s->d0, 1);                         /* 0x005304 */
    s->d0 = set_word(s->d0, rd16(m, s->a4)); s->a4 += 2u;   /* 0x005306 */
    s->d0 = rol32(s->d0, 1);                         /* 0x005308 */
    s->d0 = rol32(s->d0, 8);                         /* 0x00530A */
    s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 & 0x03FFu)); /* 0x00530C */
    s->d1 = swap32(s->d1);                           /* 0x005310 swap d1 */
    s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 ^ (uint16_t)s->d1));
                                                     /* 0x005312 eor.w d1,d0 */
    wr16(m, s->a6, (uint16_t)s->d0); s->a6 += 2u;    /* 0x005314 */
    s->a6 += 6u;                                     /* 0x005316 */
}

/* 0x005348: rows advance by d4, the row pitch is d5's low word (+d4). */
static void blk_5348(const f3mem_t *m, st_t *s)
{
    for (;;) {
        s->d1 = set_word(s->d1, (uint16_t)s->d6);    /* 0x005348 move.w d6,d1 */
        s->d2 = set_word(s->d2, (uint16_t)s->d5);    /* 0x00534A move.w d5,d2 */
        s->d5 = swap32(s->d5);                       /* 0x00534C swap d5 */
        do {
            s->d0 = rd32(m, s->a0); s->a0 += 4u;     /* 0x00534E move.l (a0)+,d0 */
            if (s->d0 != 0u)                         /* 0x005350 beq */
                put_sprite(m, s);
            s->d2 = set_word(s->d2, (uint16_t)((uint16_t)s->d2 + (uint16_t)s->d4));
                                                     /* 0x005362 add.w d4,d2 */
            s->d2 = set_word(s->d2, (uint16_t)((uint16_t)s->d2 & 0x0FFFu));
                                                     /* 0x005364 */
            s->d1 = set_word(s->d1, (uint16_t)((uint16_t)s->d1 - 1u));
        } while ((uint16_t)s->d1 != 0xFFFFu);        /* 0x005368 dbra d1 */
        s->d5 = set_word(s->d5, (uint16_t)((uint16_t)s->d5 + (uint16_t)s->d4));
                                                     /* 0x00536C add.w d4,d5 */
        s->d5 = set_word(s->d5, (uint16_t)((uint16_t)s->d5 & 0x0FFFu));
                                                     /* 0x00536E */
        s->d5 = swap32(s->d5);                       /* 0x005372 */
        s->d7 = set_word(s->d7, (uint16_t)((uint16_t)s->d7 - 1u));
        if ((uint16_t)s->d7 == 0xFFFFu)              /* 0x005374 dbra d7 */
            return;
    }
}

/* 0x00539A: like 0x005348 but the row pitch shrinks (sub.w d4,d5). */
static void blk_539a(const f3mem_t *m, st_t *s)
{
    for (;;) {
        s->d1 = set_word(s->d1, (uint16_t)s->d6);    /* 0x00539A */
        s->d2 = set_word(s->d2, (uint16_t)s->d5);    /* 0x00539C */
        s->d5 = swap32(s->d5);                       /* 0x00539E */
        do {
            s->d0 = rd32(m, s->a0); s->a0 += 4u;     /* 0x0053A0 */
            if (s->d0 != 0u)                         /* 0x0053A2 */
                put_sprite(m, s);
            s->d2 = set_word(s->d2, (uint16_t)((uint16_t)s->d2 + (uint16_t)s->d4));
                                                     /* 0x0053B4 add.w d4,d2 */
            s->d2 = set_word(s->d2, (uint16_t)((uint16_t)s->d2 & 0x0FFFu));
                                                     /* 0x0053B6 */
            s->d1 = set_word(s->d1, (uint16_t)((uint16_t)s->d1 - 1u));
        } while ((uint16_t)s->d1 != 0xFFFFu);        /* 0x0053BA dbra d1 */
        s->d5 = set_word(s->d5, (uint16_t)((uint16_t)s->d5 - (uint16_t)s->d4));
                                                     /* 0x0053BE sub.w d4,d5 */
        s->d5 = set_word(s->d5, (uint16_t)((uint16_t)s->d5 & 0x0FFFu));
                                                     /* 0x0053C0 */
        s->d5 = swap32(s->d5);                       /* 0x0053C4 */
        s->d7 = set_word(s->d7, (uint16_t)((uint16_t)s->d7 - 1u));
        if ((uint16_t)s->d7 == 0xFFFFu)              /* 0x0053C6 dbra d7 */
            return;
    }
}

/* 0x0053E0: columns run backwards (sub.w d4,d2), rows advance. */
static void blk_53e0(const f3mem_t *m, st_t *s)
{
    for (;;) {
        s->d1 = set_word(s->d1, (uint16_t)s->d6);    /* 0x0053E0 */
        s->d2 = set_word(s->d2, (uint16_t)s->d5);    /* 0x0053E2 */
        s->d5 = swap32(s->d5);                       /* 0x0053E4 */
        do {
            s->d0 = rd32(m, s->a0); s->a0 += 4u;     /* 0x0053E6 */
            if (s->d0 != 0u)                         /* 0x0053E8 */
                put_sprite(m, s);
            s->d2 = set_word(s->d2, (uint16_t)((uint16_t)s->d2 - (uint16_t)s->d4));
                                                     /* 0x0053FA sub.w d4,d2 */
            s->d2 = set_word(s->d2, (uint16_t)((uint16_t)s->d2 & 0x0FFFu));
                                                     /* 0x0053FC */
            s->d1 = set_word(s->d1, (uint16_t)((uint16_t)s->d1 - 1u));
        } while ((uint16_t)s->d1 != 0xFFFFu);        /* 0x005400 dbra d1 */
        s->d5 = set_word(s->d5, (uint16_t)((uint16_t)s->d5 + (uint16_t)s->d4));
                                                     /* 0x005404 add.w d4,d5 */
        s->d5 = set_word(s->d5, (uint16_t)((uint16_t)s->d5 & 0x0FFFu));
                                                     /* 0x005406 */
        s->d5 = swap32(s->d5);                       /* 0x00540A */
        s->d7 = set_word(s->d7, (uint16_t)((uint16_t)s->d7 - 1u));
        if ((uint16_t)s->d7 == 0xFFFFu)              /* 0x00540C dbra d7 */
            return;
    }
}

/* 0x005430: columns run backwards and the row pitch shrinks. */
static void blk_5430(const f3mem_t *m, st_t *s)
{
    for (;;) {
        s->d1 = set_word(s->d1, (uint16_t)s->d6);    /* 0x005430 */
        s->d2 = set_word(s->d2, (uint16_t)s->d5);    /* 0x005432 */
        s->d5 = swap32(s->d5);                       /* 0x005434 */
        do {
            s->d0 = rd32(m, s->a0); s->a0 += 4u;     /* 0x005436 */
            if (s->d0 != 0u)                         /* 0x005438 */
                put_sprite(m, s);
            s->d2 = set_word(s->d2, (uint16_t)((uint16_t)s->d2 - (uint16_t)s->d4));
                                                     /* 0x00544A sub.w d4,d2 */
            s->d2 = set_word(s->d2, (uint16_t)((uint16_t)s->d2 & 0x0FFFu));
                                                     /* 0x00544C */
            s->d1 = set_word(s->d1, (uint16_t)((uint16_t)s->d1 - 1u));
        } while ((uint16_t)s->d1 != 0xFFFFu);        /* 0x005450 dbra d1 */
        s->d5 = set_word(s->d5, (uint16_t)((uint16_t)s->d5 - (uint16_t)s->d4));
                                                     /* 0x005454 sub.w d4,d5 */
        s->d5 = set_word(s->d5, (uint16_t)((uint16_t)s->d5 & 0x0FFFu));
                                                     /* 0x005456 */
        s->d5 = swap32(s->d5);                       /* 0x00545A */
        s->d7 = set_word(s->d7, (uint16_t)((uint16_t)s->d7 - 1u));
        if ((uint16_t)s->d7 == 0xFFFFu)              /* 0x00545C dbra d7 */
            return;
    }
}

/* 0x0054C6 (also 0x005546/0x0055BE/0x005640): the per-tile loop of the
 * 0x005462 family.  row_sub picks sub.w d4,d6 + sub.w d0,d2 (0x0055DE/0x0055E6,
 * 0x005660/0x005668) over add.w d4,d6 + add.w d0,d2 (0x0054E6/0x0054EE,
 * 0x005566/0x00556E); tail_sub picks the sub.w a1,d3 / sub.w d0,d3 tail
 * (0x00557E/0x005586, 0x005678/0x005680) over the add one.  Both 16-bit
 * operations feed D0's low word through the carry (bcc over addq.w #1,d0). */
static void tile_loop(const f3mem_t *m, st_t *s, int row_sub, int tail_sub)
{
    uint16_t w;
    uint32_t carry;

    for (;;) {
        s->d6 = swap32(s->a2);                       /* 0x0054C6 move.l a2,d6 ; swap */
        s->d2 = s->a2;                               /* 0x0054C8 move.l a2,d2 */
        s->d5 = set_word(s->d5, (uint16_t)s->d7);    /* 0x0054CC move.w d7,d5 */
        do {
            s->d0 = rd32(m, s->a0); s->a0 += 4u;     /* 0x0054CE move.l (a0)+,d0 */
            if (s->d0 != 0u)                         /* 0x0054D0 beq */
                put_tile(m, s);
            s->d0 = swap32(s->d4);                   /* 0x0054E2 move.l d4,d0 ; swap */
            if (!row_sub) {
                uint32_t sum = (uint32_t)(uint16_t)s->d6 + (uint32_t)(uint16_t)s->d4;
                s->d6 = set_word(s->d6, (uint16_t)sum);   /* 0x0054E6 add.w d4,d6 */
                carry = sum > 0xFFFFu;
            } else {
                uint32_t a = (uint16_t)s->d6, b = (uint16_t)s->d4;
                s->d6 = set_word(s->d6, (uint16_t)(a - b));  /* 0x0055DE */
                carry = a < b;
            }
            if (carry)                               /* 0x0054E8 bcc / 0x0054EC */
                s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 + 1u));
            if (!row_sub)
                s->d2 = set_word(s->d2, (uint16_t)((uint16_t)s->d2 + (uint16_t)s->d0));
            else
                s->d2 = set_word(s->d2, (uint16_t)((uint16_t)s->d2 - (uint16_t)s->d0));
                                                     /* 0x0054EE / 0x0055E6 */
            s->d2 = set_word(s->d2, (uint16_t)((uint16_t)s->d2 & 0x0FFFu));
                                                     /* 0x0054F0 */
            s->d5 = set_word(s->d5, (uint16_t)((uint16_t)s->d5 - 1u));
        } while ((uint16_t)s->d5 != 0xFFFFu);        /* 0x0054F4 dbra d5 */

        s->d0 = swap32(s->a1);                       /* 0x0054F8 move.l a1,d0 ; swap */
        s->d3 = swap32(s->d3);                       /* 0x0054FC swap d3 */
        if (!tail_sub) {
            uint32_t sum = (uint32_t)(uint16_t)s->d3 + (uint32_t)(uint16_t)s->a1;
            s->d3 = set_word(s->d3, (uint16_t)sum);          /* 0x0054FE */
            carry = sum > 0xFFFFu;
        } else {
            uint32_t a = (uint16_t)s->d3, b = (uint16_t)s->a1;
            s->d3 = set_word(s->d3, (uint16_t)(a - b));      /* 0x00557E */
            carry = a < b;
        }
        if (carry)                                   /* 0x005500 bcc */
            s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 + 1u));
        s->d3 = swap32(s->d3);                       /* 0x005504 swap d3 */
        if (!tail_sub)
            s->d3 = set_word(s->d3, (uint16_t)((uint16_t)s->d3 + (uint16_t)s->d0));
        else
            s->d3 = set_word(s->d3, (uint16_t)((uint16_t)s->d3 - (uint16_t)s->d0));
                                                     /* 0x005506 / 0x005586 */
        s->d3 = set_word(s->d3, (uint16_t)((uint16_t)s->d3 & 0x0FFFu));
                                                     /* 0x005508 */
        w = (uint16_t)(rd16(m, s->a7) - 1u);         /* 0x00550C subq.w #1,(a7) */
        wr16(m, s->a7, w);
        if ((int16_t)w < 0)                          /* 0x00550E bpl */
            break;
    }
    s->a7 += 2u;                                     /* 0x005510 addq.w #2,a7 */
}

/* 0x005514: same tile loop, but the column origin comes from d7.w * d5.w. */
static void fam_5514(const f3mem_t *m, st_t *s)
{
    s->d1 = ror32(s->d1, 1);                         /* 0x005514 */
    s->d1 = set_word(s->d1, rd16(m, s->a4)); s->a4 += 2u;   /* 0x005516 */
    if ((uint16_t)s->d1 != 0u) {                     /* 0x005518 bne.w 0x560C */
        fam_560c(m, s);
        return;
    }
    s->d1 = rol32(s->d1, 1);                         /* 0x00551C */
    s->d1 = rol32(s->d1, 8);                         /* 0x00551E */
    s->d1 = set_word(s->d1, (uint16_t)((uint16_t)s->d1 & 0x03FFu)); /* 0x005520 */
    s->a7 -= 2u; wr16(m, s->a7, (uint16_t)s->d7);    /* 0x005524 move.w d7,-(a7) */
    s->d0 = set_word(s->d0, (uint16_t)s->d7);        /* 0x005526 move.w d7,d0 */
    s->d7 = swap32(s->d7);                           /* 0x005528 swap d7 */
    s->d0 = (uint16_t)s->d0 * (uint32_t)(uint16_t)s->d5;  /* 0x00552A mulu.w d5,d0 */
    s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 + 8u)); /* 0x00552C */
    s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 >> 4)); /* 0x00552E */
    s->d3 = set_word(s->d3, (uint16_t)((uint16_t)s->d3 + (uint16_t)s->d0));
                                                     /* 0x005530 add.w d0,d3 */
    s->d3 = set_word(s->d3, (uint16_t)((uint16_t)s->d3 & 0x0FFFu)); /* 0x005532 */
    s->d2 = set_word(s->d2, (uint16_t)((uint16_t)s->d2 & 0x0FFFu)); /* 0x005536 */
    s->d5 = ror32(s->d5, 4);                         /* 0x00553A */
    s->d4 = ror32(s->d4, 4);                         /* 0x00553C */
    s->d5 = swap32(s->d5);                           /* 0x00553E */
    s->d4 = swap32(s->d4);                           /* 0x005540 */
    s->a1 = s->d5;                                   /* 0x005542 movea.l d5,a1 */
    s->a2 = s->d2;                                   /* 0x005544 movea.l d2,a2 */
    tile_loop(m, s, 0, 1);
}

/* 0x005594: column origin from d7 (swapped) * d4. */
static void fam_5594(const f3mem_t *m, st_t *s)
{
    s->d1 = rol32(s->d1, 1);                         /* 0x005594 */
    s->d1 = rol32(s->d1, 8);                         /* 0x005596 */
    s->d1 = set_word(s->d1, (uint16_t)((uint16_t)s->d1 & 0x03FFu)); /* 0x005598 */
    s->a7 -= 2u; wr16(m, s->a7, (uint16_t)s->d7);    /* 0x00559C move.w d7,-(a7) */
    s->d7 = swap32(s->d7);                           /* 0x00559E swap d7 */
    s->d0 = set_word(s->d0, (uint16_t)s->d7);        /* 0x0055A0 move.w d7,d0 */
    s->d0 = (uint16_t)s->d0 * (uint32_t)(uint16_t)s->d4;  /* 0x0055A2 mulu.w d4,d0 */
    s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 + 8u)); /* 0x0055A4 */
    s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 >> 4)); /* 0x0055A6 */
    s->d2 = set_word(s->d2, (uint16_t)((uint16_t)s->d2 + (uint16_t)s->d0));
                                                     /* 0x0055A8 add.w d0,d2 */
    s->d3 = set_word(s->d3, (uint16_t)((uint16_t)s->d3 & 0x0FFFu)); /* 0x0055AA */
    s->d2 = set_word(s->d2, (uint16_t)((uint16_t)s->d2 & 0x0FFFu)); /* 0x0055AE */
    s->d5 = ror32(s->d5, 4);                         /* 0x0055B2 */
    s->d4 = ror32(s->d4, 4);                         /* 0x0055B4 */
    s->d5 = swap32(s->d5);                           /* 0x0055B6 */
    s->d4 = swap32(s->d4);                           /* 0x0055B8 */
    s->a1 = s->d5;                                   /* 0x0055BA movea.l d5,a1 */
    s->a2 = s->d2;                                   /* 0x0055BC movea.l d2,a2 */
    tile_loop(m, s, 1, 0);
}

/* 0x00560C: both coordinates from d7 * d5 and d7 * d4. */
static void fam_560c(const f3mem_t *m, st_t *s)
{
    s->d1 = rol32(s->d1, 1);                         /* 0x00560C */
    s->d1 = rol32(s->d1, 8);                         /* 0x00560E */
    s->d1 = set_word(s->d1, (uint16_t)((uint16_t)s->d1 & 0x03FFu)); /* 0x005610 */
    s->a7 -= 2u; wr16(m, s->a7, (uint16_t)s->d7);    /* 0x005614 move.w d7,-(a7) */
    s->d0 = set_word(s->d0, (uint16_t)s->d7);        /* 0x005616 move.w d7,d0 */
    s->d0 = (uint16_t)s->d0 * (uint32_t)(uint16_t)s->d5;  /* 0x005618 mulu.w d5,d0 */
    s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 + 8u)); /* 0x00561A */
    s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 >> 4)); /* 0x00561C */
    s->d3 = set_word(s->d3, (uint16_t)((uint16_t)s->d3 + (uint16_t)s->d0));
                                                     /* 0x00561E add.w d0,d3 */
    s->d7 = swap32(s->d7);                           /* 0x005620 swap d7 */
    s->d0 = set_word(s->d0, (uint16_t)s->d7);        /* 0x005622 move.w d7,d0 */
    s->d0 = (uint16_t)s->d0 * (uint32_t)(uint16_t)s->d4;  /* 0x005624 mulu.w d4,d0 */
    s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 + 8u)); /* 0x005626 */
    s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 >> 4)); /* 0x005628 */
    s->d2 = set_word(s->d2, (uint16_t)((uint16_t)s->d2 + (uint16_t)s->d0));
                                                     /* 0x00562A add.w d0,d2 */
    s->d3 = set_word(s->d3, (uint16_t)((uint16_t)s->d3 & 0x0FFFu)); /* 0x00562C */
    s->d2 = set_word(s->d2, (uint16_t)((uint16_t)s->d2 & 0x0FFFu)); /* 0x005630 */
    s->d5 = ror32(s->d5, 4);                         /* 0x005634 */
    s->d4 = ror32(s->d4, 4);                         /* 0x005636 */
    s->d5 = swap32(s->d5);                           /* 0x005638 */
    s->d4 = swap32(s->d4);                           /* 0x00563A */
    s->a1 = s->d5;                                   /* 0x00563C */
    s->a2 = s->d2;                                   /* 0x00563E */
    tile_loop(m, s, 1, 1);
}

/* 0x005462: row count != 0 - a tile bank record: D6 carries the bank rows,
 * D5/D4 the two column pitches, A3 the bank word, and the stream's next words
 * pick the 0x0054AE / 0x005514 / 0x005594 / 0x00560C variant. */
static void em_5462(const f3mem_t *m, st_t *s)
{
    s->d5 = s->d6;                                   /* 0x005462 move.l d6,d5 */
    s->d6 = set_word(s->d6, (uint16_t)((uint16_t)s->d6 << 8)); /* 0x005464 lsl.w #8 */
    s->d6 >>= 8;                                     /* 0x005466 lsr.l #8 */
    s->d6 = set_word(s->d6, (uint16_t)((uint16_t)s->d6 & 0xFFF0u)); /* 0x005468 */
    s->a3 = (uint32_t)(int32_t)(int16_t)(uint16_t)s->d6; /* 0x00546C movea.w d6,a3 */
    s->d5 &= 0x00FF00FFu;                            /* 0x00546E andi.l */
    s->d4 = s->d5;                                   /* 0x005474 move.l d5,d4 */
    s->d4 = swap32(s->d4);                           /* 0x005476 swap d4 */
    s->d5 = (uint32_t)(int32_t)(int16_t)(uint16_t)s->d5;  /* 0x005478 ext.l d5 */
    s->d4 = (uint32_t)(int32_t)(int16_t)(uint16_t)s->d4;  /* 0x00547A ext.l d4 */
    s->d5 = not_b(s->d5);                            /* 0x00547C not.b d5 */
    s->d4 = not_b(s->d4);                            /* 0x00547E not.b d4 */
    s->d5 = set_word(s->d5, (uint16_t)((uint16_t)s->d5 + 1u)); /* 0x005480 addq.w */
    s->d4 = set_word(s->d4, (uint16_t)((uint16_t)s->d4 + 1u)); /* 0x005482 */
    s->d3 = set_word(s->d3, 0x8000u);                /* 0x005484 move.w #$8000,d3 */
    s->d2 = set_word(s->d2, 0x8000u);                /* 0x005488 move.w #$8000,d2 */
    s->d3 = swap32(s->d3);                           /* 0x00548C swap d3 */
    s->d2 = swap32(s->d2);                           /* 0x00548E swap d2 */
    s->d3 = set_word(s->d3, rd16(m, s->a4)); s->a4 += 2u;   /* 0x005490 */
    s->d2 = set_word(s->d2, rd16(m, s->a4)); s->a4 += 2u;   /* 0x005492 */
    s->d1 = set_word(s->d1, rd16(m, s->a4)); s->a4 += 2u;   /* 0x005494 */
    s->d1 = ror32(s->d1, 8);                         /* 0x005496 */
    s->d1 = set_word(s->d1, rd16(m, s->a4)); s->a4 += 2u;   /* 0x005498 */
    if ((uint16_t)s->d1 != 0u) {                     /* 0x00549A bne.w 0x5514 */
        fam_5514(m, s);
        return;
    }
    s->d1 = ror32(s->d1, 1);                         /* 0x00549E */
    s->d1 = set_word(s->d1, rd16(m, s->a4)); s->a4 += 2u;   /* 0x0054A0 */
    if ((uint16_t)s->d1 != 0u) {                     /* 0x0054A2 bne.w 0x5594 */
        fam_5594(m, s);
        return;
    }
    s->d1 = rol32(s->d1, 1);                         /* 0x0054A6 */
    s->d1 = rol32(s->d1, 8);                         /* 0x0054A8 */
    s->d1 = set_word(s->d1, (uint16_t)((uint16_t)s->d1 & 0x03FFu)); /* 0x0054AA */
    s->a7 -= 2u; wr16(m, s->a7, (uint16_t)s->d7);    /* 0x0054AE move.w d7,-(a7) */
    s->d7 = swap32(s->d7);                           /* 0x0054B0 swap d7 */
    s->d3 = set_word(s->d3, (uint16_t)((uint16_t)s->d3 & 0x0FFFu)); /* 0x0054B2 */
    s->d2 = set_word(s->d2, (uint16_t)((uint16_t)s->d2 & 0x0FFFu)); /* 0x0054B6 */
    s->d5 = ror32(s->d5, 4);                         /* 0x0054BA */
    s->d4 = ror32(s->d4, 4);                         /* 0x0054BC */
    s->d5 = swap32(s->d5);                           /* 0x0054BE */
    s->d4 = swap32(s->d4);                           /* 0x0054C0 */
    s->a1 = s->d5;                                   /* 0x0054C2 movea.l d5,a1 */
    s->a2 = s->d2;                                   /* 0x0054C4 movea.l d2,a2 */
    tile_loop(m, s, 0, 0);
}

/* 0x00531A: block emitter; the record's first long is already in D7. */
static void em_531a(const f3mem_t *m, st_t *s)
{
    s->d6 = rd32(m, s->a4); s->a4 += 4u;             /* 0x00531A move.l (a4)+,d6 */
    if (s->d6 != 0u) {                               /* 0x00531C bne.w 0x5462 */
        em_5462(m, s);
        return;
    }
    s->d6 = s->d7;                                   /* 0x005320 move.l d7,d6 */
    s->d6 = swap32(s->d6);                           /* 0x005322 swap d6 */
    s->d5 = rd32(m, s->a4); s->a4 += 4u;             /* 0x005324 */
    s->d4 = 0x10u;                                   /* 0x005326 moveq #$10,d4 */
    s->d3 = set_word(s->d3, rd16(m, s->a4)); s->a4 += 2u;   /* 0x005328 */
    s->d3 = ror32(s->d3, 8);                         /* 0x00532A */
    s->d3 = set_word(s->d3, rd16(m, s->a4)); s->a4 += 2u;   /* 0x00532C */
    if ((uint16_t)s->d3 != 0u) {                     /* 0x00532E bne.w 0x537A */
        s->d3 = ror32(s->d3, 1);                     /* 0x00537A */
        s->d3 = set_word(s->d3, rd16(m, s->a4)); s->a4 += 2u;  /* 0x00537C */
        if ((uint16_t)s->d3 != 0u) {                 /* 0x00537E bne.w 0x5412 */
            s->d3 = rol32(s->d3, 1);                 /* 0x005412 */
            s->d3 = rol32(s->d3, 8);                 /* 0x005414 */
            s->d3 = set_word(s->d3, (uint16_t)((uint16_t)s->d3 & 0x03FFu));
                                                     /* 0x005416 */
            s->d0 = set_word(s->d0, (uint16_t)s->d7);        /* 0x00541A */
            s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 << 4));
                                                     /* 0x00541C lsl.w #4 */
            s->d5 = swap32(s->d5);                   /* 0x00541E */
            s->d5 = set_word(s->d5, (uint16_t)((uint16_t)s->d5 + (uint16_t)s->d0));
                                                     /* 0x005420 add.w d0,d5 */
            s->d0 = set_word(s->d0, (uint16_t)s->d6);        /* 0x005422 */
            s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 << 4));
                                                     /* 0x005424 */
            s->d5 = swap32(s->d5);                   /* 0x005426 */
            s->d5 = set_word(s->d5, (uint16_t)((uint16_t)s->d5 + (uint16_t)s->d0));
                                                     /* 0x005428 */
            s->d5 &= 0x0FFF0FFFu;                    /* 0x00542A */
            blk_5430(m, s);
        } else {
            s->d3 = rol32(s->d3, 1);                 /* 0x005382 */
            s->d3 = rol32(s->d3, 8);                 /* 0x005384 */
            s->d3 = set_word(s->d3, (uint16_t)((uint16_t)s->d3 & 0x03FFu));
                                                     /* 0x005386 */
            s->d0 = set_word(s->d0, (uint16_t)s->d7);        /* 0x00538A */
            s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 << 4));
                                                     /* 0x00538C */
            s->d5 = swap32(s->d5);                   /* 0x00538E */
            s->d5 = set_word(s->d5, (uint16_t)((uint16_t)s->d5 + (uint16_t)s->d0));
                                                     /* 0x005390 */
            s->d5 = swap32(s->d5);                   /* 0x005392 */
            s->d5 &= 0x0FFF0FFFu;                    /* 0x005394 */
            blk_539a(m, s);
        }
        return;
    }
    s->d3 = ror32(s->d3, 1);                         /* 0x005332 */
    s->d3 = set_word(s->d3, rd16(m, s->a4)); s->a4 += 2u;   /* 0x005334 */
    if ((uint16_t)s->d3 != 0u) {                     /* 0x005336 bne.w 0x53CC */
        s->d3 = rol32(s->d3, 1);                     /* 0x0053CC */
        s->d3 = rol32(s->d3, 8);                     /* 0x0053CE */
        s->d3 = set_word(s->d3, (uint16_t)((uint16_t)s->d3 & 0x03FFu));
                                                     /* 0x0053D0 */
        s->d0 = set_word(s->d0, (uint16_t)s->d6);    /* 0x0053D4 move.w d6,d0 */
        s->d0 = set_word(s->d0, (uint16_t)((uint16_t)s->d0 << 4));
                                                     /* 0x0053D6 lsl.w #4 */
        s->d5 = set_word(s->d5, (uint16_t)((uint16_t)s->d5 + (uint16_t)s->d0));
                                                     /* 0x0053D8 */
        s->d5 &= 0x0FFF0FFFu;                        /* 0x0053DA */
        blk_53e0(m, s);
        return;
    }
    s->d3 = rol32(s->d3, 1);                         /* 0x00533A */
    s->d3 = rol32(s->d3, 8);                         /* 0x00533C */
    s->d3 = set_word(s->d3, (uint16_t)((uint16_t)s->d3 & 0x03FFu)); /* 0x00533E */
    s->d5 &= 0x0FFF0FFFu;                            /* 0x005342 */
    blk_5348(m, s);
}

/* One 0x005238/0x005260/0x005288/0x0052B0 queue block: D7 = capacity - the
 * queue's used count, then D7-1 records out of long[A5+list]. */
static void queue_run(const f3mem_t *m, st_t *s, uint32_t a5, uint16_t cap,
                      uint32_t cnt_off, uint32_t list_off, uint32_t ret)
{
    uint16_t w;

    s->d7 = set_word(s->d7, cap);                    /* move.w #cap,d7 */
    s->d7 = set_word(s->d7, (uint16_t)((uint16_t)s->d7 - rd16(m, a5 + cnt_off)));
                                                     /* sub.w count(a5),d7 */
    if ((uint16_t)s->d7 == 0u)                       /* beq next queue */
        return;
    s->d7 = set_word(s->d7, (uint16_t)((uint16_t)s->d7 - 1u));   /* subq.w #1,d7 */
    s->a4 = rd32(m, a5 + list_off);                  /* movea.l list(a5),a4 */
    s->a7 -= 2u;                                     /* move.w d7,-(a7) */
    wr16(m, s->a7, (uint16_t)s->d7);
    for (;;) {
        s->a7 -= 4u;                                 /* pea ret(pc) */
        wr32(m, s->a7, ret);
        s->a0 = rd32(m, s->a4); s->a4 += 4u;         /* movea.l (a4)+,a0 */
        s->d7 = rd32(m, s->a0); s->a0 += 4u;         /* move.l (a0)+,d7 */
        if (s->d7 == 0u)                             /* beq.w 0x52E2 */
            em_52e2(m, s);
        else                                         /* bra.w 0x531A */
            em_531a(m, s);
        s->a7 += 4u;                                 /* the emitter's rts */
        w = (uint16_t)(rd16(m, s->a7) - 1u);         /* subq.w #1,(a7) */
        wr16(m, s->a7, w);
        if ((int16_t)w < 0)                          /* bpl loop */
            break;
    }
    s->a7 += 2u;                                     /* addq.w #2,a7 */
}

int Ea_005232(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    st_t s;
    uint16_t w;

    s.d0 = r->d[0]; s.d1 = r->d[1]; s.d2 = r->d[2]; s.d3 = r->d[3];
    s.d4 = r->d[4]; s.d5 = r->d[5]; s.d6 = r->d[6]; s.d7 = r->d[7];
    s.a0 = r->a[0]; s.a1 = r->a[1]; s.a2 = r->a[2]; s.a3 = r->a[3];
    s.a4 = r->a[4]; s.a6 = r->a[6]; s.a7 = r->a[7];

    /* 0x005232: the tail of queue 4 (0x005210..0x005236). */
    for (;;) {
        w = (uint16_t)(rd16(m, s.a7) - 1u);          /* 0x005232 subq.w #1,(a7) */
        wr16(m, s.a7, w);
        if ((int16_t)w < 0)                          /* 0x005234 bpl 0x5222 */
            break;
        s.a7 -= 4u;                                  /* 0x005222 pea.l $5232(pc) */
        wr32(m, s.a7, 0x005232u);
        s.a0 = rd32(m, s.a4); s.a4 += 4u;            /* 0x005226 movea.l (a4)+,a0 */
        s.d7 = rd32(m, s.a0); s.a0 += 4u;            /* 0x005228 move.l (a0)+,d7 */
        if (s.d7 == 0u)                              /* 0x00522A beq.w 0x52E2 */
            em_52e2(m, &s);
        else                                         /* 0x00522E bra.w 0x531A */
            em_531a(m, &s);
        s.a7 += 4u;                                  /* the emitter's rts */
    }
    s.a7 += 2u;                                      /* 0x005236 addq.w #2,a7 */

    /* 0x005238, 0x005260, 0x005288, 0x0052B0: queues 5..8. */
    queue_run(m, &s, a5, 0x0040u, 0x1CF6u, 0x1D0Cu, 0x00525Au);
    queue_run(m, &s, a5, 0x0040u, 0x1CF4u, 0x1D08u, 0x005282u);
    queue_run(m, &s, a5, 0x0020u, 0x1CF2u, 0x1D04u, 0x0052AAu);
    queue_run(m, &s, a5, 0x0020u, 0x1CF0u, 0x1D00u, 0x0052D2u);

    /* 0x0052D8: publish the new descriptor end, then restore the registers. */
    wr32(m, a5 + 0x1CE2u, s.a6);                     /* 0x0052D8 */
    s.d0 = rd32(m, s.a7 + 0u);                       /* 0x0052DC movem.l (a7)+, */
    s.d1 = rd32(m, s.a7 + 4u);                       /*   d0-d7/a0-a4/a6 */
    s.d2 = rd32(m, s.a7 + 8u);
    s.d3 = rd32(m, s.a7 + 12u);
    s.d4 = rd32(m, s.a7 + 16u);
    s.d5 = rd32(m, s.a7 + 20u);
    s.d6 = rd32(m, s.a7 + 24u);
    s.d7 = rd32(m, s.a7 + 28u);
    s.a0 = rd32(m, s.a7 + 32u);
    s.a1 = rd32(m, s.a7 + 36u);
    s.a2 = rd32(m, s.a7 + 40u);
    s.a3 = rd32(m, s.a7 + 44u);
    s.a4 = rd32(m, s.a7 + 48u);
    s.a6 = rd32(m, s.a7 + 52u);
    s.a7 += 56u;

    r->d[0] = s.d0; r->d[1] = s.d1; r->d[2] = s.d2; r->d[3] = s.d3;
    r->d[4] = s.d4; r->d[5] = s.d5; r->d[6] = s.d6; r->d[7] = s.d7;
    r->a[0] = s.a0; r->a[1] = s.a1; r->a[2] = s.a2; r->a[3] = s.a3;
    r->a[4] = s.a4; r->a[6] = s.a6;
    r->a[7] = s.a7 + 4u;                             /* 0x0052E0 rts */
    return 0;
}
