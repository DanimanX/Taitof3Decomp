/* ROM 0x171B08: the operator test mode's "MONITOR TEST" screen task (its entry
 * 0x171B08 sits in the 36-byte test-menu table at 0x174CE4, next to the string
 * "  MONITOR TEST").  It clears both tile planes through 0x006D96, copies the
 * 0x30-long block at 0x174678 to 0x61E200, expands the 15 row heads at
 * 0x174738 to 8 longs each at 0x61E2C0, fades seven 3-component colour groups
 * from the start table at 0x174788 to the end table at 0x1747C0 in 32 steps
 * (15 entries then one blank palette slot) into 0x440000 + D7*4, then loops
 * once per frame: draw board A (0x171878 + 0x1719F2 + 0x171A44) or board B
 * (0x171994 + 0x1719F2 + 0x171AA6) on bit 5 of 0x4000B9, yield through the
 * 0x00150C task switch, until bit 4 of 0x4000B9 or bit 4 / bit 3 of 0x4000B1
 * asks for the exit, which clears the planes once more and returns.
 *
 *   171B08  link.w a6,#$ffec ; movem.l d2-d7/a2-a4,-(a7)
 *   171B10  A2=0x174788  A3=0x1747C0  A4=0x1719F2
 *   171B22  jsr $6d96 (clear) ; 0x174678 -> 0x61E200 (0x30 longs)
 *   171B40  15 row heads 0x174738[D2] -> 0x61E2C0[(D3 + D2*8)*4]
 *   171B68  the seven 32-step colour fades
 *   171C24  board A once, then 0x171C32 jsr $150c    <- segment exit PC
 *   171C38  bra 0x171C6E (the exit tests)
 *   171C3A  jsr $150c                                <- per-frame segment exit PC
 *   171C40  bit 5 of 0x4000B9 flips the boards (counter -$14(a6))
 *   171C6E  exit tests: 0x4000B9 & 0x10, 0x4000B1 & 0x10, 0x4000B1 & 0x08
 *   171C92  jsr $6d96 ; movem.l (a7)+ ; unlk a6 ; rts
 *
 * The routine yields to the kernel at every 0x00150C, so it is captured and
 * translated in segments (elvactr/work/SEGMENT_HOWTO.md): a pair's entry PC is
 * the resume point and its exit PC is the next 0x00150C jsr (0x171C32 or
 * 0x171C3A, reported as the exit PC and not executed).
 *
 * The 0x00150C yield costs the task nothing: it saves SR, rebuilds the jsr
 * frame into the RTE frame the 0x1820 scheduler resumes with, and the task
 * continues on the instruction after the jsr with SR and every register as the
 * jsr left them and the jsr frame consumed.  So a segment that stops at the
 * jsr and the next one that resumes after it agree on SP and on every register,
 * and the yield needs no modelling beyond reporting its PC.
 *
 * 0x171878 and 0x171994 are untranslated and are the static helpers below;
 * 0x006D96, 0x1719F2 (the `jsr (a4)` target: A4 is loaded once at 0x171B1C),
 * 0x171A44 and 0x171AA6 are the verified Ea_ entries of ea_auto.h.
 *
 * Captures (elvactr/work/ram/fn_171B08 = cap_171B08a + cap_171B08b), both
 * injected at the 0x0105B8 object-scan hook from P_play3500, F3_EXITPC=1 and
 * F3_NOIRQ=1 so no pair crosses a frame:
 *   cap_171B08a  171B08 -> 171C32   3 pairs, the whole prologue + fades
 *   cap_171B08b  171C40 -> 171C3A   3 pairs, bit 5 set and the board counter
 *                                   forced 0 so the board B branch runs
 * They cover 0x171B08-0x171C3A and the board B branch.  Not covered by any
 * capture, and translated from the ROM bytes alone: the 0x171C38 `bra`, the
 * board A branch of the 0x171C40 redraw (counter even), the exit tests firing,
 * and the 0x171C92 tail's movem/unlk/rts.  One extra injected run
 * (elvactr/work/ram/cap_171B08d, entry 0x171C38, bit 4 of 0x4000B9 poked) did
 * reach the tail and its Work RAM / tile RAM matched with this code, but the
 * pair's post was taken at 0x171C98, which is not a yield, so it is not a
 * segment and is not part of the checked capture.
 *
 * The fade writes go to palette RAM 0x440000, which the captures do not
 * snapshot (no F3_PAL), so the capture covers the loop structure and the
 * registers it leaves (D7 = 0x2EF: 7 groups of 32 writes plus the two blank
 * slots); the packed-pixel formula itself is read from the ROM bytes. */
