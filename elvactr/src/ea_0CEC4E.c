/* ROM 0x0CEC4E: push two words to stack, call 0CEDF6, pop stack, return */
#include "ea_auto.h"

int Ea_0CEC4E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint16_t d2 = r->d[2] & 0xFFFFu;
    uint16_t val = rd16(m, a4 + 0x0Au);

    r->a[7] = sp - 2u;
    wr16(m, r->a[7], val);                          /* 0x0CEC4E */
    r->a[7] = sp - 4u;
    wr16(m, r->a[7], d2);                           /* 0x0CEC52 */

    r->a[0] = a4;                                   /* 0x0CEC54 */

    push_long(m, r, 0x0CEC5Au);                     /* 0x0CEC56 */
    Ea_0CEDF6(m, r);

    r->a[7] = sp + 4u;                              /* 0x0CEC5A..0x0CEC5C */
    return 0;
}
