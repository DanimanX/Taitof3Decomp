/* ROM 0x0E9000: boot entry: mask interrupts, set the cache control register,
 * reset the peripherals, set A5 = 0x408000, run the three hardware/RAM init
 * routines and jump to the main task setup 0x0E9520. Never returns.
 *
 *   0E9000 007C 0700        ori.w #$700,sr
 *   0E9004 4E71             nop
 *   0E9006 7001             moveq #1,d0
 *   0E9008 4E7B 0002        movec d0,cacr          (no effect on the C model)
 *   0E900C 4E70 4E70        reset ; reset
 *   0E9010 4BF9 00408000    lea.l $408000.l,a5
 *   0E9016 6100 001A        bsr.w $e9032
 *   0E901A 4EB9 000F4EA2    jsr $f4ea2.l
 *   0E9020 4EB9 000ECF26    jsr $ecf26.l
 *   0E9026 7001             moveq #1,d0
 *   0E9028 4E7B 0002        movec d0,cacr
 *   0E902C 4EF9 000E9520    jmp $e9520.l
 *
 * Capture: F3_INJECT=0E9000 F3_INJECT_AT=01B6E0 F3_EXIT=0E9520 F3_EXITPC=1
 * F3_INJECT_ABORT=1 F3_NOIRQ=1, state P_play2500: post at 0x0E9520. */
#include "bb_auto.h"

int Bb_0E9000(const f3mem_t *m, f3regs_t *r)
{
    r->sr |= 0x0700u;                          /* 0x0E9000 ori.w #$700,sr */
    r->d[0] = 1u;                              /* 0x0E9006 moveq #1,d0 ; movec d0,cacr */
    r->a[5] = 0x00408000u;                     /* 0x0E9010 lea.l $408000.l,a5 */
    push_long(m, r, 0x000E901Au);              /* 0x0E9016 bsr.w $e9032 */
    if (Bb_0E9032(m, r) < 0)
        return -1;
    push_long(m, r, 0x000E9020u);              /* 0x0E901A jsr $f4ea2.l */
    if (Bb_0F4EA2(m, r) < 0)
        return -1;
    push_long(m, r, 0x000E9026u);              /* 0x0E9020 jsr $ecf26.l */
    if (Bb_0ECF26(m, r) < 0)
        return -1;
    r->d[0] = 1u;                              /* 0x0E9026 moveq #1,d0 ; movec d0,cacr */
    r->pc = 0x000E9520u;                       /* 0x0E902C jmp $e9520.l (post PC) */
    return 0;
}