#include "ea_auto.h"

/* The 0x171C98 `movem.l (a7)+,d2-d7/a2-a4` tail: postincrement restores the
 * lowest register from the lowest address, mask bit n = Dn (n < 8) or A(n-8). */
static void pop_movem(const f3mem_t *m, f3regs_t *r, uint16_t mask)
{
    int i;

    for (i = 0; i < 15; i++)
        if (mask & (1u << i)) {
            uint32_t v = rd32(m, r->a[7]);
            if (i < 8) r->d[i] = v;
            else       r->a[i - 8] = v;
            r->a[7] += 4u;
        }
}

/* 0x171878: paint board A into the 0x61C000 tile plane.  A cell sits at
 * 0x61C000 + (D3<<7) + 2*D2 and takes its word from the four-word matrices at
 * 0x174774 / 0x17477C, indexed by 2*(D2&1) + 4*(D3&1): the 0x17477C matrix
 * when D3 < 2 and (D2 < 2 or D2 > 0x25), the 0x174774 one otherwise for rows
 * 0..13, and rows 15..28 use 0x17477C only when D3 > 0x1A and (D2 < 2 or
 * D2 > 0x25), with the row parity (D3+1)&1.  Row 14 is its own pass from the
 * two-word table at 0x174784, indexed by 2*(D2&1).
 *
 *   171878  movem.l d2-d3/a2,-(a7) ; a2 = 0x61C000 ; jsr $6d96
 *   171888  rows 0..13  (D3=0..0x0D, D2=0..0x27)
 *   1718F0  row 14      (D3=0x0E, D2=0..0x27)
 *   17191C  rows 15..28 (D3=0x0F..0x1C, D2=0..0x27)
 *   17198C  move.l (a7)+,d2 ; move.l (a7)+,d3 ; movea.l (a7)+,a2 ; rts
 *
 * D2/D3/A2 come back from the pops, so D0/D1/A0/A1 leave on the values of the
 * last cell (rows 15..28 end on D3=0x1C, D2=0x27: D0=0x1D, D1=(0x1C+1)&1=1,
 * A0=2*(0x27&1)=2, A1=(0x1C<<7)+0x27*2=0xE4E). */
