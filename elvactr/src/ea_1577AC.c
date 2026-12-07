/* ROM 0x1577AC: tail of the 0x15779A spawner -- push the x coordinate
 * $46(A4) as the last 0x15045E stack argument (the caller already pushed
 * count, table select and y) and run the random 0x15045E effect spawner.
 *
 *   1577AC  move.w $46(a4),-(a7)     ; arg1 = x
 *   1577B0  jsr $15045e.l
 *   1577B6  addq.w #$8,a7            ; discard the four pushed argument words
 *   1577B8  rts
 *
 * Entered by falling through from 0x15779A, which pushed (count=1,
 * select=2, y=$4A(A4)-0x10); with no return address of its own on the stack
 * the word at the entry SP is 0x15045E's arg2, so after the addq the rts pops
 * the caller's fourth word and the entry SP ends up 10 bytes higher. */
#include "ea_auto.h"

int Ea_1577AC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    push_word(m, r, rd16(m, r->a[4] + 0x46u));      /* 0x1577AC move.w $46(a4),-(a7) */
    push_long(m, r, 0x001577B6u);                   /* 0x1577B0 jsr $15045e.l */
    if (Ea_15045E(m, r) != 0) return -1;
    r->a[7] += 8u;                                  /* 0x1577B6 addq.w #$8,a7 */
    r->a[7] = sp + 10u;                             /* 0x1577B8 rts pops the long at
                                                     * entry SP+6 (stack args live at
                                                     * the entry SP, not below it) */
    return 0;
}
