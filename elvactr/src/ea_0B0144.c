/* ROM 0x0B0144: object state entry for a task that reacts to the stage's
 * "sub-state" word at A5-0x60CA (0x401F36). While that word is nonzero it
 * re-arms the object: script/animation record 0x000B0DF8 at +0x1C, its own
 * scratch block A4+0x34 at +0x20, and the word at +0x44 cleared. When the
 * word is zero it returns without touching anything.
 *
 *   0B0144  tst.w -$60ca(a5)          A5-0x60CA = 0x401F36
 *   0B0148  beq.b $b015e              zero -> straight to rts
 *   0B014A  move.l #$b0df8,$1c(a4)
 *   0B0152  lea.l $34(a4),a0
 *   0B0156  move.l a0,$20(a4)
 *   0B015A  clr.w $44(a4)             word store: +0x46 is left alone
 *   0B015E  rts
 *
 * No callees, nothing pushed: every register except A0 (in the taken branch)
 * and SP (+4 from the rts) is preserved. */
#include "ea_auto.h"

int Ea_0B0144(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    if (rd16(m, a5 - 0x60CAu) != 0u) {                  /* 0x0B0144 tst.w / 0x0B0148 beq */
        wr32(m, a4 + 0x1Cu, 0x000B0DF8u);               /* 0x0B014A */
        r->a[0] = a4 + 0x34u;                           /* 0x0B0152 lea.l $34(a4),a0 */
        wr32(m, a4 + 0x20u, r->a[0]);                   /* 0x0B0156 */
        wr16(m, a4 + 0x44u, 0u);                        /* 0x0B015A clr.w $44(a4) */
    }
    r->a[7] += 4u;                                      /* 0x0B015E rts */
    return 0;
}
