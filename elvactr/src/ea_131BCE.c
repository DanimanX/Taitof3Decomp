/* ROM 0x131BCE: loop increment/test of the elevator slot spawer whose body
 * sits at 0x131AF4.  It raises the height bias in D6.w by 0x10, steps the
 * outer counter D7.w (dbra) and, while the counter has not run out, jumps back
 * into the body: each pass picks one of three cell words out of the table at
 * 0x131BD8 (a.k.a. word[a0 + word[a5+0x34F2]*2], then step a5+0x34F2 down) and
 * fills the first free 0x20-byte record of the 160 at A5-0x4F70 (0x403090)
 * with a randomised motion record.  If all 160 records are busy the body
 * returns straight away through its own rts at 0x131BCC without ever reaching
 * 0x131BCE again; when D7.w finally expires the routine leaves by the rts at
 * 0x131BD6.
 *
 *   131BCE  addi.w #$10,D6        ; 131BD2  dbra D7,$131AF4
 *   131BD6  rts
 *
 * Body (0x131AF4):
 *   131AF4  move.w $34F2(A5),D0 ; bpl 0x131B36
 *   131AFC  move.w #1,(A0) ; move.w #2,$2(A0) ; move.w #3,$4(A0)
 *   131B0C  jsr 0x1338 (rng) ; andi.w #3,D0 ; A2 = tbl[D0.w*4] ; jsr (A2)
 *   131B1C  jsr 0x1338 (rng) ; andi.w #3,D0 ; A2 = tbl[D0.w*4] ; jsr (A2)
 *   131B2C  move.w #2,$34F2(A5) ; move.w #2,D0
 *   131B36  move.w (A0,D0.w*2),D3 ; subq.w #1,$34F2(A5)
 *   131B3E  A2 = A5-0x4F70 ; D2 = 0x20 ; D1.w = 0x9F
 *   131B48  tst.w (A2) ; bne 0x131BC6 (busy: A2 += D2, dbra D1)
 *   131B4E  move.w D3,(A2) and five rng draws filling $2,$4,$6,$8,$C,$10,$14
 *   131BC2  bra.w 0x131BCE
 *   131BC6  adda.l D2,A2 ; 131BC8 dbra D1,0x131B48 ; 131BCC rts
 *
 * Everything is deterministic from Work RAM: the rng at 0x1338 keeps its
 * 32-bit state at A5-0x785E (0x4007A2).  A0, A1, A4, A5, D4 and D5 come out
 * of the body untouched; D0, D1, D2, D3, D6, D7 and A2 are left as the ROM
 * leaves them on either exit.  A7 ends at entry SP+4 (the rts). */
#include <stdint.h>
#include "ea_auto.h"

/* 0x001338: the shared 32-bit LCG.  D0 = swap.l(mul7(state)+5), state is the
 * long at A5-0x785E; only D0 changes (muls.l #7,D0 is the 32-bit form). */
static uint32_t ea_131bce_rng(const f3mem_t *m, uint32_t a5)
{
    uint32_t d0 = rd32(m, a5 - 0x785Eu);      /* 0x001338 move.l -$785e(a5),d0 */
    d0 = d0 * 7u + 5u;                        /* 0x00133C muls.l #7 / 0x001344 addq.l #5 */
    wr32(m, a5 - 0x785Eu, d0);                /* 0x001346 move.l d0,-$785e(a5) */
    return (d0 << 16) | (d0 >> 16);           /* 0x00134A swap d0 */
}

/* 0x001BD6/0x001BE8/0x001BF4/0x001C04: the four-entry long table at 0x001BD8,
 * indexed by rng&3 and called with A0 on the cell base 0x40B4F4.  Entry 0 is a
 * bare rts; the other three swap two of the first three words of the cell and
 * leave the word they read first in D0.w (D0's high half is untouched). */
