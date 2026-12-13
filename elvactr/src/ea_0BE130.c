/* ROM 0x0BE130: load a set of level/object templates chosen by the clamped
 * selector A5-0x6104 (clamped into 0..9 by 0x0C5778). D7
 * keeps the selector; every non-negative (word) entry of the 0x0BE1B6 pointer
 * table is copied into a 0x20-byte slot of the 0x41D964 record pool (allocated
 * by 0x0BE090: rotating id A5-0x6108 & 0xF, count A5-0x6106, pointer table
 * 0x41D924), and the remaining entries of the 0x0BE1D6 table only set the
 * "needed" bit at A5-0x84E. D0 ends as that remaining count. */
#include "ea_auto.h"

/* .b/.w writes to a data register keep the upper bits. */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

static uint32_t s16(uint16_t w)
{
    return (uint32_t)(int32_t)(int16_t)w;
}

/* 0x0C5778: clamp the selector A5-0x6104 into the signed range {0, 9}:
 * the cmp2's d16(pc) is based on its displacement word 0x0C5780, so the
 * bounds pair is {0, 9} at 0x0C5774/0x0C5776; a disassembler's $c5772 is 2 too low.
 * Inside D0 is kept; outside it becomes 0xC5776 (9) above 0, 0xC5774 (0) below. */
static void h_0C5778(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = wset(r->d[0], rd16(m, a5 - 0x6104u)); /* 0x0C5778 */
    int16_t lo = (int16_t)rd16(m, 0x000C5774u);
    int16_t hi = (int16_t)rd16(m, 0x000C5776u);

    /* 0x0C577C cmp2.w $c5774(pc),d0 ; 0x0C5782 bcc.b $c5794 */
    if ((int16_t)(uint16_t)d0 < lo || (int16_t)(uint16_t)d0 > hi) {
        if ((int16_t)(uint16_t)d0 > (int16_t)rd16(m, 0x000C5774u))
            d0 = wset(d0, rd16(m, 0x000C5776u)); /* 0x0C5790 */
        else
            d0 = wset(d0, rd16(m, 0x000C5774u)); /* 0x0C578A */
    }
    r->d[0] = d0;
}

/* 0x0BE090: find a free slot in the 0x41D964 pool (rotating start id
 * A5-0x6108, 16 tries), stamp the id, bump the count A5-0x6106 and publish the
 * slot in the pointer table 0x41D924. Returns the slot, or 0 when full.
 * D0-D2/A0/A1 are saved by the ROM, so only the caller's slot changes. */
static uint32_t h_0BE090(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x0041D964u;                   /* 0x0BE094 lea.l $41d964.l,a0 */
    uint32_t d0 = rd16(m, 0x0041D922u);          /* 0x0BE09A move.w $41d922.l,d0 */
    uint32_t d1 = 0x000Fu;                       /* 0x0BE0A0 moveq #$f,d1 */
    uint32_t d2, n;

    for (;;) {
        d0 = (uint16_t)(d0 + 1u) & 0x000Fu;      /* 0x0BE0A2/0x0BE0A4 */
        d2 = (uint16_t)(d0 << 5);                /* 0x0BE0A8/0x0BE0AA */
        if (rd8(m, a0 + d2) == 0u)               /* 0x0BE0AC tst.b ; beq.b $be0c0 */
            break;
        d1 = (uint16_t)(d1 - 1u);                /* 0x0BE0B2 dbra d1,$be0a2 */
        if ((uint16_t)d1 == 0xFFFFu)
            return 0u;                           /* 0x0BE0B6 clr.l $18(a7) */
    }
    a0 += d2;                                    /* 0x0BE0C0 adda.w d2,a0 */
    wr16(m, 0x0041D922u, (uint16_t)d0);          /* 0x0BE0C2 */
    n = (uint16_t)(rd16(m, 0x0041D920u) + 1u);   /* 0x0BE0C8 addq.w #1 */
    wr16(m, 0x0041D920u, n);
    wr32(m, 0x0041D924u + s16((uint16_t)n) * 4u, a0); /* 0x0BE0D4/0x0BE0DA */
    (void)r;
    return a0;                                   /* 0x0BE0DE move.l a0,$18(a7) */
}

