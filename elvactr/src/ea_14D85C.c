/* ROM 0x14D85C: stage-6 / select-screen task body (task slot 0xB, created by
 * 0x0A56DE). One pass of its own code: the optional sound 0x1C6, the
 * 0x14D8BE display-list upload through 0x12D824, the 0x14D8EA queue fill, then
 * the 0x14DA66 map clear -- which ends in a double TRAP #5 task yield -- and,
 * after the frames the yields skip, the 0x405F text word at 0x61C50E, the
 * per-frame drivers 0x14E3D4 / 0x14E45A / 0x14E4EC / 0x14E580 / 0x14E6C2 /
 * 0x14E71C, 0x14EE56, 0x14DDDC, the 0x000D38 clear and the routine's rts.
 *
 *   14D85C  btst.b #$0,-$7854(a5) ; beq.w $14d872    (sound only when bit set)
 *   14D866  move.w #$1c6,-(a7) ; jsr $2f3a.l ; addq.l #$2,a7
 *   14D872  move.l #$14d8be,-(a7) ; jsr $12d824.l ; addq.w #$4,a7
 *   14D880  bsr.w $14d8ea
 *   14D884  bsr.w $14da66          (0x14DD96 trap #5, 0x14DD98 trap #5)
 *   14D888  move.w #$405f,$61c50e.l
 *   14D890  bsr.w $14e3d4 ; 14D894 bsr.w $14e45a ; 14D898 bsr.w $14e3d4
 *   14D89C  bsr.w $14e4ec ; 14D8A0 bsr.w $14e580 ; 14D8A4 bsr.w $14e6c2
 *   14D8A8  bsr.w $14e71c ; 14D8AC bsr.w $14ee56 ; 14D8B0 bsr.w $14dddc
 *   14D8B4  jsr $d38.l ; 14D8BA rts
 *
 * No register is saved by this routine: every callee's own register effect is
 * what the caller sees afterwards, exactly as on the 68020.
 *
 * SEGMENTS. The routine yields inside its callees, so it is translated as
 * segments (elvactr/work/SEGMENT_HOWTO.md). The entry segment 0x14D85C .. the
 * first TRAP #5 (0x14DD96, inside 0x14DA66) is what the segment capture
 * elvactr/work/ram/fn_14D85C covers: entry 0x14D85C, exit 0x14DD96, both arms
 * of the btst (sound 0x1C6 queued, or skipped). The two resumes that belong to
 * this routine's own control flow -- 0x14DD98 (the second TRAP #5 of the double
 * yield) and 0x14DD9A (the rest of 0x14DA66) -- are dispatched from r->pc and
 * translated from the ROM bytes; no capture reaches them, because a pair that
 * starts at 0x14DD9A would need the 52-byte register frame of 0x14DA66 to be
 * on the stack, and the injection used here pushes only a return address.
 * Past 0x14DD9A the next yields are inside callees again (0x14E3F4, 0x14E46E,
 * 0x14E510, 0x14E5EE, 0x14E718, 0x14E78C, 0x14DFE8), i.e. their resume PC
 * belongs to that callee's own translation, not to this file.
 *
 * 0x14E71C is the only callee missing from ea_auto.h, so it is the static
 * helper below; its seven sub-steps are calls to the shared translations. */
#include "ea_auto.h"

/* The 0x14DA66 tail uploads one plane: push the two words, the destination and
 * the source, then 0x006814; lea $c(a7),a7 drops the four arguments. */
static void upload(const f3mem_t *m, f3regs_t *r, uint32_t src, uint32_t dst,
                   uint16_t w0, uint16_t w1, uint32_t ret)
{
    push_word(m, r, w0);                          /* move.w #w0,-(a7) */
    push_word(m, r, w1);                          /* move.w #w1,-(a7) */
    push_long(m, r, dst);                         /* pea.l dst */
    push_long(m, r, src);                         /* move.l #src,-(a7) */
    push_long(m, r, ret);                         /* jsr $6814.l */
    (void)Ea_006814(m, r);                        /* pops the PC, reads the args */
    r->a[7] += 12u;                               /* lea.l $c(a7),a7 */
}

/* 0x14E71C: clear the two pad-mode latches 0x3732/0x3730 and the two
 * 0x373C/0x3746 five-word blocks, then repeatedly run the seven sub-steps:
 * $3738 is decremented after each pass and the pass repeats while it stays
 * positive, then $373A is decremented and the pass repeats while positive.
 * Saves and restores A0/A1; TRAP #5 is a task yield, so a pass ends at
 * 0x14E78C with A0/A1 restored and the sub-steps' effects in place. */
