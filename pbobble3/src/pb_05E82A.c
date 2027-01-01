/* ROM 0x05E82A: UNVERIFIED (in unver_ok.tsv; inj.py gives 0 pairs because 0x146C48..0x1492D0 and 0x060074 hold ROM data tables, not code): call Pb_05E86A then call graphics/table addresses 0x146C48..0x1492D0 and 0x060074. */
#include "pb_auto.h"

int Pb_05E82A(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x0005E82Eu);                   /* 0x05E82A bsr.w $5e86a */
    if ((rc = Pb_05E86A(m, r)) < 0) {
        return rc;
    }

    push_long(m, r, 0x0005E834u);                   /* 0x05E82E jsr $146c48.l (ROM data table, not code) */
    r->pc = 0x00146C48u;
    return 0;

    push_long(m, r, 0x0005E83Au);                   /* 0x05E834 jsr $14de2a.l (ROM data table, not code) */
    r->pc = 0x0014DE2Au;
    return 0;

    push_long(m, r, 0x0005E840u);                   /* 0x05E83A jsr $1526f6.l (ROM data table, not code) */
    r->pc = 0x001526F6u;
    return 0;

    push_long(m, r, 0x0005E846u);                   /* 0x05E840 jsr $14fe10.l (ROM data table, not code) */
    r->pc = 0x0014FE10u;
    return 0;

    push_long(m, r, 0x0005E84Cu);                   /* 0x05E846 jsr $147980.l (ROM data table, not code) */
    r->pc = 0x00147980u;
    return 0;

    push_long(m, r, 0x0005E852u);                   /* 0x05E84C jsr $151dfe.l (ROM data table, not code) */
    r->pc = 0x00151DFEu;
    return 0;

    push_long(m, r, 0x0005E858u);                   /* 0x05E852 jsr $146e96.l (ROM data table, not code) */
    r->pc = 0x00146E96u;
    return 0;

    push_long(m, r, 0x0005E85Eu);                   /* 0x05E858 jsr $14864e.l (ROM data table, not code) */
    r->pc = 0x0014864Eu;
    return 0;

    push_long(m, r, 0x0005E864u);                   /* 0x05E85E jsr $1492d0.l (ROM data table, not code) */
    r->pc = 0x001492D0u;
    return 0;

    push_long(m, r, 0x0005E868u);                   /* 0x05E864 bsr.w $60074 (ROM data table, not code) */
    r->pc = 0x00060074u;
    return 0;

    r->a[7] += 4u;                                  /* 0x05E868 rts */
    return 0;
}
