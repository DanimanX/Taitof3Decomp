/* ROM 0x0E9280: CPU exception vector stub, installed for the TRAP #16..#22 (vectors 48-54).
 * It pushes A0, loads the message "--------- FPCP INSTRUCTION -------------" and jumps to
 * the exception reporter at 0x0E9BF6 (it prints the message and then a
 * D0:D1/A0:A1/... register dump through Line-A $A008/$A002), which is not
 * decompiled: the translation stops at that jmp. */
#include "bb_auto.h"

int Bb_0E9280(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7] - 4u;

    wr32(m, sp, r->a[0]);                   /* 0x0E9280 move.l a0,-(a7) */
    r->a[7] = sp;
    r->a[0] = 0x0E92F1u;                 /* 0x0E9282 lea.l (msg,pc),a0 */
    return 0;                               /* 0x0E9286 jmp 0x0E9BF6 */
}
