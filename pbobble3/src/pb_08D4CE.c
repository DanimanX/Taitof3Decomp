/* partial 0x08D4CE: main attract-mode loop task; clears A5+0x2FC8 via Pb_08D53C then cycles warning, title, demo, and rankings screens (yields inside callees via trap #5). */
#include "pb_auto.h"

int Pb_08D4CE(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    if (r->pc != 0x08D4CEu) return -1;

    push_long(m, r, 0x0008D4D2u);                   /* 0x08D4CE bsr.w $8d53c */
    if ((rc = Pb_08D53C(m, r)) < 0) return rc;
    r->sr = (uint16_t)((r->sr & ~0x000Fu) | 0x0004u); /* clr.w $2fc8(a5) sets Z=1, N=V=C=0 */

    for (;;) {
        push_long(m, r, 0x0008D4D8u);               /* 0x08D4D2 jsr $8de54.l */
        r->pc = 0x0008DE54u;
        if ((rc = Pb_08DE54(m, r)) < 0) return rc;
        if (r->pc == 0x00001108u) return 0;

        /* 0x08D4D8..0x08D53A (no capture reaches it yet, not counted) */
        push_long(m, r, 0x0008D4DCu);               /* 0x08D4D8 bsr.w $8d57c (no capture reaches it yet, not counted) */
        r->pc = 0x0008D57Cu;
        if ((rc = Pb_08D57C(m, r)) < 0) return rc;
        if (r->pc == 0x00001108u) return 0;

        push_long(m, r, 0x0008D4E2u);               /* 0x08D4DC jsr $900e4.l (no capture reaches it yet, not counted) */
        return -1;                                  /* 0x0900E4 not in pb_auto.h */
    }
}
