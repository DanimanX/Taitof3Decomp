/* ROM 0x0C62E0: plot one decoded sprite row-run into line RAM.
 *
 * The object at A4 holds a source list and a line-RAM base:
 *   +0x04 line RAM base      +0x20 x        +0x22 y      +0x24 signed row budget
 *   +0x02 mode byte (1 = forward, 0xFF = backward, see below)
 *   +0x2C source pointer     +0x30 running source pointer
 * d2 = ($24 < 0) ? 0xFF : 1 is the direction; when it differs from +0x02 the
 * running pointer is reloaded from *(+0x2C) and +0x2C advances by 4.
 * Forward: x += 0x15, y -= 1, +0x20 += 1, +0x24 -= 0x10, src = *(src)++.
 * Backward: x -= 2, y -= 1, +0x20 -= 1, +0x24 += 0x10, src = *(--src).
 *
 *   0C62E0  move.w $20(a4),d0 ; move.w $22(a4),d1 ; tst.w $24(a4) ; smi.b d2
 *   0C62EE  add.b d2,d2 ; addq.b #1,d2 ; cmp.b $2(a4),d2 ; beq 0C6308
 *   0C62F8  move.b d2,$2(a4) ; $30(a4) = *(a0 = $2C(a4))++ [$2C = a0+4]
 *   0C6308  tst.w $24(a4) ; bmi 0C632E (backward) else forward 0C6310
 *   0C632A/0C6346  bra.w 0C63B4
 *
 * 0C63B4 plots 17 row-words (d2 = 0x10, dbra) into line RAM at
 * A4+0x04 + ((d0 & 0x3F) << 2) with bits 12..8 = d1 & 0x1F (bfins d1,d0{19:5}),
 * so a row is 0x100 bytes apart:
 *   0C63C8  bfins d1,d0{19:5}
 *   0C63CC  d3.w = word[src++] ; btst #$d,d3 (bit 13 of the word)
 *   0C63D4  no:  swap d3, d1 += 1, d3.w = word[src++], long[dst] = d3
 *   0C63E8  yes: run-length command: d3.w = len, d2 -= len-1, pattern index
 *           (cmd>>8)&0x1C selects one of the eight handlers at 0x0C642A,
 *           which set d4 (pattern) and d5 (value, optionally from the data)
 *           and then fall into the "add" tail 0C640C (d5 += d4 per row) or
 *           the "xor" tail 0C641E (d5 ^= d4 per row) writing len rows.
 * D5 and A3 are saved and restored; A0 ends at the line base, A1 past the run.
 */
#include "ea_auto.h"

#define W(x) ((uint16_t)(x))
#define SETW(x, w) ((x) = ((x) & 0xFFFF0000u) | (uint32_t)(uint16_t)(w))

/* bfins d1,d0{19:5}: data-register destination counts from bit 31, so offset
 * 19 is bit 12 and the 5 bits land in 12..8. */
static void bf_ins(uint32_t *d0, uint32_t d1)
{
    *d0 = (*d0 & ~0x00001F00u) | ((d1 & 0x1Fu) << 8);
}

/* write a long at dst + (int16)d0 */
static void put_long(const f3mem_t *m, uint32_t a0, uint32_t d0, uint32_t v)
{
    wr32(m, a0 + (uint32_t)(int32_t)(int16_t)W(d0), v);
}

/* The two run tails. d3w is the still-to-do count as dbra keeps it. */
static void tail_add(const f3mem_t *m, uint32_t a0, uint32_t *d0, uint16_t *d1w,
                     uint16_t d3w_in, uint16_t d4w, uint32_t d5, uint16_t *d3w)
{
    uint16_t d1 = *d1w;
    uint16_t d3 = d3w_in;

    SETW(*d0, *d0);                                /* keep d0's word */
    d1 = (uint16_t)(d1 + 1u);                      /* 0C640C addq.w #$1,d1 */
    put_long(m, a0, *d0, d5);                      /* 0C640E move.l d5,(a0,d0.w) */
    for (;;) {
        int eq;
        d3 = (uint16_t)(d3 - 1u);                  /* 0C6412 dbra d3,$c6406 */
        eq = (d3 == 0xFFFFu);
        if (eq) break;
        d5 = (d5 & 0xFFFF0000u) | (uint32_t)(uint16_t)(W(d5) + d4w); /* 0C6406 add.w d4,d5 */
        bf_ins(d0, (uint32_t)d1);                  /* 0C6408 */
        d1 = (uint16_t)(d1 + 1u);                  /* 0C640C */
        put_long(m, a0, *d0, d5);                  /* 0C640E */
    }
    *d1w = d1;
    *d3w = d3;
}

