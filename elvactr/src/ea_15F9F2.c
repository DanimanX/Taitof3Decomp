/* ROM 0x15F9F2: increment field at A4+0x84 by 8, add 0x18000 to field at A4+0xD4, and copy that field to A4+0x54 */
#include "ea_auto.h"

int Ea_15F9F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint16_t v84 = rd16(m, a4 + 0x84u);
    uint32_t vd4 = rd32(m, a4 + 0xD4u);

    wr16(m, a4 + 0x84u, v84 + 8u);                  /* 0x15F9F2 */
    vd4 += 0x18000u;
    wr32(m, a4 + 0xD4u, vd4);                       /* 0x15F9F8 */
    wr16(m, a4 + 0x54u, (uint16_t)(vd4 >> 16));     /* 0x15FA00 */

    r->a[7] = sp + 4u;                              /* 0x15FA06 rts */
    return 0;
}
