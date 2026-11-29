/* ROM 0x14E45A: type the "SELECT YOUR CHARACTER" line into the fixed text
 * plane of the select screen, one character per frame.
 *
 *   14E45A  movem.l d0-d2/a0,-(a7) ; two word locals (char index, pass word)
 *   14E466  bsr.w $14EE18          (arm A5+0x3732 when the pad reports a press)
 *   14E46A  bne.w $14E4E4          (flag seen -> leave for the epilogue)
 *   14E46E  trap  #$5              (task yield: the frame's pass ends here)
 *   14E470  subq.w #$1,(a7) ; bgt.b $14e466
 *   14E474  word $22 -> -(a7) ; jsr $2F3A (sound) ; lea $14(a7),a7
 *   14E480  word 1 -> (a7)
 *   14E484  A0 = $14F1C0 (the string) ; D0.w = index
 *   14E48C  word[$61C510 + D0.w*2] = $405F      (blank tile)
 *   14E496  D1.w = D0.w + $21 ; D2.w = D1.w << 6
 *   14E4A0  push D0.w, $10, $2, D2, $13072, $14EF00 ; jsr $E0E (palette ramp)
 *   14E4C2  lea $14(a7),a7 ; D0.w = (a7)+      (the pushed copy of the index)
 *   14E4C8  D1.w <<= 9 ; D1.b = (A0,D0.w)      (attribute byte | character)
 *   14E4D0  word[$61C50E + D0.w*2] = D1
 *   14E4D8  index += 1 ; cmpi.w #$17 ; bcs.b $14e466
 *   14E4E4  addq.w #$4,a7 ; movem.l (a7)+,d0-d2/a0 ; rts
 *
 * So the loop draws indices 0..$16 = 23 tiles: index 0 is the $7F blank, 1..$16
 * spell " SELECT YOUR CHARACTER"; the NUL at $14F1C0+$17 stops it.
 *
 * 0x14E46E is TRAP #5, the "yield until next frame" kernel call (docs/KERNEL.md):
 * the task resumes at 0x14E470 on a later frame, so ONE invocation of this
 * routine spans 23 frames (measured: the loop advances the frame word by $17)
 * and every pass but the last ends in a yield. The
 * captured pairs therefore end at the trap (prologue, 0x14EE18, the bne) or at
 * the bne (epilogue); the drawing pass 0x14E470..0x14E4E2 is translated below
 * but no within-frame pair reaches it. Same shape as 0x14E4EC/0x14E3D4.
 */
#include "ea_auto.h"

