/* ROM 0x0150E4: map collision of one object (A6) against the 36-column
 * block map at A5-0xB22 (cells of 8x8 pixels, 0 = open), using the hit box
 * A4 = 0x01663E + 8 * box kind +0x19 (x0, x1, y0, y1 words around the
 * position). D5/D6 = moving left / up (0xFFFF) from the 16.16 positions
 * x +6 / y +0xA against the previous ones +0x1A / +0x1E. The collision type
 * +0x16 selects the tests below; a hit snaps the position (or the spare
 * position A5+0x210 / A5+0x212 for types 0 and 6) and sets the flags:
 * +1 bit 0 vertical hit, bit 1 horizontal hit, bit 2 right wall, bit 3 left
 * wall; +2 bit 1 floor, bit 0 ceiling.
 * Fixed (Codewhale, stack check): the movem.l d4-d7/a0 frames of 0x015B56,
 * 0x015C7A, 0x015FD4, 0x016152, 0x0162A6, 0x016330, 0x0163C6 and the
 * 8-long d0/d5-d7/a0-a3 frame of 0x016510 are written and popped.
 * Round 4 (Codewhale): 0x015C7A now leaves the live d5/d6/d7/a0 in the
 * registers the 0x016510 frame saves (smi.b/ext.w d6, swap d7, mulu d4), and
 * 0x015134 writes and pops the movem.l d3-d7/a0-a1/a6 frame of its handlers
 * 0x01577A / 0x015A0C. */

#include "bb_auto.h"

#define MI(a, b) (((uint16_t)((uint16_t)(a) - (uint16_t)(b))) & 0x8000u) /* cmpi.w #b,a ; bmi */
#define PL(a, b) (!MI(a, b))
#define ASR3(x) ((uint16_t)((int16_t)(uint16_t)(x) >> 3))
#define SX(x) ((uint32_t)(int32_t)(int16_t)(uint16_t)(x))

static uint32_t cell(const f3regs_t *r, uint16_t row, uint16_t col)
{
    uint16_t i = (uint16_t)((uint32_t)row * 0x24u + col); /* mulu.w #$24 ; add.w */

    return r->a[5] - 0x0B22u + SX(i);          /* lea $f4de(a5,dN.w) */
}

static uint16_t bx(const f3mem_t *m, const f3regs_t *r, uint32_t o) { return rd16(m, r->a[4] + o); }
static void bset(const f3mem_t *m, uint32_t a, uint8_t b) { wr8(m, a, (uint8_t)(rd8(m, a) | b)); }
static int neg32(uint32_t a, uint32_t b) { return ((a - b) & 0x80000000u) != 0; } /* cmp.l b,a ; bmi */

/* movem.l d4-d7/a0,-(a7): save the five live registers, lowest at the lowest
 * address, and lower SP by 20. */
static void save_5(const f3mem_t *m, f3regs_t *r, const uint32_t *sv)
{
    uint32_t sp = r->a[7] - 20u;
    int i;

    for (i = 0; i < 5; i++)
        wr32(m, sp + 4u * (uint32_t)i, sv[i]);
    r->a[7] = sp;
}

/* movem.l (a7)+,d4-d7/a0 ; rts: restore those registers and pop the frame. */
static void restore_5(f3regs_t *r, uint32_t sp0, const uint32_t *sv)
{
    r->d[4] = sv[0];
    r->d[5] = sv[1];
    r->d[6] = sv[2];
    r->d[7] = sv[3];
    r->a[0] = sv[4];
    r->a[7] = sp0 + 4u;
}

/* ROM 0x016510: count the open cells of a column of SP+4 + 1 cells from SP+6
 * downwards: all open 4, two or more 3, none 0; a single open cell gives 2
 * when the cell beyond it (above it when it is the first, else below the
 * column) is open too and inside the map, else 1. Result in SP+4. */