static void s_171878(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0, d1, d2, d3, a0, a1, tbl;

    push_movem(m, r, 0x040Cu);                     /* 0x171878 movem.l d2-d3/a2,-(a7) */
    r->a[2] = 0x0061C000u;                         /* 0x17187C movea.l #$61c000,a2 */
    push_long(m, r, 0x00171888u);                  /* 0x171882 jsr $6d96.l */
    Ea_006D96(m, r);

    /* 0x171888..0x1718EE: rows 0..13, 40 cells each */
    d3 = 0u;                                       /* 0x171888 moveq #$0,d3 */
    do {
        d2 = 0u;                                   /* 0x17188A moveq #$0,d2 */
        do {
            /* 0x17188C..0x17189C: 0x17477C only for D3 < 2 with D2 < 2 or
             * D2 > 0x25 (signed compares) */
            d0 = d3 - 2u;
            if ((int32_t)d0 >= 0) {                /* 0x171890 bge $1718C0 */
                tbl = 0x00174774u;
            } else {
                d0 = d2 - 2u;
                if ((int32_t)d0 < 0) {             /* 0x171896 blt $17189E */
                    tbl = 0x0017477Cu;
                } else {
                    d0 = 0x25u;
                    if ((int32_t)d2 <= 0x25)       /* 0x17189C ble $1718C0 */
                        tbl = 0x00174774u;
                    else
                        tbl = 0x0017477Cu;
                }
            }
            d0 = d3 << 7;                          /* 0x17189E/0x1718A0 lsl.l #$7,d0 */
            d1 = d2;
            d1 += d1;                              /* 0x1718A2/0x1718A4 */
            d0 += d1;                              /* 0x1718A6 add.l d1,d0 */
            d1 = 1u;
            d1 &= d2;                              /* 0x1718A8/0x1718AA */
            d1 += d1;                              /* 0x1718AC */
            a0 = d1;                               /* 0x1718AE movea.l d1,a0 */
            d1 = 1u;
            d1 &= d3;                              /* 0x1718B0/0x1718B2 */
            /* 0x1718B4 (0x17477C) / 0x1718D6 (0x174774): base suppressed,
             * word $disp32(A0, D1.l*4) -> (a2, D0.w) */
            wr16(m, r->a[2] + d0, rd16(m, tbl + a0 + d1 * 4u));
            d2++;                                  /* 0x1718E0 addq.l #$1,d2 */
            d0 = 0x28u;                            /* 0x1718E2 moveq #$28,d0 */
        } while ((int32_t)d2 < (int32_t)d0);       /* 0x1718E4/0x1718E6 blt */
        d3++;                                      /* 0x1718E8 addq.l #$1,d3 */
        d0 = 0x0Eu;                                /* 0x1718EA moveq #$e,d0 */
    } while ((int32_t)d3 < (int32_t)d0);           /* 0x1718EC/0x1718EE blt */

    /* 0x1718F0..0x17191A: row 14 from the two-word 0x174784 table.  A0 is
     * left at 2 by the previous pass and this instruction suppresses its base. */
    d3 = 0x0Eu;                                    /* 0x1718F0 moveq #$e,d3 */
    do {
        d2 = 0u;                                   /* 0x1718F2 moveq #$0,d2 */
        do {
            d0 = d3 << 7;                          /* 0x1718F4/0x1718F6 */
            d1 = d2;
            d1 += d1;                              /* 0x1718F8/0x1718FA */
            d0 += d1;                              /* 0x1718FC */
            d1 = 1u;
            d1 &= d2;                              /* 0x1718FE/0x171900 */
            wr16(m, r->a[2] + d0,                  /* 0x171902 $174784(D1.l*2) */
                 rd16(m, 0x00174784u + d1 * 2u));
            d2++;                                  /* 0x17190C addq.l #$1,d2 */
            d0 = 0x28u;                            /* 0x17190E moveq #$28,d0 */
        } while ((int32_t)d2 < (int32_t)d0);       /* 0x171910/0x171912 blt */
        d3++;                                      /* 0x171914 addq.l #$1,d3 */
        d0 = 0x0Fu;                                /* 0x171916 moveq #$f,d0 */
    } while ((int32_t)d3 < (int32_t)d0);           /* 0x171918/0x17191A blt */

    /* 0x17191C..0x17198A: rows 15..28, 0x17477C only for D3 > 0x1A with
     * D2 < 2 or D2 > 0x25, row parity (D3+1)&1 */
    d3 = 0x0Fu;                                    /* 0x17191C moveq #$f,d3 */
    do {
        d2 = 0u;                                   /* 0x17191E moveq #$0,d2 */
        do {
            d0 = 0x1Au;
            if ((int32_t)d3 <= 0x1A) {             /* 0x171924 ble $171958 */
                tbl = 0x00174774u;
            } else {
                d0 = d2 - 2u;
                if ((int32_t)d0 < 0) {             /* 0x17192A blt $171932 */
                    tbl = 0x0017477Cu;
                } else {
                    d0 = 0x25u;
                    if ((int32_t)d2 <= 0x25)       /* 0x171930 ble $171958 */
                        tbl = 0x00174774u;
                    else
                        tbl = 0x0017477Cu;
                }
            }
            d0 = d3 << 7;                          /* 0x171932/0x171934 lsl.l #$7,d0 */
            a1 = d0;                               /* 0x171936 movea.l d0,a1 */
            d0 = d2 + d2;                          /* 0x171938..0x17193C adda.l */
            a1 += d0;
            d1 = 1u + d3;                          /* 0x17193E/0x171940 */
            d0 = 1u;
            d1 &= d0;                              /* 0x171944 and.l d0,d1 */
            d0 &= d2;                              /* 0x171946 and.l d2,d0 */
            d0 += d0;                              /* 0x171948 add.l d0,d0 */
            a0 = d0;                               /* 0x17194A movea.l d0,a0 */
            /* 0x17194C (0x17477C) / 0x171972 (0x174774) -> (a2, A1.w) */
            wr16(m, r->a[2] + a1, rd16(m, tbl + a0 + d1 * 4u));
            d2++;                                  /* 0x17197C addq.l #$1,d2 */
            d0 = 0x28u;                            /* 0x17197E moveq #$28,d0 */
        } while ((int32_t)d2 < (int32_t)d0);       /* 0x171980/0x171982 blt */
        d3++;                                      /* 0x171984 addq.l #$1,d3 */
        d0 = 0x1Du;                                /* 0x171986 moveq #$1d,d0 */
    } while ((int32_t)d3 < (int32_t)d0);           /* 0x171988/0x17198A blt */

    r->d[0] = d0;                                  /* 0x17198C move.l (a7)+,d2 */
    r->d[1] = d1;                                  /* 0x17198E move.l (a7)+,d3 */
    r->a[0] = a0;
    r->a[1] = a1;                                  /* 0x171990 movea.l (a7)+,a2 */
    pop_movem(m, r, 0x040Cu);
    r->a[7] += 4u;                                 /* 0x171992 rts */
}

