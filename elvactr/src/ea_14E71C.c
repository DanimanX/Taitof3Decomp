/* ROM 0x14E71C: per-frame driver for the elevator panel / floor lamps.  On its
 * one-time entry it clears the two mode words A5+0x3732 and A5+0x3730, seeds
 * the pair of 5-word panel blocks at A5+0x373C (= 0,0,0,0,0) and A5+0x3746
 * (= 1,0,0,0,0), then runs the seven panel callees once per frame, yields with
 * TRAP #5 after each pass, and finally returns when the A5+0x3738 countdown
 * has drained and then the A5+0x373A countdown drains too:
 *
 *   14E71C  3B7C 0000 3732   move.w #$0,$3732(a5)
 *   14E722  3B7C 0000 3730   move.w #$0,$3730(a5)
 *   14E728  48E7 00C0        movem.l a0-a1,-(a7)
 *   14E72C  41ED 373C        lea.l $373c(a5),a0
 *   14E730  43ED 3746        lea.l $3746(a5),a1
 *   14E734  30BC 0000        move.w #$0,(a0)
 *   14E738  32BC 0001        move.w #$1,(a1)
 *   14E73C  317C 0000 0002   move.w #$0,$2(a0)
 *   14E742  337C 0000 0002   move.w #$0,$2(a1)
 *   14E748  317C 0000 0004   move.w #$0,$4(a0)
 *   14E74E  337C 0000 0004   move.w #$0,$4(a1)
 *   14E754  317C 0000 0006   move.w #$0,$6(a0)
 *   14E75A  337C 0000 0006   move.w #$0,$6(a1)
 *   14E760  317C 0000 0008   move.w #$0,$8(a0)
 *   14E766  337C 0000 0008   move.w #$0,$8(a1)
 *   14E76C  4CDF 0300        movem.l (a7)+,a0-a1
 *   14E770  6100 002A        bsr.w $14e79c
 *   14E774  6100 00DE        bsr.w $14e854
 *   14E778  6100 0260        bsr.w $14e9da
 *   14E77C  6100 0302        bsr.w $14ea80
 *   14E780  6100 03B0        bsr.w $14eb32
 *   14E784  6100 0528        bsr.w $14ecae
 *   14E788  6100 05B2        bsr.w $14ed3c
 *   14E78C  4E45             trap #$5
 *   14E78E  536D 3738        subq.w #$1,$3738(a5)
 *   14E792  6EDC             bgt.b $14e770
 *   14E794  536D 373A        subq.w #$1,$373a(a5)
 *   14E798  6ED6             bgt.b $14e770
 *   14E79A  4E75             rts
 *
 * MOVEM 48E7/4CDF with mask 00C0 is A0+A1: predecrement stores the higher
 * register first, so at the lowered A7 the layout is [A7]=A0, [A7+4]=A1; the
 * postincrement reload takes them back in the same ascending order.
 *
 * trap #5 is the scheduler's frame yield: it waits for the next VBlank and
 * resumes at 0x14E78E with no register or stack effect.  This routine
 * therefore spans frames and is translated as segments (see
 * elvactr/work/SEGMENT_HOWTO.md): entered at 0x14E71C it does the one-time
 * seed and one seven-callee pass, ending at the TRAP #5 PC; entered at the
 * resume PC 0x14E78E it runs the countdown words and either another whole
 * pass (ending at the TRAP) or the final rts.  Both entry PCs are chosen
 * from r->pc, and every segment leaves the registers exactly as the ROM has
 * them at the PC it stops on.
 *
 * The 0x3738/0x373A words are not written by this routine at all: its
 * callees program them.  Each pass decrements 0x3738 and loops while that
 * word stays positive; once it is <= 0 the same pass also decrements 0x373A
 * and loops while that one stays positive, so the first countdown has to
 * drain before the second one is even started.  bgt after subq.w #1 is
 * Z==0 && N==V on the 16-bit result, i.e. signed > 0 except that 0x8000-1
 * overflows to 0x7FFF and does not branch.
 *
 * Every bsr.w is 6 bytes (6100 d16); each callee pops its own return address,
 * so A7 is back at the entry level after every call and the final rts only
 * pops the caller's PC (A7 = entry SP + 4).  A0/A1 are saved just around the
 * one-time panel-block seed, so whatever the last callee leaves in them is
 * this routine's A0/A1 on return.  D0-D7 are never touched here. */
#include "ea_auto.h"

/* bgt after subq.w #1: Z==0 && N==V on the 16-bit difference.  V can only be
 * set when the original word was 0x8000 (0x8000-1 overflows to 0x7FFF). */
static int bgt_subq1(uint16_t before)
{
    uint16_t res = (uint16_t)(before - 1u);
    int n = (int)(res >> 15) & 1;
    int v = (before == 0x8000u) ? 1 : 0;
    return res != 0u && n == v;
}

