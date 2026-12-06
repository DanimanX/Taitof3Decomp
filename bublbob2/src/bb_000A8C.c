/* ROM 0x000A8C: step of a boot/attract task body: ask 0x0015D0 whether a game
 * can start. When it can (D0.b != 0xFF) the task releases slot 5 through
 * Line-A 0xA042 and runs 0x0013B4 (0x000A9C-0x000AA6). Otherwise it drops the
 * word it was entered with, requests slot 5 through Line-A 0xA041 (handler
 * 0x0E974C, which also loads that slot's long into D0 through the dispatcher's
 * saved register) and unpacks the word argument.
 * The capture (0xFF path, to 0x000AB4) shows D0 = the slot long 0x80040000;
 * Stack fix: Line-A frame SR word; trap resume PC (= opcode+4).
 * the following `bmi` (taken) and the 0xA042 path are not covered. */
#include "bb_auto.h"

/* 0x0EA2BC Line-A frame: SR, return PC, 0x0028, then link A6 on it; the pushed
 * arguments start at A6+0xC. The handler may overwrite the saved D0/A0 (that is
 * how 0xA038/0xA041 return a value). */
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

int Bb_000A8C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t frame;

    r->a[7] += 2u;                             /* 0x000A8C addq.l #$2,a7 */
    push_long(m, r, 0x00000A92u);              /* 0x000A8E jsr $15d0(pc) */
    if (Bb_0015D0(m, r) < 0)
        return -1;
    if ((r->d[0] & 0xFFu) != 0xFFu)            /* 0x000A92 cmpi.b #$ff,d0 ; beq 0x000AAA */
        return -1;                             /* 0x000A98-0x000AA6 ($A042 + 0x0013B4), not captured */
    push_word(m, r, 5u);                       /* 0x000AAA move.w #$5,-(a7) */
    line_a_frame(m, r, 0x000AB2u, &frame);   /* 0x000AAE dc.w $a041 -> 0x0E974C */
    if (Bb_0E974C(m, r) < 0)
        return -1;
    line_a_done(m, r, frame);
    /* 0x000AB0 nop */
    r->a[7] += 2u;                             /* 0x000AB2 addq.l #$2,a7 */
    /* 0x000AB4 tst.l d0 ; 0x000AB6 bmi 0x000A84 (taken with the captured
     * 0x80040000): the capture's post state is taken here. */
    return 0;
}