static void h_14E71C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    const uint32_t a5 = r->a[5];
    const uint32_t a0 = a5 + 0x373Cu;
    const uint32_t a1 = a5 + 0x3746u;

    wr16(m, a5 + 0x3732u, 0u);                    /* 0x14E71C move.w #$0,$3732(a5) */
    wr16(m, a5 + 0x3730u, 0u);                    /* 0x14E722 move.w #$0,$3730(a5) */

    r->a[7] = sp - 8u;                            /* 0x14E728 movem.l a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);

    wr16(m, a0 + 0u, 0u);                         /* 0x14E734 move.w #$0,(a0) */
    wr16(m, a1 + 0u, 1u);                         /* 0x14E738 move.w #$1,(a1) */
    wr16(m, a0 + 2u, 0u);                         /* 0x14E73C $2(a0) = 0 */
    wr16(m, a1 + 2u, 0u);                         /* 0x14E742 $2(a1) = 0 */
    wr16(m, a0 + 4u, 0u);                         /* 0x14E748 $4(a0) = 0 */
    wr16(m, a1 + 4u, 0u);                         /* 0x14E74E $4(a1) = 0 */
    wr16(m, a0 + 6u, 0u);                         /* 0x14E754 $6(a0) = 0 */
    wr16(m, a1 + 6u, 0u);                         /* 0x14E75A $6(a1) = 0 */
    wr16(m, a0 + 8u, 0u);                         /* 0x14E760 $8(a0) = 0 */
    wr16(m, a1 + 8u, 0u);                         /* 0x14E766 $8(a1) = 0 */

    r->a[0] = rd32(m, sp - 8u);                   /* 0x14E76C movem.l (a7)+,a0-a1 */
    r->a[1] = rd32(m, sp - 4u);
    r->a[7] = sp;

    push_long(m, r, 0x0014E774u);                 /* 0x14E770 bsr.w $14e79c */
    (void)Ea_14E79C(m, r);
    push_long(m, r, 0x0014E778u);                 /* 0x14E774 bsr.w $14e854 */
    (void)Ea_14E854(m, r);
    push_long(m, r, 0x0014E77Cu);                 /* 0x14E778 bsr.w $14e9da */
    (void)Ea_14E9DA(m, r);
    push_long(m, r, 0x0014E780u);                 /* 0x14E77C bsr.w $14ea80 */
    (void)Ea_14EA80(m, r);
    push_long(m, r, 0x0014E784u);                 /* 0x14E780 bsr.w $14eb32 */
    (void)Ea_14EB32(m, r);
    push_long(m, r, 0x0014E788u);                 /* 0x14E784 bsr.w $14ecae */
    (void)Ea_14ECAE(m, r);
    push_long(m, r, 0x0014E78Cu);                 /* 0x14E788 bsr.w $14ed3c */
    (void)Ea_14ED3C(m, r);

    /* 0x14E78C trap #$5: the task yield, no register or memory effect. The
     * pass ends here on every frame; the counter decrements and the bgt.b
     * $14e770 / 0x14E794 / 0x14E79A rts tail run on the resumed frames. */
}

/* Run one bsr/jsr callee: push the return address, call it, and report
 * whether it came back to the caller (1) or stopped at a TRAP #5 task yield
 * and left its own frame on the stack (0). */
static int call_step(const f3mem_t *m, f3regs_t *r, uint32_t ret,
                     int (*fn)(const f3mem_t *, f3regs_t *), uint32_t at,
                     uint32_t *yield_pc)
{
    const uint32_t sp = r->a[7];

    push_long(m, r, ret);
    (void)fn(m, r);
    if (r->a[7] == sp)
        return 1;
    *yield_pc = at;
    return 0;
}

/* 0x14DD9A: the rest of 0x14DA66 after its double yield (two plane uploads),
 * its 0x14DDD6 rts, and then this routine's own tail 0x14D888..0x14D8BA. */
