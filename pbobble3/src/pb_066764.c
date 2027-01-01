/* ROM 0x066764: UNVERIFIED (dead code in unver_ok.tsv; Pb_0664A4 jumps to mid-instruction 0x005E14 and Pb_06637C yields via trap #5): run all 6 settings initialization and verification helpers for 0x4001F0. */
#include "pb_auto.h"

int Pb_066764(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x00066768u);                   /* 0x066764 jsr $664fc(pc) */
    if ((rc = Pb_0664FC(m, r)) < 0) return rc;

    push_long(m, r, 0x0006676Cu);                   /* 0x066768 jsr $6653a(pc) */
    if ((rc = Pb_06653A(m, r)) < 0) return rc;

    push_long(m, r, 0x00066770u);                   /* 0x06676C jsr $66624(pc) */
    if ((rc = Pb_066624(m, r)) < 0) return rc;

    push_long(m, r, 0x00066774u);                   /* 0x066770 jsr $66714(pc) */
    if ((rc = Pb_066714(m, r)) < 0) return rc;

    push_long(m, r, 0x00066778u);                   /* 0x066774 jsr $664a4(pc) */
    if ((rc = Pb_0664A4(m, r)) < 0) return rc;
    if (r->pc == 0x00005E14u) return 0;             /* Pb_0664A4 unconditionally exits to 0x005E14 */

    push_long(m, r, 0x0006677Cu);                   /* 0x066778 jsr $6637c(pc) */
    if ((rc = Pb_06637C(m, r)) < 0) return rc;

    r->a[7] += 4u;                                  /* 0x06677C rts */
    return 0;
}
