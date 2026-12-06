/* ROM 0x0E954C: hand the frame to a fresh scheduler setup: set the task
 * scheduler's rate to 0x100 (Line-A 0xA040 -> 0x0E9740), install the two
 * per-frame callbacks by storing 0x0E9A48 into A5-0x7FF4 (Line-A 0xA01A ->
 * 0x0E9B74) and 0x0E9A18 into A5-0x7FF0 (Line-A 0xA019 -> 0x0E9B60), clear
 * the "stop" byte A5-0x7ECE and jump into the scheduler main loop at
 * 0x0E98E6 (`bra.w`).  The routine never returns to its caller: the capture's
 * post state is taken at 0x0E98E6 with SP = entry - 10 (the two peas and the
 * rate word are still on the stack, the Line-A services leave them there).
 *
 *   0E954C  move.w #$100,-(a7) ; dc.w $a040              (rate, one word arg)
 *   0E9554  pea.l $e9a48(pc) ; dc.w $a01a                (A5-0x7FF4 callback)
 *   0E955C  pea.l $e9a18(pc) ; dc.w $a019                (A5-0x7FF0 callback)
 *   0E9564  clr.b -$7ece(a5)
 *   0E9568  bra.w $e98e6                                  (scheduler loop)
 *
 * D0 ends as the old A5-0x7FF0 callback: the 0xA019 handler saves the
 * previous callback over the dispatcher's saved-D0 slot (A6-8), so the
 * dispatcher's movem.l (a7)+,d0/a0 restores that value into D0 (A0 keeps its
 * entry value).
 *
 * Fixed (stack check): the Line-A frames stack the caller's SR 0x2000
 * (supervisor, IPL mask 0, CCR 0), not the CCR the handlers leave in r->sr. */
#include "bb_auto.h"

/* ROM 0x0EA2BC: Line-A dispatcher frame for one service.  The 68020 stacks
 * SR, PC and the format word; link.w a6,#0 and movem.l d0/a0 follow, then
 * the opcode word at the stacked PC selects the handler ((opcode & 0x7F) * 4
 * into the table at 0x0EA2E4) and D0 = opcode & 0x7F.  The handler is called
 * through jsr 0x0EA2DA; the dispatcher then reloads D0/A0 from the frame
 * (A6-8 / A6-4) and rtes to opcode+4, so the pushed arguments stay on the
 * stack. */
static int line_a(const f3mem_t *m, f3regs_t *r, uint32_t opc_pc, uint16_t opc,
                  int (*handler)(const f3mem_t *, f3regs_t *))
{
    const uint32_t sv_a6 = r->a[6];
    uint32_t frame;
    int rc;

    r->a[7] -= 8u;                              /* 0x0EA2BC exception frame */
    wr16(m, r->a[7] + 0u, 0x2000u);             /* SR: S=1, IPL=0, CCR 0 */
    wr32(m, r->a[7] + 2u, opc_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                     /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                              /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    /* 0x0EA2C4 movea.l $6(a6),a0: A0 = the stacked PC (the Line-A opcode);
     * 0x0EA2C8 move.w (a0)+,d0 reads it, 0x0EA2CA addq.l #$2,a0 skips the
     * filler word, 0x0EA2CC stores the advanced PC back into the frame. */
    r->a[0] = opc_pc;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | opc;
    r->a[0] += 4u;
    wr32(m, frame + 6u, r->a[0]);               /* 0x0EA2CC move.l a0,$6(a6) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[0] & 0x007Fu); /* 0x0EA2D0 */
    push_long(m, r, 0x000EA2DAu);               /* 0x0EA2D4 jsr ([$ea2e4,pc,d0.w*4]) */
    rc = handler(m, r);
    if (rc < 0)
        return -1;
    r->d[0] = rd32(m, frame - 8u);              /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                   /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
    r->a[7] = frame + 12u;
    return 0;
}

int Bb_0E954C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    push_word(m, r, 0x0100u);                   /* 0x0E954C move.w #$100,-(a7) */
    if (line_a(m, r, 0x000E9550u, 0xA040u, Bb_0E9740) < 0) /* 0x0E9550 dc.w $a040 */
        return -1;
    push_long(m, r, 0x000E9A48u);               /* 0x0E9554 pea.l $e9a48(pc) */
    if (line_a(m, r, 0x000E9558u, 0xA01Au, Bb_0E9B74) < 0) /* 0x0E9558 dc.w $a01a */
        return -1;
    push_long(m, r, 0x000E9A18u);               /* 0x0E955C pea.l $e9a18(pc) */
    if (line_a(m, r, 0x000E9560u, 0xA019u, Bb_0E9B60) < 0) /* 0x0E9560 dc.w $a019 */
        return -1;
    wr8(m, a5 - 0x7ECEu, 0u);                   /* 0x0E9564 clr.b -$7ece(a5) */
    /* 0x0E9568 bra.w $e98e6: control leaves for the scheduler main loop
     * (0x0E98E6: lea $41f400,a7 ; andi.w #$f0ff,sr ; jsr $f4ef6 ...), which
     * is not part of this routine and never comes back; capture post is
     * 0x0E98E6. */
    return 0;
}