static void seg_14DD9A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t ypc = 0u;

    upload(m, r, 0x0005894Au, 0x00616000u, 0u, 0x0040u, 0x0014DDB2u); /* 0x14DD9A */
    upload(m, r, 0x000592B2u, 0x00610000u, 0u, 0x0042u, 0x0014DDCEu); /* 0x14DDB6 */

    /* 0x14DDD2 movem.l (a7)+,d0-d7/a0-a4 ; 0x14DDD6 rts: restore 0x14DA66's
     * saved registers, then pop the bsr return address (0x14D888). */
    r->d[0] = rd32(m, r->a[7] +  0u);
    r->d[1] = rd32(m, r->a[7] +  4u);
    r->d[2] = rd32(m, r->a[7] +  8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->d[6] = rd32(m, r->a[7] + 24u);
    r->d[7] = rd32(m, r->a[7] + 28u);
    r->a[0] = rd32(m, r->a[7] + 32u);
    r->a[1] = rd32(m, r->a[7] + 36u);
    r->a[2] = rd32(m, r->a[7] + 40u);
    r->a[3] = rd32(m, r->a[7] + 44u);
    r->a[4] = rd32(m, r->a[7] + 48u);
    r->a[7] += 52u;
    r->a[7] += 4u;                                /* 0x14DDD6 rts */

    wr16(m, 0x0061C50Eu, 0x405Fu);                /* 0x14D888 move.w #$405f */

    if (!call_step(m, r, 0x0014D894u, Ea_14E3D4, 0x0014E3F4u, &ypc))
        goto out;                                 /* 0x14D890 bsr.w $14e3d4 */
    if (!call_step(m, r, 0x0014D898u, Ea_14E45A, 0x0014E46Eu, &ypc))
        goto out;                                 /* 0x14D894 bsr.w $14e45a */
    if (!call_step(m, r, 0x0014D89Cu, Ea_14E3D4, 0x0014E3F4u, &ypc))
        goto out;                                 /* 0x14D898 bsr.w $14e3d4 */
    if (!call_step(m, r, 0x0014D8A0u, Ea_14E4EC, 0x0014E510u, &ypc))
        goto out;                                 /* 0x14D89C bsr.w $14e4ec */
    if (!call_step(m, r, 0x0014D8A4u, Ea_14E580, 0x0014E5EEu, &ypc))
        goto out;                                 /* 0x14D8A0 bsr.w $14e580 */
    if (!call_step(m, r, 0x0014D8A8u, Ea_14E6C2, 0x0014E718u, &ypc))
        goto out;                                 /* 0x14D8A4 bsr.w $14e6c2 */

    {   /* 0x14D8A8 bsr.w $14e71c (the static helper above) */
        const uint32_t sp = r->a[7];

        push_long(m, r, 0x0014D8ACu);
        h_14E71C(m, r);
        if (r->a[7] != sp) {
            ypc = 0x0014E78Cu;                    /* 0x14E78C trap #$5 */
            goto out;
        }
    }

    if (!call_step(m, r, 0x0014D8B0u, Ea_14EE56, 0x0014EE56u, &ypc))
        goto out;                                 /* 0x14D8AC bsr.w $14ee56 */
    if (!call_step(m, r, 0x0014D8B4u, Ea_14DDDC, 0x0014DFE8u, &ypc))
        goto out;                                 /* 0x14D8B0 bsr.w $14dddc */

    push_long(m, r, 0x0014D8BAu);                 /* 0x14D8B4 jsr $d38.l */
    (void)Ea_000D38(m, r);

    r->a[7] += 4u;                                /* 0x14D8BA rts: back to the kernel */
    return;

out:
    r->pc = ypc;                                  /* the TRAP #$5 this pass stops at */
}

int Ea_14D85C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    /* resumes of this routine's own control flow (see the header) */
    if (r->pc == 0x0014DD98u) {                   /* 0x14DD98 trap #$5 again */
        r->pc = 0x0014DD98u;
        return 0;
    }
    if (r->pc == 0x0014DD9Au) {                   /* 0x14DD9A: rest of 0x14DA66 */
        seg_14DD9A(m, r);
        return 0;
    }

    /* 0x14D85C btst.b #$0,-$7854(a5) ; 0x14D862 beq.w $14d872 */
    if ((rd8(m, a5 - 0x7854u) & 0x01u) != 0u) {
        push_word(m, r, 0x01C6u);                 /* 0x14D866 move.w #$1c6,-(a7) */
        push_long(m, r, 0x0014D870u);             /* 0x14D86A jsr $2f3a.l */
        (void)Ea_002F3A(m, r);
        r->a[7] += 2u;                            /* 0x14D870 addq.l #$2,a7 */
    }

    push_long(m, r, 0x0014D8BEu);                 /* 0x14D872 move.l #$14d8be,-(a7) */
    push_long(m, r, 0x0014D87Eu);                 /* 0x14D878 jsr $12d824.l */
    (void)Ea_12D824(m, r);
    r->a[7] += 4u;                                /* 0x14D87E addq.w #$4,a7 */

    push_long(m, r, 0x0014D884u);                 /* 0x14D880 bsr.w $14d8ea */
    (void)Ea_14D8EA(m, r);

    push_long(m, r, 0x0014D888u);                 /* 0x14D884 bsr.w $14da66 */
    (void)Ea_14DA66(m, r);                        /* stops at its 0x14DD96 trap */

    r->pc = 0x0014DD96u;                          /* 0x14DD96 trap #$5: yield */
    return 0;
}
