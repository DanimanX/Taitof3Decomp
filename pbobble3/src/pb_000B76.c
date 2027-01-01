/* ROM 0x000B76: clear 0x407969, print string 0x313C8 at 0x61C616 via Pb_005688, call Pb_000E70 (test-switch wait at 0x000EBC), then call Pb_000DC0. */
#include "pb_auto.h"

int Pb_000B76(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    int rc;

    wr8(m, 0x00407969u, 0u);                        /* 0x000B76 clr.b $407969.l */

    push_word(m, r, 0x0008u);                       /* 0x000B7C move.w #$8, -(a7) */
    push_long(m, r, 0x0061C616u);                   /* 0x000B80 pea.l $61c616.l */
    push_long(m, r, 0x000313C8u);                   /* 0x000B86 pea.l $313c8.l */
    push_long(m, r, 0x00000B92u);                   /* 0x000B8C jsr $5688.l */
    if ((rc = Pb_005688(m, r)) < 0) return rc;
    r->a[7] += 10u;                                 /* 0x000B92 lea.l $a(a7), a7 */

    push_long(m, r, 0x00000B9Cu);                   /* 0x000B96 jsr $e70.l */
    if ((rc = Pb_000E70(m, r)) < 0) return rc;
    if (r->a[7] != sp) return 0;                    /* Pb_000E70 stops at 0x000EBC before hardware port loop */

    push_long(m, r, 0x00000BA2u);                   /* 0x000B9C jsr $dc0.l (no capture reaches it yet, not counted) */
    if ((rc = Pb_000DC0(m, r)) < 0) return rc;

    r->a[7] += 4u;                                  /* 0x000BA2 rts (no capture reaches it yet, not counted) */
    return 0;
}
