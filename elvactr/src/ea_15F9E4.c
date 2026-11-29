/* ROM 0x15F9E4: increment two word fields in the object structure at A4 by 8 and 1 */
#include "ea_auto.h"

int Ea_15F9E4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t v;

    v = rd16(m, a4 + 0x84);          /* 0x15F9E4 */
    wr16(m, a4 + 0x84, v + 8);       /* 0x15F9E8 */

    v = rd16(m, a4 + 0x54);          /* 0x15F9EA */
    wr16(m, a4 + 0x54, v + 1);       /* 0x15F9EE */

    r->a[7] += 4;                    /* 0x15F9F0 rts */
    return 0;
}
