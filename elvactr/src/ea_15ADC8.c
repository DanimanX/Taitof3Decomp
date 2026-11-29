/* ROM 0x15ADC8: tail of the per-state pre-hook at 0x15ADC6 — push the object
 * pointer held in A4+0xD4 and call the stack-arg dispatcher 0x0BF810, whose
 * index word the caller has already pushed at SP (word at the entry SP); then
 * drop both arguments (2+4 bytes) and return.
 *
 *   15ADC8  move.l $d4(a4),-(a7)
 *   15ADCC  jsr $bf810.l
 *   15ADD2  addq.w #$6,a7
 *   15ADD4  rts
 *
 * A4 and the caller's pushed word are read only; the callee restores D0/A0
 * around its handler, so no register other than SP changes. */
#include "ea_auto.h"

int Ea_15ADC8(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, rd32(m, r->a[4] + 0x00D4u)); /* 0x15ADC8 move.l $d4(a4),-(a7) */

    push_long(m, r, 0x0015ADD2u);                /* 0x15ADCC jsr $bf810.l */
    Ea_0BF810(m, r);

    r->a[7] += 6u;                               /* 0x15ADD2 addq.w #$6,a7 */
    r->a[7] += 4u;                               /* 0x15ADD4 rts */
    return 0;
}
