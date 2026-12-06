/* ROM 0x0E9BEC: 68020 Line-F (coprocessor) exception stub — save A0, load the
 * "Line-F" message string 0x0EA1EE and jump into the shared text-op tail
 * 0x0E9BF6 (Bb_0E9BF6: fill the text row through 0x00A7A0, clear the character
 * map with Line-A 0xA002 and queue the 0xA008 draw with the string). The
 * capture stops at 0x0E9C0A, before the argument pushes: A0 = 0x0EA1EE and the
 * pushed A0 still at SP-4 (SP = entry SP - 4).
 * Fix: the shared 0x0E9BF6 tail is inlined (h_0E9BF6) with the corrected
 * Line-A 0xA002 frame: SR 0x2700 and stacked PC = opcode + 4 = 0x0E9C0A. */
#include "bb_auto.h"

/* SR the 68020 stacks on a Line-A trap in this context: supervisor, IPL 7
 * (the tail is reached from the trace/Line-F stubs). The harness does not
 * carry SR, and the ROM never writes it before the trap. */
#define TRAP_SR 0x2700u

/* 0x0EA2BC Line-A frame: SR, return PC, 0x0028, then link A6 on it; the pushed
 * arguments start at A6+0xC. The handler may overwrite the saved D0/A0. */
static void line_a_frame(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc, uint32_t *frame)
{
    uint32_t sv_a6 = r->a[6];

    r->a[7] -= 8u;
    wr16(m, r->a[7] + 0u, (uint16_t)TRAP_SR);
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

static int h_0E9BF6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t frame;

    if (rd32(m, 0x00000304u) != 0u)             /* 0x0E9BF6 tst.l $304.w ; beq 0x0E9C00 */
        return -1;                              /* 0x0E9BFC dc.w $a07f, never in this ROM */
    push_long(m, r, 0x000E9C00u);               /* 0x0E9C00 jsr $a7a0.l */
    if (Bb_00A7A0(m, r) < 0)
        return -1;
    line_a_frame(m, r, 0x000E9C0Au, &frame);    /* 0x0E9C06 dc.w $a002 -> 0x0EEA46 ; stacked PC = opcode+4 */
    if (Bb_0EEA46(m, r) < 0)
        return -1;
    line_a_done(m, r, frame);
    /* 0x0E9C08 nop ; 0x0E9C0A move.w #$0,-(a7) ... 0x0E9C16 pea.l (a0) ;
     * 0x0E9C18 dc.w $a008: the capture's post state is taken at 0x0E9C0A. */
    return 0;
}

int Bb_0E9BEC(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 4u;                             /* move.l a0,-(a7) */
    wr32(m, r->a[7], r->a[0]);
    r->a[0] = 0x000EA1EEu;                     /* lea.l (pc),a0 */
    return h_0E9BF6(m, r);                     /* bra.w $e9bf6 */
}
