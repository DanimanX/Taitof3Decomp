/* ROM 0x00B88C: per-frame gameplay tick (task body). It polls the task slots
 * through Line-A 0xA041, advances the frame lists and the animation scripts,
 * and when the pause slots 5/6 report a task still alive it yields one frame
 * through Line-A 0xA010 (0x00B888). The other exit (0x00B8F2 -> $A012/$A042
 * + yield at 0x00B912) is a Line-A chain that is not translated, so this
 * draft stops at the captured yield and returns -1 on that path.
 * Stack/SR fixes: the Line-A frame carries the running SR (F3_SRCOL column of
 * the capture), 0x00D11E's installed hook 0x04A15C is now called (it was
 * untranslated), and the yield leaves the caller's SR mask alone. */
#include "bb_auto.h"

/* One `move.w #task,-(a7) ; dc.w $a041` polling service: Line-A 0x0EA2BC ->
 * 0x0E974C, which copies the long of the 16-byte slot [A6+0xC] of the table
 * A5-0x7FE4 into the dispatcher's D0 slot. */
static int line_a_a041(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc, uint16_t task)
{
    uint32_t sv_a0 = r->a[0], sv_a6 = r->a[6], y, frame;
    uint16_t sr_trap = (uint16_t)r->sr; /* the trap pushes the running SR (IPL included) */

    push_word(m, r, task);
    y = r->a[7];
    r->a[7] -= 8u;                             /* 68020 format-0 exception frame */
    wr16(m, r->a[7] + 0u, sr_trap);
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                    /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                             /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, sv_a0);
    r->a[0] = ret_pc;                          /* 0x0EA2C4-CA */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0041u; /* 0x0EA2C8/D0 andi.w #$7f */
    push_long(m, r, 0x0000EA2DAu);             /* 0x0EA2D4 jsr ([$ea2e4,pc,d0.w*4]) */
    if (Bb_0E974C(m, r) < 0)                   /* 0x0EA3E8 */
        return -1;
    r->d[0] = rd32(m, frame - 8u);             /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                  /* 0x0EA2E0 unlk a6 ; rte */
    r->a[7] = y;                               /* the caller pops its own word */
    return 0;
}

/* ROM 0x00D0BC: step the four 0xA-byte animation records at A5+0x106. For a
 * live record it counts +4 against the +6 duration and, when it expires, takes
 * the next pointer from the +8 index into the script *(a0), resetting the
 * counter and drawing the block through 0x01B4A0. */
