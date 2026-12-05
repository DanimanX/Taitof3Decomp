/* ROM 0x0E9298: CPU exception vector stub, installed for the TRAP #0..#15 (vectors 32-47).
 * It pushes A0, loads the message "--------- TRAP #N INSTRUCTION ----------" and jumps to
 * the exception reporter at 0x0E9BF6 (it prints the message and then a
 * D0:D1/A0:A1/... register dump through Line-A $A008/$A002), which is not
 * decompiled: the translation stops at that jmp. */
#include "bb_auto.h"

int Bb_0E9298(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7] - 4u;

    wr32(m, sp, r->a[0]);                   /* 0x0E9298 move.l a0,-(a7) */
    r->a[7] = sp;
    r->a[0] = 0x0E9343u;                 /* 0x0E929A lea.l (msg,pc),a0 */
    return 0;                               /* 0x0E929E jmp 0x0E9BF6 */
}
