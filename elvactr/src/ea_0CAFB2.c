/* ROM 0x0CAFB2: late-stage pickup check - probes two field objects for armed status */
#include "ea_auto.h"

int Ea_0CAFB2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd16(m, a5 + 0x1C54u) != 0u)                    /* 0x0CAFB2 tst.w $1c54(a5) */
        goto done;
    if ((int16_t)rd16(m, a5 + 0x1C02u) < 5)             /* 0x0CAFB8 cmpi.w #$5, $1c02(a5) */
        goto done;

    r->a[0] = a5 - 0x0842u;                             /* 0x0CAFC0 lea.l -$842(a5), a0 */
    push_long(m, r, 0x0CAFC8u);                         /* 0x0CAFC4 bsr.w $cafd2 */
    Ea_0CAFD2(m, r);                                    /* 0x0CAFC4 */

    r->a[0] = a5 + 0x009Au;                             /* 0x0CAFC8 lea.l $9a(a5), a0 */
    push_long(m, r, 0x0CAFD0u);                         /* 0x0CAFCC bsr.w $cafd2 */
    Ea_0CAFD2(m, r);                                    /* 0x0CAFCC */

done:
    r->a[7] += 4u;                                      /* 0x0CAFD0 rts */
    return 0;
}