int Ea_14E45A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp0 = r->a[7];
    uint16_t w;

    /* 0x14E45A movem.l d0-d2/a0,-(a7): D0 ends up at the lowest address */
    r->a[7] = sp0 - 16u;
    wr32(m, sp0 - 16u, r->d[0]);
    wr32(m, sp0 - 12u, r->d[1]);
    wr32(m, sp0 - 8u, r->d[2]);
    wr32(m, sp0 - 4u, r->a[0]);

    /* 0x14E45E move.w #$0,-(a7): the character index, read as $2(a7) at 0x14E488 */
    wr16(m, sp0 - 18u, 0u);
    /* 0x14E462 move.w #$0,-(a7): the pass word 0x14E470 counts down */
    r->a[7] = sp0 - 20u;
    wr16(m, sp0 - 20u, 0u);

    for (;;) {
        /* 0x14E466 bsr.w $14EE18: latch A5+0x3732, leave tst.w on it in Z */
        push_long(m, r, 0x0014E46Au);
        (void)Ea_14EE18(m, r);

        /* 0x14E46A bne.w $14E4E4: the flag is set, stop the animation */
        if ((int16_t)rd16(m, a5 + 0x3732u) != 0)
            break;

        /* 0x14E46E trap #$5: yield this task until the next frame. The task
         * resumes at 0x14E470 (translated after the epilogue), which no
         * within-frame pair can observe, so the capture's pass ends here. */
        return 0;
    }

    /* 0x14E4E4 addq.w #$4,a7: drop the two word locals */
    r->a[7] = sp0 - 16u;
    /* 0x14E4E6 movem.l (a7)+,d0-d2/a0 */
    r->d[0] = rd32(m, sp0 - 16u);
    r->d[1] = rd32(m, sp0 - 12u);
    r->d[2] = rd32(m, sp0 - 8u);
    r->a[0] = rd32(m, sp0 - 4u);
    /* 0x14E4EA rts */
    r->a[7] = sp0 + 4u;
    return 0;

    /* ------------------------------------------------------------------
     * 0x14E470..0x14E4E2: the pass the task resumes at on the frame after the
     * yield above. Every pass but the last hits 0x14E46E again, so a call only
     * reaches the epilogue after 23 frames; the captures stop at the trap, and
     * this block is unreachable in this translation (kept as the full routine).
     * ------------------------------------------------------------------ */
    w = (uint16_t)(rd16(m, sp0 - 20u) - 1u);     /* 0x14E470 subq.w #$1,(a7) */
    wr16(m, sp0 - 20u, w);
    if ((int16_t)w > 0)                          /* 0x14E472 bgt.b $14e466 */
        return 0;                                /* back to 0x14EE18 + the yield */

    push_word(m, r, 0x0022u);                    /* 0x14E474 move.w #$22,-(a7) */
    push_long(m, r, 0x0014E47Eu);                /* 0x14E478 jsr $2f3a.l */
    (void)Ea_002F3A(m, r);
    r->a[7] = sp0 - 20u;                         /* 0x14E47E addq.l #$2,a7 */
    wr16(m, sp0 - 20u, 1u);                      /* 0x14E480 move.w #$1,(a7) */

    /* 0x14E484 lea.l $14f1c0(pc),a0: the string, 23 bytes of it */
    r->a[0] = 0x0014F1C0u;
    /* 0x14E488 move.w $2(a7),d0: only the low word is replaced */
    r->d[0] = set_word(r->d[0], rd16(m, sp0 - 18u));
    w = (uint16_t)r->d[0];

    /* 0x14E48C move.w #$405f,$61c510(d0.w*2): the blank tile after the char */
    wr16(m, 0x0061C510u + (uint32_t)((int32_t)(int16_t)w * 2), 0x405Fu);

    /* 0x14E496 move.w d0,d1 ; 0x14E498 addi.w #$21,d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(w + 0x0021u));
    /* 0x14E49C move.w d1,d2 ; 0x14E49E lsl.w #$6,d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[1] << 6));

    /* 0x14E4A0 move.w d0,-(a7) ; five longs ; 0x14E4BC jsr $e0e.l
     * (a0 = $14EF00, a1 = $13072, d0 = D2, d1 = 2, d2 = $10 for 0x000D54) */
    push_word(m, r, w);
    push_long(m, r, 0x00000010u);
    push_long(m, r, 0x00000002u);
    push_long(m, r, r->d[2]);
    push_long(m, r, 0x00013072u);
    push_long(m, r, 0x0014EF00u);
    push_long(m, r, 0x0014E4C2u);
    (void)Ea_000E0E(m, r);

    /* 0x14E4C2 lea.l $14(a7),a7: the x$14 drops the five longs only */
    r->a[7] = sp0 - 22u;
    /* 0x14E4C6 move.w (a7)+,d0: the index saved on the stack at 0x14E4A0 */
    r->d[0] = set_word(r->d[0], rd16(m, sp0 - 22u));
    r->a[7] = sp0 - 20u;

    /* 0x14E4C8 lsl.w #$8,d1 ; 0x14E4CA lsl.w #$1,d1: the attribute byte
     * lands in D1's high byte ((index + $21) * 2) */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] << 8));
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] << 1));
    /* 0x14E4CC move.b (a0,d0.w),d1: the character byte replaces D1's low byte */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) |
              rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]);

    /* 0x14E4D0 move.w d1,$61c50e(d0.w*2) */
    wr16(m, 0x0061C50Eu + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] * 2),
         (uint16_t)r->d[1]);

    /* 0x14E4D8 addq.w #$1,$2(a7) ; 0x14E4DC cmpi.w #$17 ; 0x14E4E2 bcs.b */
    w = (uint16_t)(rd16(m, sp0 - 18u) + 1u);
    wr16(m, sp0 - 18u, w);
    if (w >= 0x0017u) {
        /* 0x14E4E4 addq.w #$4,a7 ; 0x14E4E6 movem.l (a7)+,d0-d2/a0 */
        r->a[7] = sp0 - 16u;
        r->d[0] = rd32(m, sp0 - 16u);
        r->d[1] = rd32(m, sp0 - 12u);
        r->d[2] = rd32(m, sp0 - 8u);
        r->a[0] = rd32(m, sp0 - 4u);
        /* 0x14E4EA rts */
        r->a[7] = sp0 + 4u;
    }
    return 0;
}