/* 0x171994: paint board B, one tile word per cell.  The word is
 * ((D6<<9) + D2 + 0x16) & 0xFFFF, D2 wrapping every 15 cells and bumping D6;
 * the cell address is 0x61C088 + ((D3 + D4*4) << 7) + D5*2 for D4 = 0..6,
 * D5 = 0..31 and D3 = 0..3.  Only D2-D6 are saved, so D0/D1/A0 leave on the
 * last cell's values: D0 = 0 after the D4 loop, D1 = (4 + 7*4) << 7 = 0x1000
 * and A0 = 0x1000. */
static void s_171994(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0, d1, d2, d3, d4, d5, d6, a0;

    push_movem(m, r, 0x007Cu);                     /* 0x171994 movem.l d2-d6,-(a7) */
    push_long(m, r, 0x0017199Eu);                  /* 0x171998 jsr $6d96.l */
    Ea_006D96(m, r);

    d2 = 0u;                                       /* 0x17199E moveq #$0,d2 */
    d6 = 0x20u;                                    /* 0x1719A0 moveq #$20,d6 */
    d4 = 0u;                                       /* 0x1719A2 moveq #$0,d4 */
    do {
        d5 = 0u;                                   /* 0x1719A4 moveq #$0,d5 */
        do {
            d3 = 0u;                               /* 0x1719A6 moveq #$0,d3 */
            do {
                d1 = 9u;                           /* 0x1719A8 moveq #$9,d1 */
                d0 = d6 << d1;                     /* 0x1719AA/0x1719AC lsl.l d1,d0 */
                d0 += d2;                          /* 0x1719AE add.l d2,d0 */
                d0 = set_word(d0, (uint16_t)(d0 + 0x0016u)); /* 0x1719B0 addi.w #$16 */
                a0 = d3;                           /* 0x1719B4 movea.l d3,a0 */
                a0 += d4 * 4u;                     /* 0x1719B6 lea (a0,d4.l*4),a0 */
                d1 = a0;
                d1 <<= 7;                          /* 0x1719BA/0x1719BC lsl.l #$7,d1 */
                a0 = d1;                           /* 0x1719BE movea.l d1,a0 */
                wr16(m, a0 + 0x0061C088u + d5 * 2u, (uint16_t)d0); /* 0x1719C0 */
                d3++;                              /* 0x1719C8 addq.l #$1,d3 */
                d0 = d3 - 4u;                      /* 0x1719CA/0x1719CC */
            } while ((int32_t)d0 < 0);             /* 0x1719CE blt */
            d2++;                                  /* 0x1719D0 addq.l #$1,d2 */
            d0 = 0x0Fu;
            if ((int32_t)d2 >= (int32_t)d0) {      /* 0x1719D4/0x1719D6 blt over */
                d6++;                              /* 0x1719D8 addq.l #$1,d6 */
                d2 = 0u;                           /* 0x1719DA moveq #$0,d2 */
            }
            d5++;                                  /* 0x1719DC addq.l #$1,d5 */
            d0 = 0x20u;                            /* 0x1719DE moveq #$20,d0 */
        } while ((int32_t)d5 < (int32_t)d0);       /* 0x1719E0/0x1719E2 blt */
        d4++;                                      /* 0x1719E4 addq.l #$1,d4 */
        d0 = d4 - 7u;                              /* 0x1719E6/0x1719E8 */
    } while ((int32_t)d0 < 0);                     /* 0x1719EA blt */

    r->d[0] = d0;                                  /* 0x1719EC movem.l (a7)+,d2-d6 */
    r->d[1] = d1;
    r->a[0] = a0;
    pop_movem(m, r, 0x007Cu);
    r->a[7] += 4u;                                 /* 0x1719F0 rts */
}

