/* ROM 0x0E91EC: clear the text-RAM word at 0x621000 to 0x00F0, then fill
 * 0x1000 words (0x2000 bytes) of text RAM from 0x621002 with the repeated
 * word of the ROM table at 0x0E926E through Line-A $A01B (handler 0x0ED962,
 * stride descriptor src step 0, dst step 2, width 2).
 *
 * Fixed (stack check): the Line-A frame stacks SR 0x2700 (supervisor, IPL
 * mask 7, CCR 0) instead of r->sr, which the harness seeds with 0. */
#include "bb_auto.h"

/* 0x0EA2BC Line-A frame: SR, PC, 0x0028, then link A6; the pushed arguments
 * start at A6+0xC (the last push is nearest the trap). */
static void line_a_frame(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc, uint32_t *frame)
{
    uint32_t sv_a6 = r->a[6];

    r->a[7] -= 8u;
    wr16(m, r->a[7] + 0u, 0x2700u);             /* SR: S=1, IPL=7, CCR 0 */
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

int Bb_0E91EC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t frame;

    r->a[0] = 0x00621000u;                      /* 0x0E91EC lea.l $621000.l,a0 */
    wr16(m, r->a[0], 0x00F0u);                  /* 0x0E91F2 move.w #$f0,(a0)+ */
    r->a[0] = 0x00621002u;
    push_long(m, r, 0x000E926Eu);               /* 0x0E91F6 pea.l $e926e(pc) */
    push_long(m, r, r->a[0]);                   /* 0x0E91FA pea.l (a0) */
    push_word(m, r, 0x1000u);                   /* 0x0E91FC move.w #$1000,-(a7) */
    push_long(m, r, 0x00020000u);               /* 0x0E9200 move.l #$20000,-(a7) */
    push_word(m, r, 0x0002u);                   /* 0x0E9206 move.w #$2,-(a7) */

    /* 0x0E920A dc.w $a01b -> 0x0ED962 strided copy descriptor */
    line_a_frame(m, r, 0x0E920Eu, &frame);
    if (Bb_0ED962(m, r) < 0)
        return -1;
    line_a_done(m, r, frame);

    r->a[7] += 0x10u;                           /* 0x0E920E adda.w #$10,a7 */
    r->a[7] += 4u;                              /* 0x0E9212 rts */
    return 0;
}
