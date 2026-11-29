/* ROM 0x005048: mirror the word at A5+0x1CDE into sprite-RAM slots 0x60000A and 0x60800A */
#include "ea_auto.h"

int Ea_005048(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t v;

    push_long(m, r, r->a[0]);                      /* 0x005048 movem.l a0,-(a7) */
    r->a[0] = 0x600000u;                           /* 0x00504C lea.l $600000.l,a0 */

    v = rd16(m, a5 + 0x1CDEu);                     /* 0x005052 */
    wr16(m, 0x60000Au, v);
    wr16(m, 0x60800Au, v);                         /* 0x005058 */

    r->a[0] = rd32(m, r->a[7]);                    /* 0x005062 movem.l (a7)+,a0 */
    r->a[7] = sp + 4u;                             /* 0x005066 rts */
    return 0;
}
