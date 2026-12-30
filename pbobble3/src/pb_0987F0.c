/* ROM 0x0987F0: set join-in sub-handler A5+0x30CA to 0x098818, clear A5+0x30CE, and tick WAIT blink via Pb_096154. */
#include "pb_auto.h"

int Pb_0987F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    wr32(m, a5 + 0x30CAu, 0x00098818u);             /* 0x0987F0 move.l #$98818, $30ca(a5) */
    wr8(m, a5 + 0x30CEu, 0u);                       /* 0x0987F8 sf.b $30ce(a5) */
    push_long(m, r, 0x00098802u);                   /* 0x0987FC jsr $96154.l */
    if ((rc = Pb_096154(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 4u;                                  /* 0x098802 rts */
    return 0;
}