int Bb_016510(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7], sp = sp0 - 32u, a0, a3, a1 = 0u;
    uint32_t sv[8] = { r->d[0], r->d[5], r->d[6], r->d[7],
                       r->a[0], r->a[1], r->a[2], r->a[3] };
    uint16_t d6, d5, res;
    uint32_t d7 = 0u;
    int i;

    for (i = 0; i < 8; i++)                    /* 0x016510 movem.l d0/d5-d7/a0-a3,-(a7) */
        wr32(m, sp + 4u * (uint32_t)i, sv[i]);
    r->a[7] = sp;
    a0 = rd32(m, sp + 0x26u);                  /* 0x016516 movea.l $26(a7),a0 */
    a3 = a0;                                   /* 0x01651A movea.l a0,a3 */
    d6 = rd16(m, sp + 0x24u);                  /* 0x01651C move.w $24(a7),d6 */
    d5 = (uint16_t)(d6 + 1u);                  /* 0x016520 ; 0x016522 */

    do {
        if (rd8(m, a0) == 0u) {                /* 0x016524 */
            d7++;                              /* 0x016528 */
            a1 = a0;
        }
        a0 += 0x24u;                           /* 0x01652C */
    } while (d6-- != 0u);                      /* 0x016530 dbra */
    if ((uint16_t)d7 == d5)                    /* 0x016534 */
        res = 4u;
    else if (PL(d7, 2u))                       /* 0x016538 */
        res = 3u;
    else if ((uint16_t)d7 != 1u)               /* 0x01653E */
        res = 0u;
    else {
        if (a1 == a3) {                        /* 0x016544 */
            a0 = a3 - 0x24u;                   /* 0x016548 */
            res = (neg32(a0, 0x00407528u) || rd8(m, a0) != 0u) ? 1u : 2u; /* 0x01654C-0x016556 */
        } else
            res = (!neg32(a0, 0x004078D0u) || rd8(m, a0) != 0u) ? 1u : 2u; /* 0x01655A-0x016564 */
    }
    wr16(m, sp + 0x24u, res);                  /* 0x016568-0x016588 */
    r->d[0] = sv[0];                           /* 0x01658E movem.l (a7)+,d0/d5-d7/a0-a3 */
    r->d[5] = sv[1];
    r->d[6] = sv[2];
    r->d[7] = sv[3];
    r->a[0] = sv[4];
    r->a[1] = sv[5];
    r->a[2] = sv[6];
    r->a[3] = sv[7];
    r->a[7] = sp0 + 4u;                        /* 0x016592 rts */
    return 0;
}

static uint16_t column(const f3mem_t *m, f3regs_t *r, uint16_t n, uint32_t a0, uint32_t ret)
{
    uint16_t v;

    r->a[7] -= 4u; wr32(m, r->a[7], a0);       /* pea (a0) */
    r->a[7] -= 2u; wr16(m, r->a[7], n);        /* move.w d5,-(a7) */
    push_long(m, r, ret);                      /* bsr.w 0x016510 */
    Bb_016510(m, r);
    v = rd16(m, r->a[7]);                      /* move.w (a7),d5 */
    r->a[7] += 6u;                             /* adda.w #6,a7 */
    return v;
}

/* x edge column of the box for the move direction: x0 moving left, x1 right
 * (smi.b d6 ; ext.w d6 ; swap d7 ; add.w 2(a4,d6.w*2),d7 ; asr.w #3,d7).
 * Leaves the live d6/d7 longs in the registers the 0x016510 frame saves. */
