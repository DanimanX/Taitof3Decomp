/* ROM 0x0A8156: script-engine action (op0 of the object script interpreter)
 * that re-arms an object only when the global progression counter word at
 * A5-0x60CA (0x401F36) is nonzero: it points the object's script cursor
 * +0x1C at the table 0x0A8DB4, points its scratch/work field +0x20 at its own
 * area A4+0x34, and clears the per-tick countdown word +0x44.  With the
 * counter zero it returns without touching anything (not even A0).
 *
 *   0A8156  tst.w  -$60CA(A5)
 *   0A815A  beq.b  0A8170
 *   0A815C  move.l #$A8DB4,$1C(A4)
 *   0A8164  lea.l  $34(A4),A0
 *   0A8168  move.l A0,$20(A4)
 *   0A816C  clr.w  $44(A4)
 *   0A8170  rts
 *
 * Who calls it: no jsr/bsr in the image names 0x0A8156 (the only long
 * 0x000A8156 is the script-stream pointer at 0x0A9D1A).  The dispatch is the
 * script interpreter: 0x4070 move.w (A3)+,D0 ; jmp 0x407E(PC,D0.w), whose
 * opcode-0 handler at 0x40B2 is
 *   0040B2  205B           movea.l (A3)+,A0     ; fetch the routine address
 *   0040B4  294B 001C      move.l  A3,$1C(A4)   ; stash the stream cursor
 *   0040B8  4E90           jsr     (A0)
 *   0040BA  266C 001C      movea.l $1C(A4),A3   ; (this routine just replaced
 *                                             ;  +0x1C, so the stream jumps)
 * A capture of the real entry shows exactly that: A0 = 0x000A8156,
 * A3 = 0x0A9D1E (4 past the pointer), A4 = 0x402390.  Gameplay does reach the
 * entry, but only ever with 0x401F36 = 0 (written 0 by the boot init at
 * 0x3E64 and advanced 0..2 by 0x4252/0x4272), so the body never runs.
 * 0x0A813A is the same tail without the guard, plus bfclr on A4+0x5E.
 *
 * Leaf: no calls, no stack use. */
#include "ea_auto.h"

int Ea_0A8156(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];

    if (rd16(m, r->a[5] - 0x60CAu) != 0u) {        /* 0x0A8156 tst.w ; 0x0A815A beq */
        wr32(m, a4 + 0x1Cu, 0x000A8DB4u);          /* 0x0A815C move.l #$a8db4,$1c(a4) */
        r->a[0] = a4 + 0x34u;                      /* 0x0A8164 lea.l $34(a4),a0 */
        wr32(m, a4 + 0x20u, r->a[0]);              /* 0x0A8168 move.l a0,$20(a4) */
        wr16(m, a4 + 0x44u, 0u);                   /* 0x0A816C clr.w $44(a4) */
    }

    r->a[7] = sp + 4u;                             /* 0x0A8170 rts pops the caller's PC */
    return 0;
}
