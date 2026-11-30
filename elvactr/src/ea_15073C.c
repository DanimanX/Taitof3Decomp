/* ROM 0x15073C: release the block whose pointer sits at A4+0xD6.  If that long
 * is null there is nothing to do; otherwise A0 = the pointer and the pointed-to
 * long is cleared (the allocator's free marker).  Both callers (0x15611C, after
 * the countdown at A4+0x56 expires, and 0x15ECE2) follow with "clr.l $40(a4)",
 * so this is the object's block-free step.  All five saved registers are
 * restored, so only the pointed-to long and the stack below the entry SP change:
 *
 *   15073C  movem.l d0-d2/a0-a1,-(a7)   (bytes 48 E7 E0 C0)
 *   150740  tst.l   $d6(a4)
 *   150744  beq.w   0x15074E
 *   150748  movea.l $d6(a4),a0
 *   15074C  clr.l   (a0)
 *   15074E  movem.l (a7)+,d0-d2/a0-a1
 *   150752  rts
 *
 * Capture: injected at hook 0x0105B8 with A4=0x400800, A4+0xD6 poked to
 * 0x400C00 and (0x400C00) poked to 0xDEADBEEF each frame -> the branch is taken
 * and the long at 0x400C00 is cleared (20 pairs).  An empty function leaves
 * 0xDEADBEEF there and fails. */
#include "ea_auto.h"

int Ea_15073C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t a0 = r->a[0], a1 = r->a[1];
    uint32_t p;

    /* 0x15073C movem.l d0-d2/a0-a1,-(a7) */
    r->a[7] = sp - 20u;
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);
    wr32(m, r->a[7] + 8u, d2);
    wr32(m, r->a[7] + 12u, a0);
    wr32(m, r->a[7] + 16u, a1);

    p = rd32(m, a4 + 0x00D6u);                     /* 0x150740 tst.l $d6(a4) */
    if (p != 0u) {                                 /* 0x150744 beq.w 0x15074E */
        a0 = p;                                    /* 0x150748 movea.l $d6(a4),a0 */
        wr32(m, a0, 0u);                           /* 0x15074C clr.l (a0) */
    }

    /* 0x15074E movem.l (a7)+,d0-d2/a0-a1: every saved register is restored */
    d0 = rd32(m, r->a[7] + 0u);
    d1 = rd32(m, r->a[7] + 4u);
    d2 = rd32(m, r->a[7] + 8u);
    a0 = rd32(m, r->a[7] + 12u);
    a1 = rd32(m, r->a[7] + 16u);
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    r->a[1] = a1;

    r->a[7] = sp + 4u;                             /* 0x150752 rts pops the caller's PC */
    return 0;
}
