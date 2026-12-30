/* ROM 0x00234C: enqueue 0xE2, byte arg at SP+4, and 0xFF into the serial ring via Pb_002488, then drain via Pb_0023F4. */
#include "pb_auto.h"

int Pb_00234C(const f3mem_t *m, f3regs_t *r)
{
    int rc;
    uint8_t arg;

    r->a[7] -= 2u;                                  /* 0x00234C move.b #$e2, -(a7) */
    wr8(m, r->a[7], 0xE2u);
    push_long(m, r, 0x00002354u);                   /* 0x002350 bsr.w $2488 */
    if ((rc = Pb_002488(m, r)) < 0) return rc;
    r->a[7] += 2u;                                  /* 0x002354 addq.l #$2, a7 */

    arg = rd8(m, r->a[7] + 4u);                     /* 0x002356 move.b $4(a7), -(a7) */
    r->a[7] -= 2u;
    wr8(m, r->a[7], arg);
    push_long(m, r, 0x0000235Eu);                   /* 0x00235A bsr.w $2488 */
    if ((rc = Pb_002488(m, r)) < 0) return rc;
    r->a[7] += 2u;                                  /* 0x00235E addq.l #$2, a7 */

    r->a[7] -= 2u;                                  /* 0x002360 move.b #$ff, -(a7) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x00002368u);                   /* 0x002364 bsr.w $2488 */
    if ((rc = Pb_002488(m, r)) < 0) return rc;
    r->a[7] += 2u;                                  /* 0x002368 addq.l #$2, a7 */

    do {                                            /* 0x00236A..0x002370 */
        push_long(m, r, 0x0000236Eu);               /* 0x00236A bsr.w $23f4 */
        if ((rc = Pb_0023F4(m, r)) < 0) return rc;
    } while (r->d[0] != 0u);                        /* 0x00236E-0x002370 tst.l d0 ; bne.b $236a */

    r->a[7] += 4u;                                  /* 0x002372 rts */
    return 0;
}
