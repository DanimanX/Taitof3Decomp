/* ROM 0x0E9520: main task setup after boot: set both the master and the
 * interrupt stack pointer to 0x41F400, load D0-D7/A0-A6 from the ROM table
 * at TBL, then push the arguments of the Line-A $A011 task start
 * (word 0, word 1, long 0x400) and trap; the capture stops at the trap.
 *
 *   0E9520 007C 1000        ori.w #$1000,sr        (M=1: a7 is the MSP)
 *   0E9524 4FF9 0041F400    lea.l $41f400.l,a7
 *   0E952A 027C EFFF        andi.w #$efff,sr       (M=0: a7 is the ISP)
 *   0E952E 4FF9 0041F400    lea.l $41f400.l,a7
 *   0E9534 4CFA 7FFF 0034   movem.l ($34,pc),d0-d7/a0-a6  (TBL = 0x0E9538 + 0x34 = 0x0E956C)
 *   0E953A 3F3C 0000        move.w #$0,-(a7)
 *   0E953E 3F3C 0001        move.w #$1,-(a7)
 *   0E9542 4879 00000400    pea.l $400.l
 *   0E9548 A011             dc.w $a011
 *
 * Capture: F3_INJECT=0E9520 F3_INJECT_AT=01B6E0 F3_EXIT=0E9548 F3_EXITPC=1
 * F3_INJECT_ABORT=1 F3_NOIRQ=1, state P_play2500: post at the $A011 opcode. */
#include "bb_auto.h"

#ifndef TBL
#define TBL 0x000E956Cu
#endif

int Bb_0E9520(const f3mem_t *m, f3regs_t *r)
{
    uint32_t t = TBL;
    int i;

    r->sr |= 0x1000u;                          /* 0x0E9520 ori.w #$1000,sr */
    r->sr &= 0xEFFFu;                          /* 0x0E952A andi.w #$efff,sr */
    r->a[7] = 0x0041F400u;                     /* 0x0E9524/0x0E952E lea.l $41f400.l,a7 */
    for (i = 0; i < 8; i++, t += 4u)           /* 0x0E9534 movem.l d0-d7 */
        r->d[i] = rd32(m, t);
    for (i = 0; i < 7; i++, t += 4u)           /*          movem.l a0-a6 */
        r->a[i] = rd32(m, t);
    push_word(m, r, 0x0000u);                  /* 0x0E953A move.w #$0,-(a7) */
    push_word(m, r, 0x0001u);                  /* 0x0E953E move.w #$1,-(a7) */
    push_long(m, r, 0x00000400u);              /* 0x0E9542 pea.l $400.l */
    r->pc = 0x000E9548u;                       /* 0x0E9548 dc.w $a011 (post PC) */
    return 0;
}
