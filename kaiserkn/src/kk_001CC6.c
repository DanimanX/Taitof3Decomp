/* ROM 0x001CC6: if bit 3 of D5 is set, scan downward from A1 for a word
 * equal to the value at (A1); if found, OR 0x200 into it. */
#include "kk_auto.h"

int Kk_001CC6(const f3mem_t *m, f3regs_t *r)
{
    /* 0x001CC6  btst.b #$3, d5 */
    if (!(r->d[5] & 0x08)) {
        /* 0x001CCA  beq.b $1cce -> falls through to 0x001CCE (clr.w d0) */
        /* Actually beq goes to 0x1CCE which is move.w d0,-(a1) ... wait,
           let me re-check: beq.b $1cce jumps to 0x1CCE.
           But 0x1CCC is clr.w d0 and 0x1CCE is move.w d0,-(a1).
           So beq skips clr.w d0 and goes to move.w d0,-(a1).
           Hmm, but d0 is not cleared in that path. Let me re-read.
           
           Actually looking again:
           001CC6  btst.b #$3, d5
           001CCA  beq.b $1cce
           001CCC  clr.w d0
           001CCE  move.w d0, -(a1)
           
           beq.b $1cce jumps to 0x1CCE, skipping clr.w d0.
           So if bit 3 is clear, we skip the clr.w and go to move.w d0,-(a1).
           
           Wait, that doesn't make sense with the overall logic. Let me re-read
           the disassembly more carefully.
           
           Actually the beq target is $1cce which is the move.w instruction.
           So when bit 3 of D5 is 0, we jump to 0x1CCE (move.w d0,-(a1)).
           When bit 3 is 1, we fall through to 0x1CCC (clr.w d0).
           
           Hmm, but that seems backwards for a "check and skip" pattern.
           Let me just faithfully translate the control flow.
        */
        goto beq_target;
    }
    /* 0x001CCC  clr.w d0 */
    r->d[0] &= 0xFFFF0000u;

beq_target:
    /* 0x001CCE  move.w d0, -(a1) */
    r->a[1] -= 2u;
    wr16(m, r->a[1], (uint16_t)r->d[0]);

loop_start:
    /* 0x001CD0  tst.w -(a1) */
    r->a[1] -= 2u;
    {
        uint16_t val = rd16(m, r->a[1]);
        /* 0x001CD2  beq.b $1cda */
        if (val == 0u) {
            goto rts_label;
        }
        /* 0x001CD4  ori.w #$200, (a1) */
        wr16(m, r->a[1], val | 0x0200u);
        /* 0x001CD8  bra.b $1cd0 */
        goto loop_start;
    }

rts_label:
    /* 0x001CDA  rts */
    r->a[7] = r->a[7] + 4u;
    return 0;
}
