/* ROM 0x0E9554: entry of the boot/main task: install the argument string
 * 0x0E9A48 as the callback at A5-0x7FF4 through Line-A $A01A (0x0E9B74),
 * fall through into 0x0E955C which installs 0x0E9A18 at A5-0x7FF0 through
 * Line-A $A019 (0x0E9B60), clear the "quit requested" byte A5-0x7ECE and
 * branch into the never-returning game loop 0x0E98E6.
 *
 * Captured region 0x0E9554-0x0E98E6 (injection exit at the branch target;
 * the loop resets A7 to 0x41F400 and never comes back, so the routine has no
 * return path).  The Line-A services leave their long argument on the stack,
 * so SP is entry SP - 8 at the exit.
 *
 * Fixed (stack check): the Line-A frames stack the caller's SR 0x2704
 * (supervisor, IPL mask 7, Z set), not the 0x0700 the handlers leave in r->sr. */
#include "bb_auto.h"

/* ROM 0x0EA2BC: Line-A dispatcher frame for one service (see bb_0004BA.c):
 * format-0 frame (SR, PC, $0028), link.w a6,#0, movem.l d0/a0,-(a7), then the
 * handler selected by (opcode & 0x7F); the dispatcher reloads D0/A0 and rtes,
 * so the pushed arguments stay on the stack at A6+0xC.. */
static int line_a(const f3mem_t *m, f3regs_t *r, uint32_t opc_pc, uint16_t opc,
                  int (*handler)(const f3mem_t *, f3regs_t *))
{
    const uint32_t sv_a6 = r->a[6];
    uint32_t frame;
    int rc;

    r->a[7] -= 8u;                              /* 0x0EA2BC exception frame */
    wr16(m, r->a[7] + 0u, 0x2704u);             /* SR: S=1, IPL=7, Z */
    wr32(m, r->a[7] + 2u, opc_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                     /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                              /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(opc & 0x007Fu); /* 0x0EA2D0 andi.w #$7f */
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

int Bb_0E9554(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000E9A48u);               /* 0x0E9554 pea.l $e9a48(pc) */
    if (line_a(m, r, 0x000E955Cu, 0xA01Au, Bb_0E9B74) < 0) /* 0x0E9558 */
        return -1;

    push_long(m, r, 0x000E9A18u);               /* 0x0E955C pea.l $e9a18(pc) */
    if (line_a(m, r, 0x000E9564u, 0xA019u, Bb_0E9B60) < 0) /* 0x0E9560 */
        return -1;

    wr8(m, r->a[5] - 0x7ECEu, 0u);              /* 0x0E9564 clr.b -$7ece(a5) */
    r->sr = (uint16_t)((r->sr & ~0x0Fu) | 0x0004u); /* CLR sets Z, clears NVC */
    /* 0x0E9568 bra.w 0x0E98E6 (exit PC): the main loop never returns. */
    return 0;
}