static uint16_t xcol(const f3mem_t *m, f3regs_t *r, uint32_t a6)
{
    uint32_t x = rd32(m, a6 + 6u);
    uint16_t d6 = neg32(x, rd32(m, a6 + 0x1Au)) ? 0xFFFFu : 0u; /* 0x015C8A smi.b ; ext.w */
    uint16_t lo;

    r->d[6] = (r->d[6] & 0xFFFF0000u) | d6;
    r->d[7] = (x << 16) | (x >> 16);           /* 0x015C8E swap d7 */
    lo = (uint16_t)((uint16_t)r->d[7] + bx(m, r, 2u + SX(d6) * 2u)); /* 0x015C90 */
    lo = ASR3(lo);                             /* 0x015C94 asr.w #3,d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | lo;
    return lo;
}

/* 0x015B56 (counted in bb_015AD2.c): landing: the box bottom crossed into a
 * new row with an open cell under it (rows 4-0x1B): y snaps onto that row */
static int h_015B56(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7];
    uint32_t sv[5] = { r->d[4], r->d[5], r->d[6], r->d[7], r->a[0] };
    uint32_t a6 = r->a[6], a0;
    uint16_t d7, d6, d4, d5;

    save_5(m, r, sv);                          /* 0x015B56 movem.l d4-d7/a0,-(a7) */
    d7 = ASR3(rd16(m, a6 + 0x0Au) + 3u + bx(m, r, 6u)); /* 0x015B5A-0x015B64 */
    d6 = ASR3(rd16(m, a6 + 0x1Eu) + 2u + bx(m, r, 6u)); /* 0x015B66-0x015B70 */

    if (d7 == d6 || PL(d7, 0x1Cu) || MI(d7, 4u)) /* 0x015B72-0x015B80 */
        goto out;
    d4 = ASR3(bx(m, r, 0u) + rd16(m, a6 + 6u)); /* 0x015B82-0x015B88 */
    if (MI(d4, 2u)) d4 = 2u;
    d5 = ASR3(bx(m, r, 2u) + rd16(m, a6 + 6u)); /* 0x015B94-0x015B9C */
    if (PL(d5, 0x26u)) d5 = 0x25u;
    d5 = (uint16_t)(d5 - d4);                  /* 0x015BA8 sub.w ; bmi */
    if (d5 & 0x8000u)
        goto out;
    a0 = cell(r, d7, d4);                      /* 0x015BAC-0x015BB4 */
    for (;;) {
        if (rd8(m, a0++) == 0u) {              /* 0x015BBC tst.b (a0)+ ; beq */
            wr16(m, a6 + 0x0Au, (uint16_t)((uint16_t)(d7 << 3) - 3u - bx(m, r, 6u))); /* 0x015BC6-0x015BCE */
            bset(m, a6 + 2u, 0x02u);           /* 0x015BD2 */
            bset(m, a6 + 1u, 0x01u);           /* 0x015BD8 */
            break;
        }
        if (d5-- == 0u)                        /* 0x015BC0 dbra */
            break;
    }
out:
    restore_5(r, sp0, sv);                     /* 0x015BDE movem.l (a7)+ ; rts */
    return 0;
}

/* ROM 0x015C7A: walls of type 2: screen edges, or a new column with two or
 * more open cells over the box height (0x016510) blocks the move */
int Bb_015C7A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7];
    uint32_t sv[5] = { r->d[4], r->d[5], r->d[6], r->d[7], r->a[0] };
    uint32_t a6 = r->a[6], a0;
    uint16_t d7, d4, d5;

    save_5(m, r, sv);                          /* 0x015C7A movem.l d4-d7/a0,-(a7) */
    if (rd32(m, a6 + 6u) == rd32(m, a6 + 0x1Au)) /* 0x015C7E-0x015C86 */
        goto out;
    d7 = xcol(m, r, a6);                       /* 0x015C8A-0x015C94 */
    if (PL(d7, 0x26u)) {                       /* 0x015C96 -> 0x015D00 */
        wr16(m, a6 + 6u, (uint16_t)(0x12Fu - bx(m, r, 2u)));
        bset(m, a6 + 1u, 0x04u); bset(m, a6 + 1u, 0x02u);
        goto out;
    }
    if (MI(d7, 2u)) {                          /* 0x015C9C -> 0x015D1A */
        wr16(m, a6 + 6u, (uint16_t)(0x10u - bx(m, r, 0u)));
        bset(m, a6 + 1u, 0x08u); bset(m, a6 + 1u, 0x02u);
        goto out;
    }
    d4 = ASR3(bx(m, r, 4u) + rd16(m, a6 + 0x0Au)); /* 0x015CA2-0x015CAA */
    if (PL(d4, 0x1Cu))
        goto out;
    if (MI(d4, 2u)) d4 = 2u;
    d5 = ASR3(bx(m, r, 6u) + rd16(m, a6 + 0x0Au)); /* 0x015CBC-0x015CC4 */
    if (MI(d5, 3u))
        goto out;
    if (PL(d5, 0x1Cu)) d5 = 0x1Bu;
    d5 = (uint16_t)(d5 - d4);                  /* 0x015CD6 sub.w d4,d5 */
    a0 = cell(r, d4, d7);                      /* 0x015CD8-0x015CDE mulu #$24 ; lea */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | d5;    /* live d5 at the bsr */
    r->a[0] = a0;                              /* live a0 at the bsr */
    if (PL(column(m, r, d5, a0, 0x00015CECu), 2u)) /* 0x015CE4-0x015CF6 */
        wr32(m, a6 + 6u, rd32(m, a6 + 0x1Au)); /* 0x015CF8 */