static void tail_xor(const f3mem_t *m, uint32_t a0, uint32_t *d0, uint16_t *d1w,
                     uint16_t d3w_in, uint16_t d4w, uint32_t d5, uint16_t *d3w)
{
    uint16_t d1 = *d1w;
    uint16_t d3 = d3w_in;

    d1 = (uint16_t)(d1 + 1u);                      /* 0C641E addq.w #$1,d1 */
    put_long(m, a0, *d0, d5);                      /* 0C6420 move.l d5,(a0,d0.w) */
    for (;;) {
        d3 = (uint16_t)(d3 - 1u);                  /* 0C6424 dbra d3,$c6418 */
        if (d3 == 0xFFFFu) break;
        d5 = (d5 & 0xFFFF0000u) | (uint32_t)(uint16_t)(W(d5) ^ d4w); /* 0C6418 eor.w d4,d5 */
        bf_ins(d0, (uint32_t)d1);                  /* 0C641A */
        d1 = (uint16_t)(d1 + 1u);                  /* 0C641E */
        put_long(m, a0, *d0, d5);                  /* 0C6420 */
    }
    *d1w = d1;
    *d3w = d3;
}

int Ea_0C62E0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t sp0 = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3], d4 = r->d[4], d5 = r->d[5];
    uint32_t a0, a1, a2, a3 = r->a[3];
    uint16_t d1w, d2w, d3w;

    /* 0C62E0 move.w $20(a4),d0 ; 0C62E4 move.w $22(a4),d1 */
    SETW(d0, rd16(m, a4 + 0x20u));
    SETW(d1, rd16(m, a4 + 0x22u));

    /* 0C62E8 tst.w $24(a4) ; 0C62EC smi.b d2 ; 0C62EE add.b d2,d2 ; 0C62F0 addq.b #1 */
    d2 = (d2 & 0xFFFFFF00u) | (uint32_t)(uint8_t)(((int16_t)rd16(m, a4 + 0x24u) < 0) ? 0xFFu : 0x00u);
    d2 = (d2 & 0xFFFFFF00u) | (uint32_t)(uint8_t)((uint8_t)d2 + (uint8_t)d2);
    d2 = (d2 & 0xFFFFFF00u) | (uint32_t)(uint8_t)((uint8_t)d2 + 1u);

    /* 0C62F2 cmp.b $2(a4),d2 ; beq 0C6308 */
    if (rd8(m, a4 + 2u) != (uint8_t)d2) {
        wr8(m, a4 + 2u, (uint8_t)d2);              /* 0C62F8 move.b d2,$2(a4) */
        a0 = rd32(m, a4 + 0x2Cu);                  /* 0C62FC movea.l $2c(a4),a0 */
        wr32(m, a4 + 0x30u, rd32(m, a0));          /* 0C6300 move.l (a0)+,$30(a4) */
        a0 += 4u;
        wr32(m, a4 + 0x2Cu, a0);                   /* 0C6304 move.l a0,$2c(a4) */
    }

    /* 0C6308 tst.w $24(a4) ; 0C630C bmi.w 0C632E */
    if ((int16_t)rd16(m, a4 + 0x24u) >= 0) {
        /* 0C6310 movea.l $30(a4),a0 ; 0C6314 movea.l (a0)+,a1 ; 0C6316 */
        a0 = rd32(m, a4 + 0x30u);
        a1 = rd32(m, a0);
        a0 += 4u;
        wr32(m, a4 + 0x30u, a0);
        SETW(d0, W(d0) + 0x15u);                   /* 0C631A addi.w #$15,d0 */
        SETW(d1, W(d1) - 1u);                      /* 0C631E subq.w #$1,d1 */
        wr16(m, a4 + 0x20u, (uint16_t)(rd16(m, a4 + 0x20u) + 1u)); /* 0C6320 */
        wr16(m, a4 + 0x24u, (uint16_t)(rd16(m, a4 + 0x24u) - 0x10u)); /* 0C6324 */
    } else {
        /* 0C632E movea.l $30(a4),a0 ; 0C6332 movea.l -(a0),a1 ; 0C6334 */
        a0 = rd32(m, a4 + 0x30u) - 4u;
        a1 = rd32(m, a0);
        wr32(m, a4 + 0x30u, a0);
        SETW(d0, W(d0) - 2u);                      /* 0C6338 subq.w #$2,d0 */
        SETW(d1, W(d1) - 1u);                      /* 0C633A subq.w #$1,d1 */
        wr16(m, a4 + 0x20u, (uint16_t)(rd16(m, a4 + 0x20u) - 1u)); /* 0C633C */
        wr16(m, a4 + 0x24u, (uint16_t)(rd16(m, a4 + 0x24u) + 0x10u)); /* 0C6340 */
    }

    /* ---- 0C63B4 the row-run plotter ---------------------------------- */
    wr32(m, sp0 - 8u, d5);                         /* 0C63B4 movem.l d5/a3,-(a7) */
    wr32(m, sp0 - 4u, a3);
    a0 = rd32(m, a4 + 4u);                         /* 0C63B8 movea.l $4(a4),a0 */
    a2 = 0x000C642Au;                              /* 0C63BC lea.l $c642a(pc),a2 */
    SETW(d0, W(d0) & 0x003Fu);                     /* 0C63C0 andi.w #$3f,d0 */
    SETW(d0, (uint16_t)(W(d0) << 2));              /* 0C63C4 lsl.w #$2,d0 */
    SETW(d2, 0x0010u);                             /* 0C63C6 moveq #$10,d2 */

    d1w = W(d1);
    d2w = W(d2);
    for (;;) {
        bf_ins(&d0, (uint32_t)d1w);                /* 0C63C8 */
        SETW(d3, rd16(m, a1));                     /* 0C63CC move.w (a1)+,d3 */
        a1 += 2u;
        if ((W(d3) & 0x2000u) == 0u) {
            /* 0C63D4 swap d3 ; 0C63D6 addq.w #$1,d1 ; 0C63D8 move.w (a1)+,d3 */
            uint16_t hi = W(d3);
            d1w = (uint16_t)(d1w + 1u);
            SETW(d3, rd16(m, a1));
            a1 += 2u;
            d3 = ((uint32_t)hi << 16) | W(d3);
            put_long(m, a0, d0, d3);               /* 0C63DA move.l d3,(a0,d0.w) */
        } else {
            uint16_t idx;
            /* 0C63E8 move.w d3,d4 ; 0C63EA andi.w #$ff,d3 ; 0C63EE subq.w #$1,d3 */
            SETW(d4, W(d3));
            SETW(d3, W(d3) & 0x00FFu);
            SETW(d3, (uint16_t)(W(d3) - 1u));
            d3w = W(d3);
            /* 0C63F0 sub.w d3,d2 ; 0C63F2 lsr.w #$8,d4 ; 0C63F4 andi.w #$1c,d4 */
            d2w = (uint16_t)(d2w - d3w);
            SETW(d4, (uint16_t)(W(d4) >> 8));
            SETW(d4, W(d4) & 0x001Cu);
            /* 0C63F8 movea.l (a2,d4.w),a3 : the eight handlers at 0x0C642A */
            a3 = rd32(m, 0x000C642Au + (uint32_t)W(d4));
            switch (W(d4)) {
            case 0x00:                             /* 0C644A: d5 = 0, d4 = 0, add tail */
                d5 = 0u;
                d4 = 0u;
                tail_add(m, a0, &d0, &d1w, d3w, W(d4), d5, &d3w);
                break;
            case 0x04:                             /* 0C6472: d4 = word, d5 = long, xor tail */
                SETW(d4, rd16(m, a1));
                a1 += 2u;
                d5 = rd32(m, a1);
                a1 += 4u;
                tail_xor(m, a0, &d0, &d1w, d3w, W(d4), d5, &d3w);
                break;
            case 0x08:                             /* 0C6452: d5 = long, d4 = 0 */
            case 0x0C:
                d5 = rd32(m, a1);
                a1 += 4u;
                d4 = 0u;
                tail_add(m, a0, &d0, &d1w, d3w, W(d4), d5, &d3w);
                break;
            case 0x10:                             /* 0C645A: d5 = long, d4 = 1 */
                d5 = rd32(m, a1);
                a1 += 4u;
                d4 = 1u;
                tail_add(m, a0, &d0, &d1w, d3w, W(d4), d5, &d3w);
                break;
            case 0x14:                             /* 0C6462: d5 = long, d4 = -1 */
                d5 = rd32(m, a1);
                a1 += 4u;
                d4 = 0xFFFFFFFFu;
                tail_add(m, a0, &d0, &d1w, d3w, W(d4), d5, &d3w);
                break;
            default:                               /* 0C646A (0x18, 0x1C): d4 = word, d5 = long */
                SETW(d4, rd16(m, a1));
                a1 += 2u;
                d5 = rd32(m, a1);
                a1 += 4u;
                tail_add(m, a0, &d0, &d1w, d3w, W(d4), d5, &d3w);
                break;
            }
            (void)idx;
            SETW(d3, d3w);
        }
        /* 0C63DE dbra d2,$c63c8 */
        d2w = (uint16_t)(d2w - 1u);
        if (d2w == 0xFFFFu) break;
    }

    SETW(d2, d2w);
    d5 = rd32(m, sp0 - 8u);                        /* 0C63E2 movem.l (a7)+,d5/a3 */
    a3 = rd32(m, sp0 - 4u);

    r->d[0] = d0;
    r->d[1] = (d1 & 0xFFFF0000u) | (uint32_t)d1w;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = a3;
    r->a[7] = sp0 + 4u;                            /* 0C63E6 rts */
    return 0;
}
