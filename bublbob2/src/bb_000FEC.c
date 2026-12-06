/* ROM 0x000FEC: continuation of the state handler 0x000FD0 after its
 * Line-A $A010 yield at 0x000FE8: discard the yield's delay word, poll the
 * task-4 state word (A5-0x7FE4+0x40 = 0x40005C) through Line-A $A041 and,
 * when its bit 31 is clear, clear the pause flags (0x00151E) and ask
 * 0x0015D0 whether a game may start. With bit 31 set it goes back to the
 * 0x000FD2 wait loop (outside this entry).
 * 0x000FEE reads the ROM word 0x308, which is 0 in this image, so the
 * 0x000FF6 palette write is never reached.
 * Capture: injected call with exit PC 0x00101C (the cmpi.b after the two
 * jsr), F3_POKE32=40005C=02030001 to clear bit 31 of the polled task word.
 * Stack fix: Line-A frame SR word; trap resume PC (= opcode+4).
 * The fragment does not rts. */
#include "bb_auto.h"

/* ROM 0x0EA2BC: 68020 Line-A frame (SR, PC, 0x0028) plus the dispatcher's
 * link/movem, so a handler sees its arguments at A6+0xC and returns through
 * the A6-8 slot (same model as bb_0004F6.c). */
static void line_a_frame(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc, uint32_t *frame)
{
    uint32_t sv_a6 = r->a[6];

    r->a[7] -= 8u;
    wr16(m, r->a[7] + 0u, 0x2700u);
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                     /* link a6,#0 */
    *frame = r->a[7];
    r->a[6] = *frame;
    r->a[7] -= 8u;                              /* movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    r->a[0] = ret_pc;   /* 0x0EA2C4-0x0EA2CC movea/move.w/addq: a0 = opcode+4 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, ret_pc - 4u) & 0x007Fu); /* 0x0EA2D0 andi.w #$7f,d0 */
    push_long(m, r, 0x000EA2DAu);               /* jsr ([$ea2e4,pc,d0.w*4]) */
}

static void line_a_done(const f3mem_t *m, f3regs_t *r, uint32_t frame)
{
    r->d[0] = rd32(m, frame - 8u);              /* movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                   /* unlk a6 ; rte */
    r->a[7] = frame + 12u;
}

/* 0x0EA2E4[0x41] -> ROM 0x0E974C: copy the long of task slot [A6+0xC] at
 * A5-0x7FE4 into the frame's D0 slot, i.e. the caller's D0 becomes that
 * long; the handler returns to the dispatcher (0x0EA2DA). */
static int line_a_a041(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t frame;

    line_a_frame(m, r, ret_pc, &frame);
    if (Bb_0E974C(m, r) < 0)
        return -1;
    line_a_done(m, r, frame);
    return 0;
}

int Bb_000FEC(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 2u;                             /* 0x000FEC addq.l #$2,a7 */
    if (rd16(m, 0x00000308u) != 0u) {          /* 0x000FEE tst.w $308.l ; 0x000FF4 beq 0x1000 */
        /* 0x000FF6 move.l #$ff0000,$4403bc.l (no capture reaches it: ROM 0x308 is 0) */
        wr32(m, 0x004403BCu, 0x00FF0000u);
    }
    push_word(m, r, 4u);                       /* 0x001000 move.w #$4,-(a7) */
    if (line_a_a041(m, r, 0x001008u) < 0)      /* 0x001004 dc.w $a041 */
        return -1;
    r->a[7] += 2u;                             /* 0x001008 addq.l #$2,a7 */
    if ((int32_t)r->d[0] >= 0) {               /* 0x00100A tst.l d0 ; 0x00100C bmi 0xfd2 */
        push_long(m, r, 0x001014u);            /* 0x001010 jsr $151e(pc) */
        if (Bb_00151E(m, r) < 0)
            return -1;
        push_long(m, r, 0x001018u);            /* 0x001014 jsr $15d0(pc) */
        if (Bb_0015D0(m, r) < 0)
            return -1;
    }
    /* 0x00101C cmpi.b #$ff,d0: end of the captured fragment (bit 31 set
     * would jump to the 0x000FD2 wait loop instead; no capture takes it). */
    return 0;
}
