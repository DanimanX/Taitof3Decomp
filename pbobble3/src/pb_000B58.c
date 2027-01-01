/* ROM 0x000B58: display test-switch prompt and reinitialize backup data via Pb_000B76, then continue via Pb_000B66. */
#include "pb_auto.h"

int Pb_000B58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    int rc;

    push_long(m, r, 0x00000B5Eu);                   /* 0x000B58 jsr $b76.l */
    if ((rc = Pb_000B76(m, r)) < 0) {
        return rc;
    }
    if (r->a[7] != sp) {                            /* Pb_000B76 stops inside Pb_000E70 at 0x000EBC before hardware port loop */
        return 0;
    }

    /* 0x000B5E bra.b $b66 (no capture reaches it yet, not counted) */
    return Pb_000B66(m, r);
}