static void sub_00D0BC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7], a0, a1, sv_d0 = r->d[0], sv_d7 = r->d[7], sv_a0 = r->a[0], sv_a1 = r->a[1];
    uint16_t d0, d7;

    wr32(m, sp - 16u, sv_d0);                  /* 0x00D0BC movem.l d0/d7/a0-a1,-(a7) */
    wr32(m, sp - 12u, sv_d7);
    wr32(m, sp - 8u, sv_a0);
    wr32(m, sp - 4u, sv_a1);
    r->a[7] = sp - 16u;
    a1 = a5 + 0x0106u;                         /* 0x00D0C0 lea.l $106(a5),a1 */
    d7 = 3u;                                   /* 0x00D0C4 move.w #$3,d7 */
    do {
        a0 = rd32(m, a1);                      /* 0x00D0C8 movea.l (a1),a0 */
        if (a0 != 0u) {                        /* 0x00D0CA cmpa.l #0,a0 ; beq */
            d0 = rd16(m, a1 + 4u);             /* 0x00D0D2 move.w $4(a1),d0 */
            d0 = (uint16_t)(d0 + 1u);          /* 0x00D0D6 addq.w #1,d0 */
            wr16(m, a1 + 4u, d0);              /* 0x00D0D8 move.w d0,$4(a1) */
            if ((int16_t)d0 >= (int16_t)rd16(m, a1 + 6u)) { /* 0x00D0DC cmp.w $6(a1),d0 ; bmi */
                uint32_t idx;

                d0 = (uint16_t)(rd16(m, a1 + 8u) + 1u); /* 0x00D0E2 */
                if (rd16(m, a0 + 2u + (uint32_t)(int32_t)(int16_t)d0 * 8u) == 0u) /* 0x00D0E8 tst.w */
                    d0 = 0u;                   /* 0x00D0EE move.w #$0,d0 */
                idx = (uint32_t)(int32_t)(int16_t)d0;
                wr16(m, a1 + 8u, d0);          /* 0x00D0F2 move.w d0,$8(a1) */
                wr16(m, a1 + 6u, rd16(m, a0 + 2u + idx * 8u)); /* 0x00D0F6 */
                wr16(m, a1 + 4u, 0u);          /* 0x00D0FC move.w #$0,$4(a1) */
                r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
                r->a[0] = a0;
                r->a[1] = a1;
                push_long(m, r, rd32(m, a0 + 4u + idx * 8u)); /* 0x00D102 move.l $4(a0,d0.w*8),-(a7) */
                push_long(m, r, 0x0000D10Cu);  /* 0x00D106 jsr 0x01B4A0 */
                if (Bb_01B4A0(m, r) < 0)
                    return;
                r->a[7] += 4u;                 /* 0x00D10C adda.w #$4,a7 */
            }
        }
        a1 += 0x0Au;                           /* 0x00D110 adda.w #$a,a1 */
        d7 = (uint16_t)(d7 - 1u);              /* 0x00D114 dbra */
    } while (d7 != 0xFFFFu);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | ((uint32_t)d0 & 0xFFFFu);
    r->d[0] = sv_d0;                           /* 0x00D118 movem.l (a7)+ */
    r->d[7] = sv_d7;
    r->a[0] = sv_a0;
    r->a[1] = sv_a1;
    r->a[7] = sp + 4u;                         /* 0x00D11C rts */
}

/* ROM 0x00D11E: run the round hook *(A5+0x150) when it is installed (0x04A15C,
 * the raster wave effect). */
static int sub_00D11E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7], a4;
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_d2 = r->d[2], sv_d3 = r->d[3];
    uint32_t sv_d4 = r->d[4], sv_d5 = r->d[5], sv_d6 = r->d[6], sv_d7 = r->d[7];
    uint32_t sv_a0 = r->a[0], sv_a1 = r->a[1], sv_a2 = r->a[2], sv_a3 = r->a[3];
    uint32_t sv_a4 = r->a[4], sv_a6 = r->a[6];

    r->a[7] = sp - 56u;                        /* 0x00D11E movem.l d0-d7/a0-a4/a6,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_d1);
    wr32(m, r->a[7] + 8u, sv_d2);
    wr32(m, r->a[7] + 12u, sv_d3);
    wr32(m, r->a[7] + 16u, sv_d4);
    wr32(m, r->a[7] + 20u, sv_d5);
    wr32(m, r->a[7] + 24u, sv_d6);
    wr32(m, r->a[7] + 28u, sv_d7);
    wr32(m, r->a[7] + 32u, sv_a0);
    wr32(m, r->a[7] + 36u, sv_a1);
    wr32(m, r->a[7] + 40u, sv_a2);
    wr32(m, r->a[7] + 44u, sv_a3);
    wr32(m, r->a[7] + 48u, sv_a4);
    wr32(m, r->a[7] + 52u, sv_a6);
    a4 = rd32(m, a5 + 0x0150u);                /* 0x00D122 movea.l $150(a5),a4 */
    r->a[4] = a4;
    if (a4 != 0u) {                            /* 0x00D126 cmpa.l #0,a4 ; beq */
        /* 0x00D12E jsr (a4): the installed round hook is 0x04A15C (the raster
         * wave effect), the value the round setup stores at A5+0x150. */
        if (a4 != 0x0004A15Cu)
            return -1;
        push_long(m, r, 0x0000D130u);
        if (Bb_04A15C(m, r) < 0)
            return -1;
    }
    r->d[0] = sv_d0;                           /* 0x00D130 movem.l (a7)+ */
    r->d[1] = sv_d1;
    r->d[2] = sv_d2;
    r->d[3] = sv_d3;
    r->d[4] = sv_d4;
    r->d[5] = sv_d5;
    r->d[6] = sv_d6;
    r->d[7] = sv_d7;
    r->a[0] = sv_a0;
    r->a[1] = sv_a1;
    r->a[2] = sv_a2;
    r->a[3] = sv_a3;
    r->a[4] = sv_a4;
    r->a[6] = sv_a6;
    r->a[7] = sp + 4u;                         /* 0x00D134 rts */
    return 0;
}