int Ea_0BE130(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0, d7, a0, a1 = r->a[1];

    h_0C5778(m, r);                              /* 0x0BE130 jsr $c5778.l */
    d0 = r->d[0];
    d7 = wset(r->d[7], (uint16_t)d0);            /* 0x0BE136 move.w d0,d7 */
    r->d[7] = d7;
    a0 = rd32(m, 0x000BE1B6u + s16((uint16_t)d0) * 4u); /* 0x0BE138 */

    /* 0x0BE140 bra.b $be194 ; 0x0BE194 tst.w (a0) ; bpl.b $be142 */
    while ((int16_t)rd16(m, a0) >= 0) {
        a1 = h_0BE090(m, r);                     /* 0x0BE142/0x0BE144 */
        if (a1 == 0u)                            /* 0x0BE14A beq.b $be198 */
            break;
        wr16(m, a1, 0xFFFFu);                    /* 0x0BE14C move.w #$ffff,(a1) */
        wr32(m, a1 + 0x12u, rd32(m, a0));        /* 0x0BE150 move.l (a0),$12(a1) */
        wr32(m, a1 + 0x04u, rd32(m, a0 + 4u));   /* 0x0BE154 */
        wr16(m, a1 + 0x0Au, rd16(m, a0 + 8u));   /* 0x0BE15A */
        wr16(m, a1 + 0x0Cu, rd16(m, a0 + 0xAu)); /* 0x0BE160 */
        d0 = rd8(m, a0 + 0xCu);                  /* 0x0BE166/0x0BE168 moveq ; move.b */
        wr16(m, a1 + 0x02u, (uint16_t)d0);       /* 0x0BE16C */
        wr8(m, a1 + 0x1Eu, rd8(m, a0 + 0xDu));   /* 0x0BE170 move.b $d(a0),$1e(a1) */
        d0 = rd8(m, a0 + 0xEu);                  /* 0x0BE176/0x0BE178 moveq ; move.b */
        wr16(m, a1 + 0x08u, (uint16_t)d0);       /* 0x0BE17C */
        d0 = wset(d0, (uint16_t)((d0 & 0xFF00u) | rd8(m, a0 + 0xFu))); /* 0x0BE180 */
        wr16(m, a1 + 0x16u, (uint16_t)d0);       /* 0x0BE184 */
        wr16(m, a1 + 0x10u, 0u);                 /* 0x0BE188 clr.w $10(a1) */
        wr32(m, a1 + 0x18u, 0u);                 /* 0x0BE18C clr.l $18(a1) */
        a0 += 0x10u;                             /* 0x0BE190 lea.l $10(a0),a0 */
    }

    /* 0x0BE198 lea.l $be1d6(pc),a0 ; 0x0BE19C movea.l (a0,d7.w*4),a0 */
    a0 = rd32(m, 0x000BE1D6u + s16((uint16_t)d7) * 4u);
    d0 = 0u;                                     /* 0x0BE1A0 moveq #$0,d0 */
    while ((int16_t)rd16(m, a0) >= 0) {          /* 0x0BE1B0 tst.w ; bpl.b $be1a4 */
        /* 0x0BE1A4 bfset -$84e(a5){D0:D1}: extension 0x0801 is the register
         * form (bit 11), so the offset is D0 (0,1,2,... one bit per remaining
         * entry) and the width is 1 - NOT the {0:1} capstone prints. */
        uint32_t bit = d0;

        wr8(m, a5 - 0x84Eu + (bit >> 3), (uint8_t)(rd8(m, a5 - 0x84Eu + (bit >> 3)) |
                                                    (uint8_t)(0x80u >> (bit & 7u))));
        a0 += 0x10u;                             /* 0x0BE1AA */
        d0 += 1u;                                /* 0x0BE1AE addq.l #$1,d0 */
    }
    r->d[0] = d0;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                               /* 0x0BE1B4 rts */
    return 0;
}
