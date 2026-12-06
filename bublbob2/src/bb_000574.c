/* ROM 0x000574: "wait" state step: drop the word argument of the preceding
 * Line-A $A010 pause, print the banner "WAIT A MOMENT %d" with D7 = 2 through the 0x000622
 * helper (Line-A $A045 row clear + $A00E print with D7), then push the
 * 0x3C-frame delay for the next pause, which starts at the $A010 trap.
 * Fixed: Line-A frames push SR with the mask raised (0x2700) and PC = trap+4,
 * and the dispatcher sets A0 = opcode+4 before the handler (so 0x0EE478 saves
 * 0x00000634, not the stale 0x404A48, in its movem frame at 41E7AA).
 */
#include "bb_auto.h"

/* ROM 0x0EA2BC: the 68020 Line-A exception frame is SR, PC, 0x0028 and the
 * pushed arguments start at A6+0xC; the dispatcher (0x0EA2BC) links A6 on
 * that frame, saves D0/A0 at A6-8/A6-4, calls the handler and restores them
 * (a handler returns its value in the A6-8 slot). */
static void line_a_frame(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc, uint16_t op, uint32_t *frame)
{
    uint32_t sv_a6 = r->a[6];

    r->a[7] -= 8u;
    wr16(m, r->a[7] + 0u, (uint16_t)(r->sr | 0x0700u)); /* exception raises the mask */
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    r->sr = (uint16_t)(r->sr | 0x0700u);        /* exception raises the interrupt mask */
    push_long(m, r, sv_a6);                     /* link a6,#0 */
    *frame = r->a[7];
    r->a[6] = *frame;
    r->a[7] -= 8u;                              /* movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    r->a[0] = ret_pc;                           /* 0x0EA2C4-0x0EA2CC: a0 = opcode+4 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (op & 0x007Fu); /* 0x0EA2D0 andi.w #$7f,d0 */
    push_long(m, r, 0x000EA2DAu);               /* jsr ([$ea2e4,pc,d0.w*4]) */
}

static void line_a_done(const f3mem_t *m, f3regs_t *r, uint32_t frame)
{
    r->d[0] = rd32(m, frame - 8u);              /* movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                   /* unlk a6 */
    r->sr = rd16(m, frame + 4u);                /* rte restores SR */
    r->a[7] = frame + 12u;
}

/* ROM 0x0EE438: Line-A 0xA045 handler. Clears the 128-byte text block of one
 * row (arg word at A6+0xC) at column D0 (0), leaving A5-0x78A8 = the block. */
static int sub_0EE438(const f3mem_t *m, f3regs_t *r, uint32_t frame)
{
    uint32_t a5 = r->a[5], a0;
    uint16_t d1;

    r->a[7] -= 4u;                              /* 0x0EE438 move.l d1,-(a7) */
    wr32(m, r->a[7], r->d[1]);
    r->d[0] &= 0xFFFF0000u;                     /* 0x0EE43A clr.w d0 */
    d1 = rd16(m, frame + 0x0Cu);                /* 0x0EE43C move.w $c(a6),d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;

    /* 0x0EE440 bsr.w 0x0EE84E: text RAM address of (D0 column, D1 row) */
    a0 = 0x0061C000u;                           /* 0x0EE84E lea.l $61c000.l,a0 */
    d1 &= 0x003Fu;                              /* 0x0EE854 andi.w #$3f,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[0] & 0x003Fu); /* 0x0EE858 */
    a0 += (uint32_t)(int32_t)(int16_t)(uint16_t)((r->d[0] & 0xFFFFu) * 2u); /* 0x0EE85C */
    d1 = (uint16_t)(d1 << 7);                   /* 0x0EE860 lsl.w #$7,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    a0 += (uint32_t)(int32_t)(int16_t)d1;       /* 0x0EE862 adda.w d1,a0 */
    wr32(m, a5 - 0x78A8u, a0);                  /* 0x0EE864 */
    r->d[1] = rd32(m, r->a[7]);                 /* 0x0EE868 rts ; 0x0EE44C move.l (a7)+,d1 */
    r->a[7] += 4u;
    r->a[0] = a0;

    r->d[0] = 0x0000001Fu;                      /* 0x0EE444 moveq #$1f,d0 */
    for (int i = 0; i < 32; i++) {              /* 0x0EE446 clr.l (a0)+ ; dbra d0 */
        wr32(m, a0, 0u);
        a0 += 4u;
    }
    r->d[0] &= 0xFFFF0000u;
    r->d[0] |= 0xFFFFu;
    r->a[0] = a0;
    return 0;                                   /* 0x0EE44E rts */
}

/* ROM 0x0EA2BC -> Bb_0EE478: Line-A 0xA00E formatted text print. */
static int line_a_a00e(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t frame;

    line_a_frame(m, r, ret_pc, 0x0Eu, &frame);
    if (Bb_0EE478(m, r) < 0)
        return -1;
    line_a_done(m, r, frame);
    return 0;
}

/* ROM 0x0EA2BC -> 0x0EE438: Line-A 0xA045 text row clear. */
static int line_a_a045(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t frame;

    line_a_frame(m, r, ret_pc, 0x45u, &frame);
    sub_0EE438(m, r, frame);
    line_a_done(m, r, frame);
    return 0;
}

/* ROM 0x000622: debug line: clear text row D0 (Line-A 0xA045, row 0x0D) and
 * print the banner at 0x000638 with D7 as "%d" (Line-A 0xA00E). */
static int sub_000622(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 0x000Du);                   /* 0x000622 move.w #$d,-(a7) */
    if (line_a_a045(m, r, 0x00062Au) < 0)       /* 0x000626 dc.w $a045 */
        return -1;
    push_word(m, r, (uint16_t)r->d[7]);         /* 0x00062A move.w d7,-(a7) */
    push_long(m, r, 0x00000638u);               /* 0x00062C pea.l $638(pc) */
    if (line_a_a00e(m, r, 0x000634u) < 0)       /* 0x000630 dc.w $a00e */
        return -1;
    r->a[7] += 8u;                              /* 0x000634 addq.l #$8,a7 */
    r->a[7] += 4u;                              /* 0x000636 rts */
    return 0;
}

int Bb_000574(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 2u;                              /* 0x000574 addq.l #2,a7 */
    r->d[7] = 2u;                              /* 0x000576 moveq #2,d7 */
    r->sr = (uint16_t)((r->sr & ~0x000Fu) | ((r->d[7] & 0x80000000u) ? 0x08u : 0u)
                       | ((r->d[7] & 0xFFFFFFFFu) == 0u ? 0x04u : 0u)); /* N/Z */
    push_long(m, r, 0x00057Eu);                 /* 0x000578 bsr.w $622 */
    if (sub_000622(m, r) < 0)
        return -1;
    push_word(m, r, 0x003Cu);                   /* 0x00057C move.w #$3c,-(a7) */

    return 0;                                   /* captured exit 0x000580 (Line-A $A010 pause) */
}
