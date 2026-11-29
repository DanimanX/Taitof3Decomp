/* ROM 0x0A4A1C: kick off the 0x0A4E3A task/effect list with D2 as its
 * argument and count 5, then seed the two words at A5-0x6100 (0x3C) and
 * A5-0x60FE (0) that the 0x0A4A40 stepper below consumes.
 *
 *   0A4A1C  push 5 ; push d2 ; pea $a4e3a(pc) ; nop ; jsr $69f4
 *   0A4A2E  lea.l $a(a7),a7
 *   0A4A32  move.w #$3c,-$6100(a5) ; move.w #0,-$60fe(a5) ; rts
 */
#include "ea_auto.h"

int Ea_0A4A1C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    push_word(m, r, 5u);                           /* 0x0A4A1C move.w #$5,-(a7) */
    push_long(m, r, r->d[2]);                      /* 0x0A4A20 move.l d2,-(a7) */
    push_long(m, r, 0x000A4E3Au);                  /* 0x0A4A22 pea.l $a4e3a(pc) */
    /* 0x0A4A26 nop */
    push_long(m, r, 0x0A4A2Eu);                    /* 0x0A4A28 jsr $69f4.l */
    (void)Ea_0069F4(m, r);
    r->a[7] += 10u;                                /* 0x0A4A2E lea.l $a(a7),a7 */

    wr16(m, a5 - 0x6100u, 0x003Cu);                /* 0x0A4A32 move.w #$3c,-$6100(a5) */
    wr16(m, a5 - 0x60FEu, 0u);                     /* 0x0A4A38 move.w #$0,-$60fe(a5) */

    r->a[7] += 4u;                                 /* 0x0A4A3E rts */
    return 0;
}
