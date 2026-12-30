/* ROM 0x000C88: read 64 EEPROM words into 0x4079E8 via Pb_004518, then unpack DIP/EEPROM config via Pb_000CAC. */
#include "pb_auto.h"

int Pb_000C88(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x004079E8u);                   /* 0x000C88 pea.l $4079e8.l */
    push_long(m, r, 0x00000C94u);                   /* 0x000C8E jsr $4518.l */
    if ((rc = Pb_004518(m, r)) < 0) return rc;

    r->a[7] += 4u;                                  /* 0x000C94 addq.l #$4, a7 */
    push_long(m, r, 0x00000C9Cu);                   /* 0x000C96 jsr $cac.l */
    if ((rc = Pb_000CAC(m, r)) < 0) return rc;

    r->a[7] += 4u;                                  /* 0x000C9C rts */
    return 0;
}