out:
    restore_5(r, sp0, sv);                     /* 0x015D30 movem.l (a7)+ ; rts */
    return 0;
}

/* the rows spanned by the box (y0 .. y1+2, clamped to 2-0x1B) */
static void rows(const f3mem_t *m, const f3regs_t *r, uint32_t a6, uint16_t *d4, uint16_t *d5)
{
    uint16_t y = rd16(m, a6 + 0x0Au);

    *d4 = ASR3(y + bx(m, r, 4u));
    if (MI(*d4, 2u)) *d4 = 2u;
    if (PL(*d4, 0x1Cu)) *d4 = 0x1Bu;
    *d5 = ASR3(y + bx(m, r, 6u) + 2u);
    if (PL(*d5, 0x1Cu)) *d5 = 0x1Bu;
    if (MI(*d5, 2u)) *d5 = 2u;
}

/* ROM 0x0163C6: walls of type 4: entering a column with an open cell over
 * the box rows (or the screen edge) snaps x to it */
int Bb_0163C6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7];
    uint32_t sv[5] = { r->d[4], r->d[5], r->d[6], r->d[7], r->a[0] };
    uint32_t a6 = r->a[6], x = rd32(m, a6 + 6u), px = rd32(m, a6 + 0x1Au), a0;
    uint16_t d7, d6, d4, d5;

    save_5(m, r, sv);                          /* 0x0163C6 movem.l d4-d7/a0,-(a7) */

    if (x == px)                               /* 0x0163D2 */
        goto out;
    if (!neg32(x, px)) {                       /* 0x0163E2: moving right */
        d7 = ASR3((uint16_t)(x >> 16) + bx(m, r, 2u));
        d6 = ASR3((uint16_t)(px >> 16) + bx(m, r, 2u));
        if (d6 == d7)
            goto out;
        if (PL(d7, 0x26u))                     /* 0x0163F8 -> 0x01645A */
            d7 = 0x26u;
        else {
            rows(m, r, a6, &d4, &d5);          /* 0x0163FE-0x01643A */
            a0 = cell(r, d4, d7);
            d5 = (uint16_t)(d5 - d4);
            for (;;) {
                if (rd8(m, a0) == 0u)          /* 0x01644C */
                    break;
                a0 += 0x24u;
                if (d5-- == 0u)
                    goto out;
            }
        }
        wr16(m, a6 + 6u, (uint16_t)((uint16_t)(d7 << 3) - 1u - bx(m, r, 2u))); /* 0x01645E-0x016466 */
        bset(m, a6 + 1u, 0x04u); bset(m, a6 + 1u, 0x02u);
    } else {                                   /* 0x01647C: moving left */
        d7 = ASR3((uint16_t)(x >> 16) + bx(m, r, 0u));
        d6 = ASR3((uint16_t)(px >> 16) + bx(m, r, 0u));
        if (d6 == d7)
            goto out;
        if (MI(d7, 2u))                        /* 0x01648E -> 0x0164F0 */
            d7 = 1u;
        else {
            rows(m, r, a6, &d4, &d5);          /* 0x016494-0x0164D0 */
            a0 = cell(r, d4, d7);
            d5 = (uint16_t)(d5 - d4);
            for (;;) {
                if (rd8(m, a0) == 0u)          /* 0x0164E2 */
                    break;
                a0 += 0x24u;
                if (d5-- == 0u)
                    goto out;
            }
        }
        wr16(m, a6 + 6u, (uint16_t)((uint16_t)(d7 << 3) + 8u - bx(m, r, 0u))); /* 0x0164F4-0x0164FA */
        bset(m, a6 + 1u, 0x08u); bset(m, a6 + 1u, 0x02u);
    }
