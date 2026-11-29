/* ROM 0x165538: push args and call Ea_14F440, then clean stack and return */
#include "ea_auto.h"

int Ea_165538(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a0 = r->a[0];
    uint16_t v1, v2;

    r->a[7] = sp - 2u;
    wr16(m, r->a[7], 0x20u);                     /* 0x165538 */
    r->a[7] -= 2u;
    wr16(m, r->a[7], 0xFFE0u);                   /* 0x16553C */
    r->a[7] -= 4u;
    wr32(m, r->a[7], a0);                        /* 0x165540 */
    r->a[7] -= 2u;
    v1 = rd16(m, a4 + 0x4Au);                    /* 0x165542 */
    wr16(m, r->a[7], v1);
    r->a[7] -= 2u;
    v2 = rd16(m, a4 + 0x46u);                    /* 0x165546 */
    wr16(m, r->a[7], v2);

    r->a[7] -= 4u;
    wr32(m, r->a[7], 0x165550u);                 /* 0x16554A jsr */
    Ea_14F440(m, r);                             /* 0x16554A */

    r->a[7] += 0xCu;                             /* 0x165550 lea.l */
    r->a[7] = sp + 4u;                           /* 0x165554 rts */
    return 0;
}