static void ea_131bce_cell(uint32_t kind, const f3mem_t *m, uint32_t a0, uint32_t *d0)
{
    uint16_t v;

    switch (kind) {
    case 0u:                                  /* 0x001BD6 rts: no-op */
        break;
    case 1u:                                  /* 0x001BE8: swap words 0 and 2 */
        v = rd16(m, a0 + 2u);
        wr16(m, a0 + 2u, rd16(m, a0));
        wr16(m, a0, v);
        *d0 = (*d0 & 0xFFFF0000u) | v;
        break;
    case 2u:                                  /* 0x001BF4: swap words 2 and 4 */
        v = rd16(m, a0 + 4u);
        wr16(m, a0 + 4u, rd16(m, a0 + 2u));
        wr16(m, a0 + 2u, v);
        *d0 = (*d0 & 0xFFFF0000u) | v;
        break;
    default:                                  /* 0x001C04: swap words 0 and 4 */
        v = rd16(m, a0);
        wr16(m, a0, rd16(m, a0 + 4u));
        wr16(m, a0 + 4u, v);
        *d0 = (*d0 & 0xFFFF0000u) | v;
        break;
    }
}

int Ea_131BCE(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];               /* 0x00408000 */
    const uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d5 = r->d[5], d6 = r->d[6], d7 = r->d[7];
    const uint32_t a0 = r->a[0];               /* 0x40B4F4, the 3-word cell */
    const uint32_t a1 = r->a[1];               /* 0x00131BD8, the handler table */
    uint32_t a2 = r->a[2];

    for (;;) {
        /* 0x001BCE addi.w #$10,D6 */
        d6 = (d6 & 0xFFFF0000u) | (((d6 & 0xFFFFu) + 0x10u) & 0xFFFFu);

        /* 0x001BD2 dbra D7,$131AF4: decrement, branch unless it hit -1 */
        {
            uint16_t n = (uint16_t)(((d7 & 0xFFFFu) - 1u) & 0xFFFFu);
            d7 = (d7 & 0xFFFF0000u) | n;
            if (n == 0xFFFFu)
                break;                         /* 0x001BD6 rts */
        }

        /* 0x001AF4 move.w $34F2(A5),D0 ; 0x001AF8 bpl.w $131B36 */
        d0 = (d0 & 0xFFFF0000u) | rd16(m, a5 + 0x34F2u);
        if ((int16_t)(d0 & 0xFFFFu) < 0) {
            /* 0x001AFC..0x001B0A: reseed the three cell words 1,2,3 */
            wr16(m, a0, 1u);
            wr16(m, a0 + 2u, 2u);
            wr16(m, a0 + 4u, 3u);

            /* 0x001B0C..0x001B1A: rng&3 selects and runs a cell shuffle */
            d0 = ea_131bce_rng(m, a5);
            d0 = d0 & 3u;                      /* 0x001B12 andi.w #3 */
            a2 = rd32(m, a1 + 4u * d0);        /* 0x001B16 movea.l (A1,D0.w*4),A2 */
            ea_131bce_cell(d0, m, a0, &d0);    /* 0x001B1A jsr (A2) */

            /* 0x001B1C..0x001B2A: second independent draw */
            d0 = ea_131bce_rng(m, a5);
            d0 = d0 & 3u;                      /* 0x001B22 andi.w #3 */
            a2 = rd32(m, a1 + 4u * d0);        /* 0x001B26 movea.l (A1,D0.w*4),A2 */
            ea_131bce_cell(d0, m, a0, &d0);    /* 0x001B2A jsr (A2) */

            wr16(m, a5 + 0x34F2u, 2u);         /* 0x001B2C move.w #2,$34F2(a5) */
            d0 = (d0 & 0xFFFF0000u) | 2u;      /* 0x001B32 move.w #2,D0 */
        }

        /* 0x001B36 move.w (A0,D0.w*2),D3 (word index, sign extended, scale 1) */
        d3 = (d3 & 0xFFFF0000u) |
             rd16(m, a0 + (uint32_t)((int32_t)(int16_t)(d0 & 0xFFFFu) * 2));

        /* 0x001B3A subq.w #1,$34F2(A5) */
        wr16(m, a5 + 0x34F2u, (uint16_t)((rd16(m, a5 + 0x34F2u) - 1u) & 0xFFFFu));

        /* 0x001B3E..0x001B44 lea -$4f70(A5),A2 ; moveq #$20,D2 ; move.w #$9f,D1 */
        a2 = a5 - 0x4F70u;                     /* 0x00403090, 160 * 0x20 records */
        d2 = 0x20u;
        d1 = (d1 & 0xFFFF0000u) | 0x9Fu;

        /* 0x001B48 tst.w (A2) ; 0x001B4A bne.w $131BC6: hunt a free record */
        for (;;) {
            if (rd16(m, a2) == 0u)
                break;
            /* 0x001BC6 adda.l D2,A2 ; 0x001BC8 dbra D1,$131B48 */
            a2 += d2;
            {
                uint16_t n = (uint16_t)(((d1 & 0xFFFFu) - 1u) & 0xFFFFu);
                d1 = (d1 & 0xFFFF0000u) | n;
                if (n == 0xFFFFu)
                    goto out;                  /* 0x001BCC rts: all busy */
            }
        }

        /* 0x001B4E move.w D3,(A2): fill the record with six rng draws */
        wr16(m, a2, (uint16_t)(d3 & 0xFFFFu));

        d0 = ea_131bce_rng(m, a5);             /* 0x001B50 */
        d0 = d0 & 3u;                          /* 0x001B56 andi.l #3 */
        {   /* 0x001B5C divu.w #2,D0 + 0x001B60 swap D0 -> rem in low word */
            uint16_t q = (uint16_t)((d0 & 0xFFFFu) / 2u);
            uint16_t rem = (uint16_t)((d0 & 0xFFFFu) % 2u);
            d0 = ((uint32_t)q << 16) | rem;
        }
        wr16(m, a2 + 2u, (uint16_t)(d0 & 0xFFFFu)); /* 0x001B62 move.w D0,$2(A2) */

        d0 = ea_131bce_rng(m, a5);             /* 0x001B66 */
        d0 = (d0 & 0xFFFF0000u) | (d0 & 3u);   /* 0x001B6C andi.w #3 */
        wr16(m, a2 + 4u, (uint16_t)(d0 & 0xFFFFu)); /* 0x001B70 */
        wr16(m, a2 + 6u, (uint16_t)(d5 & 0xFFFFu)); /* 0x001B74 move.w D5,$6(A2) */

        d0 = ea_131bce_rng(m, a5);             /* 0x001B78 */
        d0 = (d0 & 0xFFFF0000u) | (d0 & 0x3Fu); /* 0x001B7E andi.w #$3f */
        d0 = (d0 & 0xFFFF0000u) |
             (((d0 & 0xFFFFu) - 0x50u) & 0xFFFFu); /* 0x001B82 subi.w #$50 */
        wr16(m, a2 + 8u, (uint16_t)(d0 & 0xFFFFu)); /* 0x001B86 */

        d0 = ea_131bce_rng(m, a5);             /* 0x001B8A */
        d0 = (d0 & 0xFFFF0000u) | (d0 & 0x0Fu); /* 0x001B90 andi.w #$f */
        d0 = (d0 & 0xFFFF0000u) |
             (((d0 & 0xFFFFu) + (d6 & 0xFFFFu)) & 0xFFFFu); /* 0x001B94 add.w D6,D0 */
        wr16(m, a2 + 0xCu, (uint16_t)(d0 & 0xFFFFu)); /* 0x001B96 */

        d0 = ea_131bce_rng(m, a5);             /* 0x001B9A */
        d0 = (uint32_t)(int32_t)(int16_t)(d0 & 0xFFFFu) << 4; /* 0x001BA0 ext.l / 0x001BA2 lsl.l #4 */
        d0 += 0x180000u;                       /* 0x001BA4 addi.l #$180000 */
        wr32(m, a2 + 0x10u, d0);               /* 0x001BAA */

        d0 = ea_131bce_rng(m, a5);             /* 0x001BAE */
        d0 = (uint32_t)(int32_t)(int16_t)(d0 & 0xFFFFu) << 2; /* 0x001BB4 ext.l / 0x001BB6 lsl.l #2 */
        d0 += 0xFFFC0000u;                     /* 0x001BB8 addi.l #$fffc0000 */
        wr32(m, a2 + 0x14u, d0);               /* 0x001BBE */

        /* 0x001BC2 bra.w $131BCE: next pass */
    }

out:
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[6] = d6;
    r->d[7] = d7;
    r->a[2] = a2;
    r->a[7] = sp + 4u;                         /* the rts pops the return address */
    return 0;
}