out:
    restore_5(r, sp0, sv);                     /* 0x016478 movem.l (a7)+ ; rts */
    return 0;
}

/* ROM 0x015FD4: walls of type 0 into the spare x A5+0x210: an open cell
 * next to a solid one in the new column (or the screen edge) */
int Bb_015FD4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7];
    uint32_t sv[5] = { r->d[4], r->d[5], r->d[6], r->d[7], r->a[0] };
    uint32_t a6 = r->a[6], x = rd32(m, a6 + 6u), px = rd32(m, a6 + 0x1Au), a0;
    uint16_t d7, d6, d4, d5;

    save_5(m, r, sv);                          /* 0x015FD4 movem.l d4-d7/a0,-(a7) */

    if (x == px)                               /* 0x015FE0 */
        goto out;
    if (!neg32(x, px)) {                       /* 0x015FF0: right */
        d7 = ASR3((uint16_t)(x >> 16) + bx(m, r, 2u));
        d6 = ASR3((uint16_t)(px >> 16) + bx(m, r, 2u));
        if (d6 == d7)
            goto out;
        if (PL(d7, 0x26u))                     /* 0x016006 -> 0x016082 */
            d7 = 0x26u;
        else {
            rows(m, r, a6, &d4, &d5);          /* 0x01600C-0x016048 */
            a0 = cell(r, d4, d7);
            d5 = (uint16_t)(d5 - d4);
            for (;;) {
                if (d7 == 2u ? rd8(m, a0) == 0u  /* 0x01605A / 0x016060 */
                             : (rd8(m, a0) == 0u && rd8(m, a0 - 1u) != 0u)) /* 0x01606E-0x016072 */
                    break;
                a0 += 0x24u;
                if (d5-- == 0u)
                    goto out;
            }
        }
        wr16(m, r->a[5] + 0x210u, (uint16_t)((uint16_t)(d7 << 3) - 1u - bx(m, r, 2u))); /* 0x016086-0x01608E */
        bset(m, a6 + 1u, 0x04u); bset(m, a6 + 1u, 0x02u);
    } else {                                   /* 0x0160A4: left */
        d7 = ASR3((uint16_t)(x >> 16) + bx(m, r, 0u));
        d6 = ASR3((uint16_t)(px >> 16) + bx(m, r, 0u));
        if (d6 == d7)
            goto out;
        if (MI(d7, 2u))                        /* 0x0160B6 -> 0x016132 */
            d7 = 1u;
        else {
            rows(m, r, a6, &d4, &d5);          /* 0x0160BC-0x0160F8 */
            a0 = cell(r, d4, d7);
            d5 = (uint16_t)(d5 - d4);
            for (;;) {
                if (d7 == 0x25u ? rd8(m, a0) == 0u /* 0x01610A / 0x016110 */
                                : (rd8(m, a0) == 0u && rd8(m, a0 + 1u) != 0u)) /* 0x01611E-0x016122 */
                    break;
                a0 += 0x24u;
                if (d5-- == 0u)
                    goto out;
            }
        }
        wr16(m, r->a[5] + 0x210u, (uint16_t)((uint16_t)(d7 << 3) + 8u - bx(m, r, 0u))); /* 0x016136-0x01613C */
        bset(m, a6 + 1u, 0x08u); bset(m, a6 + 1u, 0x02u);
    }
out:
    restore_5(r, sp0, sv);                     /* 0x01614E movem.l (a7)+ ; rts */
    return 0;
}

/* the columns spanned by the box (x0 .. x1, clamped to 2-0x25) */
static void cols(const f3mem_t *m, const f3regs_t *r, uint32_t a6, uint16_t *d4, uint16_t *d5)
{
    uint16_t x = rd16(m, a6 + 6u);

    *d4 = ASR3(x + bx(m, r, 0u));
    if (MI(*d4, 2u)) *d4 = 2u;
    *d5 = ASR3(x + bx(m, r, 2u));
    if (PL(*d5, 0x26u)) *d5 = 0x25u;
}

