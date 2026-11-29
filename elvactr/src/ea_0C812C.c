/* ROM 0x0C812C: stage state-machine step - when the phase counter at A5+0x1C02
 * is 2, bump it to 3 and arm the next handler pointer at A5+0x1C42 = 0x000C8142;
 * otherwise fall straight through to the rts.
 *
 *   0C812C  cmpi.w  #$2,$1c02(a5)
 *   0C8132  bne.b   0C8140
 *   0C8134  addq.w  #$1,$1c02(a5)
 *   0C8138  move.l  #$c8142,$1c42(a5)
 *   0C8140  rts
 *
 * No register changes; only those two Work RAM words (A5 = 0x408000). */
#include "ea_auto.h"

int Ea_0C812C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t phase;

    phase = rd16(m, a5 + 0x1C02u);                 /* 0x0C812C cmpi.w #$2 */
    if (phase == 2u) {                             /* 0x0C8132 bne.b 0x0C8140 */
        wr16(m, a5 + 0x1C02u, (uint16_t)(phase + 1u)); /* 0x0C8134 addq.w #$1 */
        wr32(m, a5 + 0x1C42u, 0x000C8142u);        /* 0x0C8138 move.l #$c8142 */
    }
    r->a[7] += 4u;                                 /* 0x0C8140 rts pops the caller PC */
    return 0;
}
