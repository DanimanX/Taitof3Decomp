/* ROM 0x098B0E: spawn stage-intro sprite objects via Pb_098B50, draw background tilemaps via Pb_0976CA, and advance state A5-0x3DA to 0x098B22. */
#include "pb_auto.h"

int Pb_098B0E(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x00098B12u);                   /* 0x098B0E bsr.w $98b50 */
    rc = Pb_098B50(m, r);
    if (rc < 0) {
        return rc;
    }

    push_long(m, r, 0x00098B18u);                   /* 0x098B12 jsr $976ca.l */
    rc = Pb_0976CA(m, r);
    if (rc < 0) {
        return rc;
    }

    wr32(m, r->a[5] - 0x03DAu, 0x00098B22u);        /* 0x098B18 move.l #$98b22, -$3da(a5) */
    r->a[7] += 4u;                                  /* 0x098B20 rts */
    return 0;
}
