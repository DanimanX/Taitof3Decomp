/* ROM 0x000B50: reset EEPROM to defaults via Pb_000BC8 and continue into Pb_000B66. */
#include "pb_auto.h"

int Pb_000B50(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x00000B56u);                   /* 0x000B50 jsr $bc8.l */
    rc = Pb_000BC8(m, r);
    if (rc < 0) {
        return rc;
    }

    return Pb_000B66(m, r);                         /* 0x000B56 bra.b $b66 */
}
