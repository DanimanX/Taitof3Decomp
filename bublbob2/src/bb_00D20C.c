/* ROM 0x00D20C: copy the stage clear / round title text block at 0x08184E to
 * tilemap 0x613000 with attribute 0x00FE via 0x01B434. */
#include "bb_auto.h"

int Bb_00D20C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0008184Eu);              /* 0x00D20C */
    push_word(m, r, 0x00FEu);                  /* 0x00D212 */
    push_long(m, r, 0x00613000u);              /* 0x00D216 */
    push_long(m, r, 0x0000D222u);              /* 0x00D21C jsr $1b434 */
    Bb_01B434_copy(m, r);
    r->a[7] += 10u;                            /* 0x00D222 lea $a(a7),a7 */
    r->a[7] += 4u;                             /* 0x00D226 rts */
    return 0;
}
