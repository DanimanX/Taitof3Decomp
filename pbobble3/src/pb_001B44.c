/* ROM 0x001B44: call Pb_001B4C to format exception special status word D7 fields to text VRAM. */
#include "pb_auto.h"

int Pb_001B44(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x00001B48u);                   /* 0x001B44 bsr.w $1b4c */
    if ((rc = Pb_001B4C(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 4u;                                  /* 0x001B48 rts */
    return 0;
}
