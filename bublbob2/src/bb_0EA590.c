/* ROM 0x0EA590: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x0EA590: soft reset: mask all interrupts, reset the peripherals, put
 * the stack at the top of Work RAM (0x420000) and jump to the boot entry
 * 0x0E9000. Never returns.
 *
 *   0EA590 007C 0700        ori.w #$700,sr
 *   0EA594 4E71             nop
 *   0EA596 4E70             reset
 *   0EA598 4FF9 00420000    lea.l $420000.l,a7
 *   0EA59E 4EF9 000E9000    jmp $e9000.l
 *
 * Capture: F3_INJECT=0EA590 F3_INJECT_AT=01B6E0 F3_EXIT=0E9000 F3_EXITPC=1
 * F3_INJECT_ABORT=1 F3_NOIRQ=1, state P_play2500: post at 0x0E9000. */
#include "bb_auto.h"

int Bb_0EA590(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->sr |= 0x0700u;                          /* 0x0EA590 ori.w #$700,sr */
                                               /* 0x0EA594 nop ; 0x0EA596 reset */
    r->a[7] = 0x00420000u;                     /* 0x0EA598 lea.l $420000.l,a7 */
    r->pc = 0x000E9000u;                       /* 0x0EA59E jmp $e9000.l (post PC) */
    return 0;
}
