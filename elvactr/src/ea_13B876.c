/* ROM 0x13B876: load two words from A4, subtract two words from A5, set A1/A2 to jump targets, advance A4. */
#include "ea_auto.h"

int Ea_13B876(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x1eu);   /* 0x13B876 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x22u);   /* 0x13B87A */

    int32_t d0 = r->d[0];
    int32_t d1 = r->d[1];
    d0 -= (int16_t)rd16(m, a5 + 0x1bc4u);                       /* 0x13B87E */
    d1 -= (int16_t)rd16(m, a5 + 0x1bc6u);                       /* 0x13B882 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)d0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)d1;

    r->a[1] = 0x13B8FCu;                                        /* 0x13B886 */
    r->a[2] = 0x13B904u;                                        /* 0x13B88A */
    r->a[4] = a4 + 0x5eu;                                       /* 0x13B88E */
    r->a[7] = sp + 4u;                                          /* 0x13B892 rts */
    return 0;
}