/* ROM 0x016152: floor and ceiling of type 0 into the spare y A5+0x212 */
int Bb_016152(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7];
    uint32_t sv[5] = { r->d[4], r->d[5], r->d[6], r->d[7], r->a[0] };
    uint32_t a6 = r->a[6], y = rd32(m, a6 + 0x0Au), py = rd32(m, a6 + 0x1Eu), a0;
    uint16_t d7, d6, d4, d5;

    save_5(m, r, sv);                          /* 0x016152 movem.l d4-d7/a0,-(a7) */

    if (y == py)                               /* 0x01615E */
        goto out;
    if (!neg32(y, py)) {                       /* 0x01616E: down */
        d7 = ASR3((uint16_t)(y >> 16) + bx(m, r, 6u) + 3u);
        d6 = ASR3((uint16_t)(py >> 16) + bx(m, r, 6u) + 2u);
        if (d6 == d7 || MI(d7, 3u) || PL(d7, 0x1Cu)) /* 0x016182-0x01618E */
            goto out;
        cols(m, r, a6, &d4, &d5);              /* 0x016194-0x0161B6 */
        a0 = cell(r, d7, d4);
        d5 = (uint16_t)(d5 - d4);
        for (;;) {
            if (d7 == 2u) {                    /* 0x0161CA */
                if (rd8(m, a0++) == 0u)        /* 0x0161D0 */
                    break;
            } else {
                if (rd8(m, a0) == 0u && rd8(m, a0 - 0x24u) != 0u) /* 0x0161DA-0x0161DE */
                    break;
                a0++;
            }
            if (d5-- == 0u)
                goto out;
        }
        wr16(m, r->a[5] + 0x212u, (uint16_t)((uint16_t)(d7 << 3) - 4u - bx(m, r, 6u))); /* 0x0161EE-0x0161F6 */
        bset(m, a6 + 2u, 0x02u); bset(m, a6 + 1u, 0x01u);
    } else {                                   /* 0x01620C: up */
        d7 = ASR3((uint16_t)(y >> 16) + bx(m, r, 4u));
        d6 = ASR3((uint16_t)(py >> 16));       /* 0x016214 add.w $4(a4),d6 goes to the fraction before the swap */
        if (d6 == d7 || MI(d7, 2u) || PL(d7, 0x1Bu)) /* 0x01621C-0x016228 */
            goto out;
        cols(m, r, a6, &d4, &d5);              /* 0x01622E-0x016250 */
        a0 = cell(r, d7, d4);
        d5 = (uint16_t)(d5 - d4);
        for (;;) {
            if (d5 == 0x1Bu) {                 /* 0x016264 */
                if (rd8(m, a0++) == 0u)        /* 0x01626A */
                    break;
            } else {
                if (rd8(m, a0) == 0u && rd8(m, a0 + 0x24u) != 0u) /* 0x016274-0x016278 */
                    break;
                a0++;
            }
            if (d5-- == 0u)
                goto out;
        }
        wr16(m, r->a[5] + 0x212u, (uint16_t)((uint16_t)(d7 << 3) + 8u - bx(m, r, 4u))); /* 0x016288-0x016290 */
        bset(m, a6 + 2u, 0x01u); bset(m, a6 + 1u, 0x01u);
    }
out:
    restore_5(r, sp0, sv);                     /* 0x0162A0 movem.l (a7)+ ; rts */
    return 0;
}

/* 0x0162A6 (no capture reaches it yet, not counted): screen-edge walls of
 * type 6 into A5+0x210 */