int Ea_14E71C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp, a0, a1;

    /* A segment that resumes after the TRAP #5 yield starts at 0x14E78E. */
    if (r->pc == 0x0014E78Eu)
        goto tail;

    /* 0x14E71C move.w #$0,$3732(a5) ; 0x14E722 move.w #$0,$3730(a5) */
    wr16(m, a5 + 0x3732u, 0u);
    wr16(m, a5 + 0x3730u, 0u);

    /* 0x14E728 movem.l a0-a1,-(a7): A0 at the low slot, A1 at +4 */
    sp = r->a[7];
    r->a[7] = sp - 8u;
    wr32(m, sp - 8u, r->a[0]);
    wr32(m, sp - 4u, r->a[1]);

    /* 0x14E72C lea.l $373c(a5),a0 ; 0x14E730 lea.l $3746(a5),a1 */
    a0 = a5 + 0x373Cu;                             /* 0x40B73C */
    a1 = a5 + 0x3746u;                             /* 0x40B746 */

    /* 0x14E734..0x14E76A: block A0 = 0,0,0,0,0 ; block A1 = 1,0,0,0,0 */
    wr16(m, a0 + 0u, 0u);                          /* 0x14E734 move.w #$0,(a0) */
    wr16(m, a1 + 0u, 1u);                          /* 0x14E738 move.w #$1,(a1) */
    wr16(m, a0 + 2u, 0u);                          /* 0x14E73C move.w #$0,$2(a0) */
    wr16(m, a1 + 2u, 0u);                          /* 0x14E742 move.w #$0,$2(a1) */
    wr16(m, a0 + 4u, 0u);                          /* 0x14E748 move.w #$0,$4(a0) */
    wr16(m, a1 + 4u, 0u);                          /* 0x14E74E move.w #$0,$4(a1) */
    wr16(m, a0 + 6u, 0u);                          /* 0x14E754 move.w #$0,$6(a0) */
    wr16(m, a1 + 6u, 0u);                          /* 0x14E75A move.w #$0,$6(a1) */
    wr16(m, a0 + 8u, 0u);                          /* 0x14E760 move.w #$0,$8(a0) */
    wr16(m, a1 + 8u, 0u);                          /* 0x14E766 move.w #$0,$8(a1) */

    /* 0x14E76C movem.l (a7)+,a0-a1: A0 then A1, ascending addresses */
    r->a[0] = rd32(m, sp - 8u);
    r->a[1] = rd32(m, sp - 4u);
    r->a[7] = sp;

pass:
    /* 0x14E770 bsr.w $14E79C: HUD timer readout */
    push_long(m, r, 0x0014E774u);
    Ea_14E79C(m, r);

    /* 0x14E774 bsr.w $14E854: elevator panel lamps */
    push_long(m, r, 0x0014E778u);
    Ea_14E854(m, r);

    /* 0x14E778 bsr.w $14E9DA: panel digit sprites for both blocks */
    push_long(m, r, 0x0014E77Cu);
    Ea_14E9DA(m, r);

    /* 0x14E77C bsr.w $14EA80: floor-lamp sprites */
    push_long(m, r, 0x0014E780u);
    Ea_14EA80(m, r);

    /* 0x14E780 bsr.w $14EB32: floor-number sprites */
    push_long(m, r, 0x0014E784u);
    Ea_14EB32(m, r);

    /* 0x14E784 bsr.w $14ECAE: animated panel indicator */
    push_long(m, r, 0x0014E788u);
    Ea_14ECAE(m, r);

    /* 0x14E788 bsr.w $14ED3C: panel counters / rect update */
    push_long(m, r, 0x0014E78Cu);
    Ea_14ED3C(m, r);

    /* 0x14E78C trap #$5: frame yield.  The instruction is not executed, so
     * the registers and SP are exactly as the last callee left them. */
    r->pc = 0x0014E78Cu;
    return 0;

tail:
    /* 0x14E78E subq.w #$1,$3738(a5) ; 0x14E792 bgt.b $14E770 */
    {
        uint16_t v = rd16(m, a5 + 0x3738u);
        wr16(m, a5 + 0x3738u, (uint16_t)(v - 1u));
        if (bgt_subq1(v))
            goto pass;
    }

    /* 0x14E794 subq.w #$1,$373a(a5) ; 0x14E798 bgt.b $14E770 */
    {
        uint16_t v = rd16(m, a5 + 0x373Au);
        wr16(m, a5 + 0x373Au, (uint16_t)(v - 1u));
        if (bgt_subq1(v))
            goto pass;
    }

    /* 0x14E79A rts: all callees popped their return address, so A7 is at
     * the level with the caller's PC on top. */
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}