/* `jsr (a4)`: A4 is loaded with 0x1719F2 by the prologue only, so a segment
 * that resumes in the loop still carries it (the captures set A4). */
static int call_a4(const f3mem_t *m, f3regs_t *r)
{
    switch (r->a[4]) {
    case 0x001719F2u:                              /* 0x171C2C / 0x171C5C / 0x171C68 */
        Ea_1719F2(m, r);
        return 0;
    default:
        return -1;
    }
}

int Ea_171B08(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6;

    switch (r->pc) {
    case 0x00171B08u:
        break;
    case 0x00171C38u:                              /* 0x171C38 bra.b $171c6e */
    case 0x00171C40u:
    case 0x00171C6Eu:
        goto tests;
    case 0x00171C92u:                              /* the 0x171C92 tail */
        goto tail;
    default:
        return -1;
    }

    /* ---- segment 0x171B08: prologue, block copies and the colour fades ---- */

    /* 0x171B08 link.w a6,#$ffec: push A6, then the 0x14-byte local frame */
    push_long(m, r, r->a[6]);
    r->a[6] = r->a[7];
    a6 = r->a[6];
    r->a[7] = a6 - 0x14u;

    push_movem(m, r, 0x1CFCu);                     /* 0x171B0C movem.l d2-d7/a2-a4,-(a7) */

    r->a[2] = 0x00174788u;                         /* 0x171B10 fade start colours */
    r->a[3] = 0x001747C0u;                         /* 0x171B16 fade end colours */
    r->a[4] = 0x001719F2u;                         /* 0x171B1C the jsr (a4) target */

    push_long(m, r, 0x00171B28u);                  /* 0x171B22 jsr $6d96.l */
    Ea_006D96(m, r);

    /* 0x171B28..0x171B3E: the 0x30 longs at 0x174678 to 0x61E200 */
    r->d[3] = 0u;                                  /* 0x171B28 moveq #$0,d3 */
    do {
        wr32(m, 0x0061E200u + r->d[3] * 4u,
             rd32(m, 0x00174678u + r->d[3] * 4u));  /* 0x171B2A: both EAs have the
                                                     * base suppressed, D3.l*4 */
        r->d[3]++;                                 /* 0x171B38 addq.l #$1,d3 */
        r->d[0] = 0x30u;                           /* 0x171B3A moveq #$30,d0 */
    } while ((int32_t)r->d[3] < (int32_t)r->d[0]); /* 0x171B3C/0x171B3E blt */

    /* 0x171B40..0x171B66: 15 row heads, 8 longs each */
    r->d[2] = 0u;                                  /* 0x171B40 moveq #$0,d2 */
    do {
        r->d[3] = 0u;                              /* 0x171B42 moveq #$0,d3 */
        do {
            uint32_t a0 = r->d[3] + r->d[2] * 8u;  /* 0x171B44/0x171B46 */
            wr32(m, 0x0061E2C0u + a0 * 4u,
                 rd32(m, 0x00174738u + r->d[2] * 4u)); /* 0x171B4A */
            r->d[3]++;                             /* 0x171B58 addq.l #$1,d3 */
            r->d[0] = r->d[3] - 8u;                /* 0x171B5A/0x171B5C */
        } while ((int32_t)r->d[0] < 0);            /* 0x171B5E blt */
        r->d[2]++;                                 /* 0x171B60 addq.l #$1,d2 */
        r->d[0] = 0x0Fu;                           /* 0x171B62 moveq #$f,d0 */
    } while ((int32_t)r->d[2] < (int32_t)r->d[0]); /* 0x171B64/0x171B66 blt */

    /* 0x171B68..0x171C20: seven 3-component fades, 32 steps each.  -$10(a6)
     * counts the 15 entries before a blank palette slot, D7 is the palette
     * index (starting at 0x201), -$c/-$8/-$4(a6) hold the three steps. */
    wr32(m, a6 - 0x10u, 0u);                       /* 0x171B68 clr.l -$10(a6) */
    r->d[7] = 0x0201u;                             /* 0x171B6C move.l #$201,d7 */
    r->d[2] = 0u;                                  /* 0x171B72 moveq #$0,d2 */
    do {
        /* 0x171B74..0x171B84: the three zero-extended start components */
        r->d[6] = rd16(m, r->a[2] + r->d[2] * 8u);          /* (a2,d2.w*8) */
        r->d[5] = rd16(m, r->a[2] + r->d[2] * 8u + 2u);     /* $2(a2,d2.w*8) */
        r->d[4] = rd16(m, r->a[2] + r->d[2] * 8u + 4u);     /* $4(a2,d2.w*8) */

        /* 0x171B86..0x171BC4: step = (end - start), +0x1F when negative, then
         * asr.l #$5 */
        r->d[0] = rd16(m, r->a[3] + r->d[2] * 8u);          /* 0x171B88 */
        r->d[0] -= r->d[6];                                 /* 0x171B8C sub.l d6,d0 */
        if ((int32_t)r->d[0] < 0)                           /* 0x171B8E bpl */
            r->d[0] += 0x001Fu;                             /* 0x171B90 addi.l #$1f */
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5);        /* 0x171B96 asr.l #$5 */
        wr32(m, a6 - 0x0Cu, r->d[0]);                       /* 0x171B98 */

        r->d[0] = rd16(m, r->a[3] + r->d[2] * 8u + 2u);     /* 0x171B9E */
        r->d[0] -= r->d[5];                                 /* 0x171BA2 sub.l d5,d0 */
        if ((int32_t)r->d[0] < 0)                           /* 0x171BA4 bpl */
            r->d[0] += 0x001Fu;                             /* 0x171BA6 */
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5);        /* 0x171BAC */
        wr32(m, a6 - 0x08u, r->d[0]);                       /* 0x171BAE */

        r->d[0] = rd16(m, r->a[3] + r->d[2] * 8u + 4u);     /* 0x171BB4 */
        r->d[0] -= r->d[4];                                 /* 0x171BB8 sub.l d4,d0 */
        if ((int32_t)r->d[0] < 0)                           /* 0x171BBA bpl */
            r->d[0] += 0x001Fu;                             /* 0x171BBC */
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5);        /* 0x171BC2 */
        wr32(m, a6 - 0x04u, r->d[0]);                       /* 0x171BC4 */

        r->d[3] = 0u;                                       /* 0x171BC8 moveq #$0,d3 */
        do {
            /* 0x171BCA..0x171BE8: ((D6 & $FF00) << 8) | (D5 & $FF00) |
             * ((D4 & $FF00) >> 8) */
            r->d[0] = 0u;                                   /* 0x171BCA moveq #$0,d0 */
            r->d[0] = set_word(r->d[0], (uint16_t)r->d[6]); /* 0x171BCC move.w d6,d0 */
            r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFF00u)); /* 0x171BCE */
            r->d[0] <<= 8;                                  /* 0x171BD2 lsl.l #$8,d0 */
            r->d[1] = 0u;                                   /* 0x171BD4 moveq #$0,d1 */
            r->d[1] = set_word(r->d[1], (uint16_t)r->d[5]); /* 0x171BD6 move.w d5,d1 */
            r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] & 0xFF00u)); /* 0x171BD8 */
            r->d[0] |= r->d[1];                             /* 0x171BDC or.l d1,d0 */
            r->d[1] = 0u;                                   /* 0x171BDE moveq #$0,d1 */
            r->d[1] = set_word(r->d[1], (uint16_t)r->d[4]); /* 0x171BE0 move.w d4,d1 */
            r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] & 0xFF00u)); /* 0x171BE2 */
            r->d[1] = (uint32_t)((int32_t)r->d[1] >> 8);    /* 0x171BE6 asr.l #$8,d1 */
            r->d[0] |= r->d[1];                             /* 0x171BE8 or.l d1,d0 */
            wr32(m, 0x00440000u + r->d[7] * 4u, r->d[0]);   /* 0x171BEA */

            r->d[6] += rd32(m, a6 - 0x0Cu);                 /* 0x171BF2 add.l */
            r->d[5] += rd32(m, a6 - 0x08u);                 /* 0x171BF6 add.l */
            r->d[4] += rd32(m, a6 - 0x04u);                 /* 0x171BFA add.l */
            wr32(m, a6 - 0x10u, rd32(m, a6 - 0x10u) + 1u);  /* 0x171BFE addq.l */
            r->d[7]++;                                      /* 0x171C02 addq.l */
            r->d[0] = 0x0Eu;                                /* 0x171C04 moveq #$e,d0 */
            if ((int32_t)r->d[0] < (int32_t)rd32(m, a6 - 0x10u)) { /* 0x171C06/0x171C0A bge */
                wr32(m, a6 - 0x10u, 0u);                    /* 0x171C0C clr.l */
                r->d[7]++;                                  /* 0x171C10 addq.l */
            }
            r->d[3]++;                                      /* 0x171C12 addq.l */
            r->d[0] = 0x20u;                                /* 0x171C14 moveq #$20,d0 */
        } while ((int32_t)r->d[3] < (int32_t)r->d[0]);      /* 0x171C16/0x171C18 blt */
        r->d[2]++;                                          /* 0x171C1A addq.l */
        r->d[0] = r->d[2] - 7u;                             /* 0x171C1C/0x171C1E */
    } while ((int32_t)r->d[0] < 0);                         /* 0x171C20 blt.w */

    /* 0x171C24..0x171C32: board A once, then the first yield */
    wr32(m, a6 - 0x14u, 0u);                       /* 0x171C24 clr.l -$14(a6) */
    push_long(m, r, 0x00171C2Cu);                  /* 0x171C28 jsr $171878(pc) */
    s_171878(m, r);
    push_long(m, r, 0x00171C2Eu);                  /* 0x171C2C jsr (a4) */
    if (call_a4(m, r) < 0)
        return -1;
    push_long(m, r, 0x00171C32u);                  /* 0x171C2E jsr $171a44(pc) */
    Ea_171A44(m, r);
    /* 0x171C32 jsr $150c.l is the task yield: the jsr is not executed here and
     * its return address is not pushed, which is the state the segment that
     * resumes at 0x171C38 sees. */
    r->pc = 0x00171C32u;
    return 0;

