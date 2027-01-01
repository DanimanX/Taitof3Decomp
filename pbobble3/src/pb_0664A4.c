/* ROM 0x0664A4: UNVERIFIED (dead code in unver_ok.tsv; calls mid-instruction 0x005E14, 0x006EF0, 0x006B44 and data 0x0101AA): verify 0x4001F0 header/data checksums via Pb_066248. */
#include "pb_auto.h"

int Pb_0664A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2;
    int rc;

    push_long(m, r, r->a[2]);                       /* 0x0664A4 move.l a2, -(a7) */
    a2 = 0x004001F0u;                               /* 0x0664A6 movea.l #$4001f0, a2 */
    r->a[2] = a2;

    push_long(m, r, 0x00000020u);                   /* 0x0664AC pea.l $20.w */
    push_long(m, r, a2);                            /* 0x0664B0 move.l a2, -(a7) */
    push_long(m, r, 0x000664B6u);                   /* 0x0664B2 jsr $66248(pc) */
    if ((rc = Pb_066248(m, r)) < 0) return rc;

    push_long(m, r, 0x00000060u);                   /* 0x0664B6 pea.l $60.w */
    push_long(m, r, a2 + 0x20u);                    /* 0x0664BA pea.l $20(a2) */
    push_long(m, r, 0x000664C2u);                   /* 0x0664BE jsr $66248(pc) */
    if ((rc = Pb_066248(m, r)) < 0) return rc;

    push_long(m, r, a2);                            /* 0x0664C2 move.l a2, -(a7) */
    push_long(m, r, 0x000664CAu);                   /* 0x0664C4 jsr $5e14.l (0x005E14 is mid-instruction inside Pb_005E12) */
    r->pc = 0x00005E14u;
    return 0;

    r->a[7] += 20u;                                 /* 0x0664CA lea.l $14(a7), a7 */
    if (r->d[0] != 0u) {                            /* 0x0664CE..0x0664D0 tst.l d0 ; beq.b $664f8 */
        push_long(m, r, 0x000664D8u);               /* 0x0664D2 jsr $6ef0.l (0x006EF0 is mid-instruction inside bge.w at 0x006EEE) */
        r->pc = 0x00006EF0u;
        return 0;

        push_word(m, r, 0x0002u);                   /* 0x0664D8 move.w #$2, -(a7) */
        push_long(m, r, 0x0061C81Au);               /* 0x0664DC pea.l $61c81a.l */
        push_long(m, r, 0x00175374u);               /* 0x0664E2 pea.l $175374.l */
        push_long(m, r, 0x000664EEu);               /* 0x0664E8 jsr $6b44.l (0x006B44 is mid-instruction inside move.w at 0x006B42) */
        r->pc = 0x00006B44u;
        return 0;

        r->a[7] += 10u;                             /* 0x0664EE lea.l $a(a7), a7 */
        push_long(m, r, 0x000664F8u);               /* 0x0664F2 jsr $101aa.l (0x0101AA holds table data, not code) */
        r->pc = 0x000101AAu;
        return 0;
    }

    r->a[2] = rd32(m, r->a[7]);                     /* 0x0664F8 movea.l (a7)+, a2 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x0664FA rts */
    return 0;
}
