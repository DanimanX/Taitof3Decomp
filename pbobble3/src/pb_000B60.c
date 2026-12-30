/* ROM 0x000B60: reinitialize EEPROM shadow and DIP switch config via Pb_000C9E, then fall through to Pb_000B66. */
#include "pb_auto.h"

int Pb_000B60(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x00000B66u);                   /* 0x000B60 jsr $c9e.l */
    rc = Pb_000C9E(m, r);
    if (rc < 0) {
        return rc;
    }

    return Pb_000B66(m, r);                         /* 0x000B66..0x000B74 fallthrough */
}
