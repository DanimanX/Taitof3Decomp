/* ROM 0x00EC3E: sibling of 0x00EA44 (src/bb_00EA44.c): suspend task 5
 * through Line-A $A015, seed the effect object at A5-0x6EB8 (0x401148) -
 * state 0x84, display word +0x10 = 0, tile +4 = 0x11C5, +0x12 = 0xF800,
 * x = 0xA0, y = 0x120 - copy the music request word A5+0x20C4 to A5+0x20C6
 * and, outside the in-game pause states, queue sound 0x9A (0x045B5C); then push
 * the 1-frame delay for the following Line-A $A010 yield. The rest of the
 * routine (0x00ECA2+) runs on later frames after that yield.
 * Capture: injected call, exit PC 0x00EC9E (the $A010 trap), so the fragment
 * ends with A7 = entry SP - 2 and the delay word 1 at [SP]; it does not rts. */
#include "bb_auto.h"

/* ROM 0x0EA2BC: 68020 Line-A frame (SR, PC, 0x0028) plus the dispatcher's
 * link/movem, so a handler sees its arguments at A6+0xC and returns through
 * the A6-8 slot (same model as bb_0004F6.c). */
static void line_a_frame(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc, uint32_t *frame)
{
    uint32_t sv_a6 = r->a[6];

    r->a[7] -= 8u;
    wr16(m, r->a[7] + 0u, 0x2700u);          /* SR at the trap */
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                     /* link a6,#0 */
    *frame = r->a[7];
    r->a[6] = *frame;
    r->a[7] -= 8u;                              /* movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    push_long(m, r, 0x000EA2DAu);               /* jsr ([$ea2e4,pc,d0.w*4]) */
}

static void line_a_done(const f3mem_t *m, f3regs_t *r, uint32_t frame)
{
    r->d[0] = rd32(m, frame - 8u);              /* movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                   /* unlk a6 ; rte */
    r->a[7] = frame + 12u;
}

/* 0x0EA2E4[0x15] -> ROM 0x0E96CE: set the suspend flag (bit 2) of task
 * [A6+0xC] in the task table at A5-0x7FE4 and return to the dispatcher. */
static int line_a_a015(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t frame;

    line_a_frame(m, r, ret_pc, &frame);
    if (Bb_0E96CE(m, r) < 0)
        return -1;
    line_a_done(m, r, frame);
    return 0;
}

int Bb_00EC3E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6;

    push_word(m, r, 5u);                       /* 0x00EC3E move.w #$5,-(a7) */
    if (line_a_a015(m, r, 0x00EC46u) < 0)      /* 0x00EC42 dc.w $a015 */
        return -1;
    r->a[7] += 2u;                             /* 0x00EC46 addq.l #$2,a7 */
    a6 = a5 - 0x6EB8u;                         /* 0x00EC48 lea.l -$6eb8(a5),a6 */
    r->a[6] = a6;
    wr8(m, a6, 0x84u);                         /* 0x00EC4C move.b #$84,(a6) */
    wr16(m, a6 + 0x10u, 0u);                   /* 0x00EC50 move.w #$0,$10(a6) */
    wr16(m, a6 + 0x06u, 0x00A0u);              /* 0x00EC56 move.w #$a0,$6(a6) */
    wr16(m, a6 + 0x0Au, 0x0120u);              /* 0x00EC5C move.w #$120,$a(a6) */
    wr16(m, a6 + 0x04u, 0x11C5u);              /* 0x00EC62 move.w #$11c5,$4(a6) */
    wr8(m, a6 + 0x0Eu, 0u);                    /* 0x00EC68 move.b #$0,$e(a6) */
    wr16(m, a6 + 0x12u, 0u);                   /* 0x00EC6E move.w #$0,$12(a6) */
    wr16(m, a6 + 0x12u, 0xF800u);              /* 0x00EC74 addi.w #$f800,$12(a6) */
    wr16(m, a5 + 0x20C6u, rd16(m, a5 + 0x20C4u)); /* 0x00EC7A move.w $20c4(a5),$20c6(a5) */
    if (rd8(m, a5 + 0x021Cu) == 0u || rd8(m, a5 - 0x326Bu) == 2u) {
        wr16(m, a5 + 0x20C8u, 0x009Au);        /* 0x00EC8E move.w #$9a,$20c8(a5) */
        push_long(m, r, 0x00EC9Au);            /* 0x00EC94 jsr $45b5c.l */
        if (Bb_045B5C(m, r) < 0)
            return -1;
    }
    push_word(m, r, 1u);                       /* 0x00EC9A move.w #$1,-(a7) */
    /* 0x00EC9E dc.w $a010 -> yield; the capture's post state is here
     * (0x00ECA2 resumes on a later frame). */
    return 0;
}
