/* ROM 0x00D272: display the 1-based round number (A5+0xF4 + 1, capped at 99)
 * through 0x00606A case 9. */
#include "bb_auto.h"

int Bb_00D272(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0 = (uint16_t)(rd16(m, r->a[5] + 0x00F4u) + 1u); /* 0x00D272-0x00D276 */

    if (((uint16_t)(d0 - 0x0064u) & 0x8000u) == 0u) /* 0x00D278-0x00D27C cmpi.w #$64,d0 ; bmi */
        d0 = 0x0063u;                          /* 0x00D27E */
    r->d[0] = set_word(r->d[0], d0);
    push_word(m, r, d0);                       /* 0x00D282 */
    push_word(m, r, 9u);                       /* 0x00D284 */
    push_long(m, r, 0x0000D28Eu);              /* 0x00D288 jsr $606a */
    if (Bb_00606A(m, r) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x00D28E adda.w #$4,a7 */
    r->a[7] += 4u;                             /* 0x00D292 rts */
    return 0;
}