int Bb_00B88C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t w;

    r->a[7] += 2u;                             /* 0x00B88C addq.l #$2,a7 */
    push_long(m, r, 0x0000B892u);              /* 0x00B88E bsr.w 0x00F008 */
    if (Bb_00F008(m, r) < 0)
        return -1;
    if (rd16(m, a5 + 0x049Cu) == 0u) {         /* 0x00B892 tst.w $49c(a5) ; bne */
        wr32(m, a5 + 0x01A4u, rd32(m, a5 + 0x01A4u) + 1u); /* 0x00B898 addq.l #1 */
        push_long(m, r, 0x0000B8A0u);          /* 0x00B89C bsr.w 0x00D4BE */
        if (Bb_00D4BE(m, r) < 0)
            return -1;
    }
    w = (uint16_t)(rd16(m, a5 + 0x01A2u) - 1u); /* 0x00B8A0 subq.w #1,$1a2(a5) */
    wr16(m, a5 + 0x01A2u, w);
    if (w & 0x8000u)                           /* 0x00B8A4 bmi.w */
        return -1;                             /* 0x00B8F2: $A012/$A042 path, not translated */
    push_long(m, r, 0x0000B8ACu);              /* 0x00B8A6 jsr 0x019772 */
    if (Bb_019772(m, r) < 0)
        return -1;
    push_long(m, r, 0x0000B8B2u);              /* 0x00B8AC jsr 0x01B7D2 */
    if (Bb_01B7D2(m, r) < 0)
        return -1;
    push_long(m, r, 0x0000B8B6u);              /* 0x00B8B2 bsr.w 0x00D29C */
    if (Bb_00D29C(m, r) < 0)
        return -1;
    push_long(m, r, 0x0000B8BCu);              /* 0x00B8B6 jsr 0x01B926 */
    if (Bb_01B926(m, r) < 0)
        return -1;
    push_long(m, r, 0x0000B8C0u);              /* 0x00B8BC bsr.w 0x00D0BC */
    sub_00D0BC(m, r);
    push_long(m, r, 0x0000B8C4u);              /* 0x00B8C0 bsr.w 0x00D11E */
    if (sub_00D11E(m, r) < 0)
        return -1;
    if (rd32(m, a5 - 0x3280u) == 0u)           /* 0x00B8C4 tst.l ; beq.w */
        return -1;                             /* 0x00B8F2 path */
    if (rd8(m, a5 + 0x01F6u) != 0u) {          /* 0x00B8CC tst.b $1f6(a5) ; beq */
        if (line_a_a041(m, r, 0x0000B8DAu, 6u) < 0) /* 0x00B8D2 move.w #$6 ; $a041 */
            return -1;
        r->a[7] += 2u;                         /* 0x00B8DA addq.l #$2,a7 */
        if ((r->d[0] & 0x80000000u) == 0u)     /* 0x00B8DC tst.l d0 ; bpl.w */
            return -1;                         /* 0x00B8F2 path */
    }
    if (line_a_a041(m, r, 0x0000B8EAu, 5u) < 0) /* 0x00B8E2 move.w #$5 ; $a041 */
        return -1;
    r->a[7] += 2u;                             /* 0x00B8EA addq.l #$2,a7 */
    if ((r->d[0] & 0x80000000u) == 0u)         /* 0x00B8EC tst.l d0 ; bmi.w */
        return -1;                             /* 0x00B8F2 path */
    push_word(m, r, 1u);                       /* 0x00B884 move.w #$1,-(a7) */
    r->sr = (uint16_t)(r->sr & 0xFF00u);       /* the task yield leaves the caller's mask */
    /* 0x00B888 dc.w $a010: task yield; the capture's post state is taken at
     * this instruction (execution resumes at 0x00B88C on a later frame). */
    return 0;
}