static void h_0162A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7];
    uint32_t sv[5] = { r->d[4], r->d[5], r->d[6], r->d[7], r->a[0] };
    uint32_t a6 = r->a[6], x = rd32(m, a6 + 6u), px = rd32(m, a6 + 0x1Au);
    uint16_t d7, d6;

    save_5(m, r, sv);                          /* 0x0162A6 movem.l d4-d7/a0,-(a7) */
    if (x != px) {
        if (!neg32(x, px)) {
            d7 = ASR3((uint16_t)(x >> 16) + bx(m, r, 2u));
            d6 = ASR3((uint16_t)(px >> 16) + bx(m, r, 2u));
            if (d6 != d7 && PL(d7, 0x26u)) {
                wr16(m, r->a[5] + 0x210u, (uint16_t)(0x12Fu - bx(m, r, 2u)));
                bset(m, a6 + 1u, 0x04u); bset(m, a6 + 1u, 0x02u);
            }
        } else {
            d7 = ASR3((uint16_t)(x >> 16) + bx(m, r, 0u));
            d6 = ASR3((uint16_t)(px >> 16) + bx(m, r, 0u));
            if (d6 != d7 && MI(d7, 2u)) {
                wr16(m, r->a[5] + 0x210u, (uint16_t)(0x10u - bx(m, r, 0u)));
                bset(m, a6 + 1u, 0x08u); bset(m, a6 + 1u, 0x02u);
            }
        }
    }
    restore_5(r, sp0, sv);                     /* 0x01632C movem.l (a7)+ ; rts */
}

/* 0x016330 (no capture reaches it yet, not counted): screen-edge floor and
 * ceiling of type 6 into A5+0x212 */
static void h_016330(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7];
    uint32_t sv[5] = { r->d[4], r->d[5], r->d[6], r->d[7], r->a[0] };
    uint32_t a6 = r->a[6], y = rd32(m, a6 + 0x0Au), py = rd32(m, a6 + 0x1Eu);
    uint16_t d7, d6;

    save_5(m, r, sv);                          /* 0x016330 movem.l d4-d7/a0,-(a7) */
    if (y != py) {
        if (!neg32(y, py)) {
            d7 = ASR3((uint16_t)(y >> 16) + bx(m, r, 6u) + 3u);
            d6 = ASR3((uint16_t)(py >> 16) + bx(m, r, 6u) + 2u);
            if (d6 != d7 && PL(d7, 0x1Bu)) {
                wr16(m, r->a[5] + 0x212u, (uint16_t)(0xD8u - 4u - bx(m, r, 6u)));
                bset(m, a6 + 2u, 0x02u); bset(m, a6 + 1u, 0x01u);
            }
        } else {
            d7 = ASR3((uint16_t)(y >> 16) + bx(m, r, 4u));
            d6 = ASR3((uint16_t)(py >> 16));   /* same quirk as 0x016214 */
            if (d6 != d7 && MI(d7, 2u)) {
                wr16(m, r->a[5] + 0x212u, (uint16_t)(0x10u - bx(m, r, 4u)));
                bset(m, a6 + 2u, 0x01u); bset(m, a6 + 1u, 0x01u);
            }
        }
    }
    restore_5(r, sp0, sv);                     /* 0x0163C2 movem.l (a7)+ ; rts */
}

static void spare(const f3mem_t *m, const f3regs_t *r, int y)
{
    uint32_t a6 = r->a[6];

    if (rd8(m, a6 + 1u) & 0x02u)               /* btst #1,$1(a6) */
        wr16(m, a6 + 6u, rd16(m, r->a[5] + 0x210u));
    if (y && (rd8(m, a6 + 1u) & 0x01u))        /* btst #0,$1(a6) */
        wr16(m, a6 + 0x0Au, rd16(m, r->a[5] + 0x212u));
}

#define CALL(f, ret) do { push_long(m, r, (ret)); f(m, r); } while (0)

/* movem.l d3-d7/a0-a1/a6,-(a7) at the edge handlers 0x01577A / 0x015A0C:
 * eight longs, lowest register at the lowest address. */
static void save_h8(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sv[8] = { r->d[3], r->d[4], r->d[5], r->d[6],
                             r->d[7], r->a[0], r->a[1], r->a[6] };
    uint32_t sp = r->a[7] - 32u;
    int i;

    for (i = 0; i < 8; i++)
        wr32(m, sp + 4u * (uint32_t)i, sv[i]);
    r->a[7] = sp;
}

