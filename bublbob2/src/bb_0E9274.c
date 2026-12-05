/* ROM 0x0E9274: CPU exception vector stub, installed for the level 1/4/5/6 autovectors (vectors 25, 28-30).
 * It pushes A0, loads the message "--------- ILLEGAL INTERRUPT ------------" and jumps to
 * the exception reporter at 0x0E9BF6 (it prints the message and then a
 * D0:D1/A0:A1/... register dump through Line-A $A008/$A002), which is not
 * decompiled: the translation stops at that jmp. */
#include "bb_auto.h"

int Bb_0E9274(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7] - 4u;

    wr32(m, sp, r->a[0]);                   /* 0x0E9274 move.l a0,-(a7) */
    r->a[7] = sp;
    r->a[0] = 0x0E92C8u;                 /* 0x0E9276 lea.l (msg,pc),a0 */
    return 0;                               /* 0x0E927A jmp 0x0E9BF6 */
}
