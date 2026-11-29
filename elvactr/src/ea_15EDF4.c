/* ROM 0x15EDF4: per-frame sprite-box refresh task. Recompute the four 2D
 * corner positions of the object at A4 through 0x15ED8C, then re-arm the
 * object script with 0x15EDFE (which is a `bra 0x15EDF4`, i.e. run again
 * next frame) and return:
 *
 *   15EDF4  bsr.b 0x15ED8C
 *   15EDF6  move.l #$15EDFE,(a4)
 *   15EDF6  ... rts at 0x15EDFC
 *
 * A4 points at the object, whose +0x0C/+0x10 words are the base x/y and whose
 * +0x44 long is the box record read by the callee. Only Work RAM at
 * A4+0x24/+0x2C/+0x34/+0x3C and (A4) change; D0-D3/A0/A1 are left as the
 * callee left them. */
#include "ea_auto.h"

int Ea_15EDF4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    push_long(m, r, 0x0015EDF6u);                  /* 0x15EDF4 bsr.b 0x15ED8C */
    if (Ea_15ED8C(m, r) < 0)                       /* 0x15ED8C (pops its return) */
        return -1;

    wr32(m, a4, 0x0015EDFEu);                      /* 0x15EDF6 move.l #$15EDFE,(a4) */

    r->a[7] += 4u;                                 /* 0x15EDFC rts */
    return 0;
}