tests:
    /* ---- 0x171C38 / 0x171C40 / 0x171C6E: redraw and the exit tests ---- */

    if (r->pc == 0x00171C40u) {
        /* 0x171C40..0x171C4A: bit 5 of 0x4000B9 asks for one board redraw */
        r->d[0] = (r->d[0] & 0xFFFFFF00u)
                  | (uint32_t)(rd8(m, 0x004000B9u) & 0x20u);
        if (r->d[0] & 0x20u) {
            uint32_t n = rd32(m, r->a[6] - 0x14u) + 1u; /* 0x171C4C addq.l #$1,-$14(a6) */
            wr32(m, r->a[6] - 0x14u, n);
            r->d[0] = 1u;                          /* 0x171C50 moveq #$1,d0 */
            n &= r->d[0];                          /* 0x171C52 and.l d0,-$14(a6) */
            wr32(m, r->a[6] - 0x14u, n);
            if (n != 0u) {                         /* 0x171C56 bne $171C64 */
                push_long(m, r, 0x00171C68u);      /* 0x171C64 jsr $171994(pc) */
                s_171994(m, r);
                push_long(m, r, 0x00171C6Au);      /* 0x171C68 jsr (a4) */
                if (call_a4(m, r) < 0)
                    return -1;
                push_long(m, r, 0x00171C6Eu);      /* 0x171C6A jsr $171aa6(pc) */
                Ea_171AA6(m, r);
            } else {
                push_long(m, r, 0x00171C5Cu);      /* 0x171C58 jsr $171878(pc) */
                s_171878(m, r);
                push_long(m, r, 0x00171C5Eu);      /* 0x171C5C jsr (a4) */
                if (call_a4(m, r) < 0)
                    return -1;
                push_long(m, r, 0x00171C62u);      /* 0x171C5E jsr $171a44(pc) */
                Ea_171A44(m, r);
            }
        }
    }

    /* 0x171C6E..0x171C90: the three exit bytes */
    r->d[0] = (r->d[0] & 0xFFFFFF00u)
              | (uint32_t)(rd8(m, 0x004000B9u) & 0x10u);   /* 0x171C6E/0x171C74 */
    if (r->d[0] & 0x10u)                              /* 0x171C78 bne $171C92 */
        goto tail;
    r->d[0] = (r->d[0] & 0xFFFFFF00u)
              | (uint32_t)(rd8(m, 0x004000B1u) & 0x10u);   /* 0x171C7A/0x171C80 */
    if (r->d[0] & 0x10u)                              /* 0x171C84 bne $171C92 */
        goto tail;
    r->d[0] = (r->d[0] & 0xFFFFFF00u)
              | (uint32_t)(rd8(m, 0x004000B1u) & 0x08u);   /* 0x171C86/0x171C8C */
    if (!(r->d[0] & 0x08u)) {                         /* 0x171C90 beq $171C3A */
        /* 0x171C3A jsr $150c.l: the per-frame yield, not executed here */
        r->pc = 0x00171C3Au;
        return 0;
    }

tail:
    /* 0x171C92..0x171C9E: clear both planes, restore, return */
    push_long(m, r, 0x00171C98u);                  /* 0x171C92 jsr $6d96.l */
    Ea_006D96(m, r);
    pop_movem(m, r, 0x1CFCu);                      /* 0x171C98 movem.l (a7)+,d2-d7/a2-a4 */
    a6 = r->a[6];                                  /* 0x171C9C unlk a6 */
    r->a[7] = a6;
    r->a[6] = rd32(m, a6);
    r->a[7] = a6 + 4u;
    r->pc = rd32(m, r->a[7]);                      /* 0x171C9E rts */
    r->a[7] += 4u;
    return 0;
}
