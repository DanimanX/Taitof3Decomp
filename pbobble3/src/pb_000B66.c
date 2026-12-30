/* ROM 0x000B66: invoke callback (A4), refresh EEPROM shadow via Pb_000CAC, pop A2-A4, and return. */
#include "pb_auto.h"

int Pb_000B66(const f3mem_t *m, f3regs_t *r)
{
    uint32_t target = r->a[4];
    int rc = 0;

    push_long(m, r, 0x00000B68u);                   /* 0x000B66 jsr (a4) */
    if (target == 0x00000C28u) {
        rc = Pb_000C28(m, r);
    } else if (target == 0x00000E30u) {
        r->a[7] += 4u;                              /* 0x000E30 rts */
    } else if (target == 0x00000BA4u) {
        /* 0x000B66 (no capture reaches it yet, not counted) */
        rc = Pb_000BA4(m, r);
    } else if (target == 0x00000C9Eu) {
        /* 0x000B66 (no capture reaches it yet, not counted) */
        rc = Pb_000C9E(m, r);
    } else {
        return -1;
    }
    if (rc < 0) {
        return rc;
    }

    push_long(m, r, 0x00000B6Eu);                   /* 0x000B68 jsr $cac.l */
    rc = Pb_000CAC(m, r);
    if (rc < 0) {
        return rc;
    }

    r->a[2] = rd32(m, r->a[7]);                     /* 0x000B6E movea.l (a7)+, a2 */
    r->a[7] += 4u;
    r->a[3] = rd32(m, r->a[7]);                     /* 0x000B70 movea.l (a7)+, a3 */
    r->a[7] += 4u;
    r->a[4] = rd32(m, r->a[7]);                     /* 0x000B72 movea.l (a7)+, a4 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x000B74 rts */
    return 0;
}
