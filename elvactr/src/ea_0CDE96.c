/* ROM 0x0CDE96: one step of the object at A4 -- run the 0x0CE028 state update
 * and the 0x0CD892 contact probe, then copy the state word saved before the
 * state update into A4+0x4A and re-arm the object's step to 0x0CDEAE.
 *
 *   0CDE96  move.w $4(a4),-(a7) ; bsr $ce028 ; bsr $cd892
 *   0CDEA2  move.w (a7)+,$4a(a4)
 *   0CDEA6  move.l #$CDEAE,(a4) ; rts
 *
 * The same body is the second half of 0x0CDE90 (src/ea_0CDE90.c), which also
 * arms the A4+0x06 timer to 0x258 first; from this entry the timer is whatever
 * the caller left, so the zero-state branch of 0x0CE028 may reach its
 * 0x0CEDF6 hand-off. */
#include "ea_auto.h"

int Ea_0CDE96(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t sp = r->a[7];

    push_word(m, r, rd16(m, a4 + 0x0004u));         /* 0x0CDE96 move.w $4(a4),-(a7) */
    r->a[7] -= 4u;                                  /* 0x0CDE9A bsr.w $ce028 */
    wr32(m, r->a[7], 0x0CDE9Eu);
    if (Ea_0CE028(m, r) != 0) return -1;
    r->a[7] -= 4u;                                  /* 0x0CDE9E bsr.w $cd892 */
    wr32(m, r->a[7], 0x0CDEA2u);
    (void)Ea_0CD892(m, r);
    wr16(m, a4 + 0x4Au, rd16(m, r->a[7]));          /* 0x0CDEA2 move.w (a7)+,$4a(a4) */
    r->a[7] += 2u;
    wr32(m, a4, 0x0CDEAEu);                         /* 0x0CDEA6 move.l #$cdeae,(a4) */
    r->a[7] = sp + 4u;                              /* 0x0CDEAC rts */
    return 0;
}