/* ROM 0x015134: type 5: only the screen edges, by the direction D5 */
int Bb_015134(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint32_t h = rd32(m, 0x0001515Eu + SX(r->d[5]) * 4u); /* jmp ([$1515e,pc,d5.w*4]) */
    uint16_t d7;

    if (h != 0x00015A0Cu && h != 0x0001577Au)
        return -1;
    save_h8(m, r);                         /* 0x015A0C/0x01577A movem.l d3-d7/a0-a1/a6,-(a7) */
    if (h == 0x00015A0Cu) {                /* ROM 0x015A0C: left screen edge */
        d7 = (uint16_t)(rd16(m, a6 + 6u) - 1u + bx(m, r, 0u));
        if (MI(d7, 8u)) {
            wr16(m, a6 + 6u, rd16(m, a6 + 0x1Au));
            wr16(m, a6 + 8u, 0xFFFFu);
            bset(m, a6 + 1u, 0x08u); bset(m, a6 + 1u, 0x02u);
        }
    } else if (h == 0x0001577Au) {         /* ROM 0x01577A: right screen edge */
        d7 = (uint16_t)(rd16(m, a6 + 6u) + 1u + bx(m, r, 2u));
        if (PL(d7, 0x130u)) {
            wr16(m, a6 + 6u, rd16(m, a6 + 0x1Au));
            wr16(m, a6 + 8u, 0xFFFFu);
            bset(m, a6 + 1u, 0x04u); bset(m, a6 + 1u, 0x02u);
        }
    }
    r->a[7] += 32u;                            /* 0x0157A6/0x015A36 movem.l (a7)+ */
    r->a[7] += 4u;                             /* rts */
    return 0;
}

int Bb_0150E4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], t;
    uint16_t st;

    r->d[3] = rd8(m, a6 + 0x19u);              /* 0x0150E4 moveq #0 ; move.b $19(a6),d3 */
    r->a[4] = 0x0001663Eu + r->d[3] * 8u;      /* 0x0150EA lea $1663e(d3.w*8),a4 */
    r->d[5] = (rd32(m, a6 + 6u) & 0xFFFF0000u) | (neg32(rd32(m, a6 + 6u), rd32(m, a6 + 0x1Au)) ? 0xFFFFu : 0u); /* 0x0150F2-0x0150FC */
    r->d[6] = (rd32(m, a6 + 0x0Au) & 0xFFFF0000u) | (neg32(rd32(m, a6 + 0x0Au), rd32(m, a6 + 0x1Eu)) ? 0xFFFFu : 0u); /* 0x0150FE-0x015108 */
    st = rd16(m, a6 + 0x16u);                  /* 0x01510A */
    r->d[3] = st;
    t = rd32(m, 0x00015114u + SX(st) * 4u);    /* 0x01510E jmp ([$15114,pc,d3.w*4]) */
    switch (t) {
    case 0x00015AECu:                          /* ROM 0x015AEC: type 0 */
        CALL(Bb_015FD4, 0x00015AF0u);
        CALL(Bb_016152, 0x00015AF4u);
        spare(m, r, 1);
        break;
    case 0x00015AD2u: Bb_015AD2(m, r); return 0; /* type 1 (bb_015AD2.c); its rts is ours */
    case 0x00015ADCu:                          /* ROM 0x015ADC: type 2 */
        CALL(Bb_015C7A, 0x00015AE0u);
        break;
    case 0x00015AE2u: Bb_015AE2(m, r); return 0; /* type 3 (bb_015AE2.c) */
    case 0x00015B38u:                          /* ROM 0x015B38: type 4 */
        CALL(Bb_0163C6, 0x00015B3Cu);
        break;
    case 0x00015134u: return Bb_015134(m, r); /* type 5: its rts is ours */
    case 0x00015B12u:                          /* 0x015B12 (no capture reaches it yet, not counted): type 6 */
        push_long(m, r, 0x00015B16u); h_0162A6(m, r);
        push_long(m, r, 0x00015B1Au); h_016330(m, r);
        spare(m, r, 1);
        break;
    case 0x00015B3Eu:                          /* 0x015B3E (no capture reaches it yet, not counted): type 7 */
        CALL(h_015B56, 0x00015B42u);
        push_long(m, r, 0x00015B46u); h_0162A6(m, r);
        spare(m, r, 0);
        break;
    default:
        return -1;
    }
    r->a[7] += 4u;                             /* rts of the type handler */
    return 0;
}
