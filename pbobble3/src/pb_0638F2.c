/* ROM 0x0638F2: UNVERIFIED (no callers; calls 0x14FCFE/0x14FD9C/0x151262/0x1562BA which hold ROM data, not code, and yields via trap #$5): object scheduler task body. */
#include "pb_auto.h"

int Pb_0638F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0;
    int rc;

    switch (r->pc) {
    case 0x000638F2u: goto L_0638F2;
    case 0x00063900u: goto L_063900;
    case 0x00063908u: goto L_063908;
    case 0x0006390Eu: goto L_06390E;
    case 0x00063930u: goto L_063930;
    case 0x00063968u: goto L_063968;
    case 0x00063974u: goto L_063974;
    case 0x0006398Cu: goto L_06398C;
    default: break;
    }

L_0638F2:
    push_long(m, r, 0x000638F6u);                   /* 0x0638F2 bsr.w $639d2 */
    if ((rc = Pb_0639D2(m, r)) < 0) return rc;
    push_long(m, r, 0x000638FAu);                   /* 0x0638F6 bsr.w $63a1c */
    if ((rc = Pb_063A1C(m, r)) < 0) return rc;
    push_long(m, r, 0x00063900u);                   /* 0x0638FA jsr $14fcfe.l (ROM data, not code) */
    r->pc = 0x0014FCFEu;
    return 0;

L_063900:
    wr16(m, a5 - 0x60D6u, 0u);                      /* 0x063900 move.w #$0, -$60d6(a5) */
L_063906:
    r->pc = 0x00063906u;                            /* 0x063906 trap #$5 */
    return 0;

L_063908:
    push_long(m, r, 0x0006390Eu);                   /* 0x063908 jsr $14fd9c.l (ROM data, not code) */
    r->pc = 0x0014FD9Cu;
    return 0;

L_06390E:
    d0 = rd32(m, a5 - 0x60E6u);                     /* 0x06390E move.l -$60e6(a5), d0 */
    r->d[0] = d0;
    if (d0 == 0u) {                                 /* 0x063912 beq.b $63906 */
        goto L_063906;
    }
    r->a[4] = d0;                                   /* 0x063914 movea.l d0, a4 */
    r->a[0] = 0x00406A94u;                          /* 0x063916 lea.l $406a94.l, a0 */

    for (;;) {
        if (rd32(m, r->a[4]) != 0u &&               /* 0x06391C..0x06391E tst.l (a4) ; beq.b $6393a */
            (rd8(m, r->a[4] + 0x5Fu) & 0x02u) == 0u) { /* 0x063920..0x063926 bftst $5e(a4){14:1} ; bne.b $6393a */
            uint32_t save_sp = r->a[7] - 8u;        /* 0x063928 movem.l d1/a0, -(a7) */
            r->a[7] = save_sp;
            wr32(m, save_sp + 0u, r->d[1]);
            wr32(m, save_sp + 4u, r->a[0]);
            r->a[6] = rd32(m, r->a[4]);             /* 0x06392C movea.l (a4), a6 */
            push_long(m, r, 0x00063930u);           /* 0x06392E jsr (a6) */
            r->pc = r->a[6];
            return 0;
L_063930:
            r->d[1] = rd32(m, r->a[7] + 0u);        /* 0x063930 movem.l (a7)+, d1/a0 */
            r->a[0] = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;
            if (rd32(m, r->a[4]) == 0u) {           /* 0x063934..0x063936 tst.l (a4) ; bne.b $6393a */
                wr32(m, r->a[0], r->a[4]);          /* 0x063938 move.l a4, (a0)+ */
                r->a[0] += 4u;
            }
        }
        d0 = rd32(m, r->a[4] + 0x38u);              /* 0x06393A move.l $38(a4), d0 */
        r->d[0] = d0;
        if (d0 == 0u) {                             /* 0x06393E beq.w $63946 */
            break;
        }
        r->a[4] = d0;                               /* 0x063942 movea.l d0, a4 */
        /* 0x063944 bra.b $6391c */
    }

    while (r->a[0] != 0x00406A94u) {                /* 0x063946..0x06394C cmpa.l #$406a94, a0 ; beq.w $63962 */
        uint32_t save_sp;
        r->a[0] -= 4u;                              /* 0x063950 subq.w #$4, a0 */
        r->a[4] = rd32(m, r->a[0]);                 /* 0x063952 movea.l (a0), a4 */
        save_sp = r->a[7] - 4u;                     /* 0x063954 movem.l a0, -(a7) */
        r->a[7] = save_sp;
        wr32(m, save_sp, r->a[0]);
        push_long(m, r, 0x0006395Cu);               /* 0x063958 bsr.w $63aee */
        if ((rc = Pb_063AEE(m, r)) < 0) return rc;
        r->a[0] = rd32(m, r->a[7]);                 /* 0x06395C movem.l (a7)+, a0 */
        r->a[7] += 4u;
        /* 0x063960 bra.b $63946 */
    }

    push_long(m, r, 0x00063968u);                   /* 0x063962 jsr $151262.l (ROM data, not code) */
    r->pc = 0x00151262u;
    return 0;

L_063968:
    if (rd16(m, a5 + 0x1D3Au) == 0u) {              /* 0x063968..0x06396C tst.w $1d3a(a5) ; bne.b $63974 */
        push_long(m, r, 0x00063974u);               /* 0x06396E jsr $1562ba.l (ROM data, not code) */
        r->pc = 0x001562BAu;
        return 0;
    }

L_063974:
    if (rd16(m, a5 + 0x1CE8u) != 0u) {              /* 0x063974..0x063978 tst.w $1ce8(a5) ; beq.b $6398c */
        push_long(m, r, 0x0006397Eu);               /* 0x06397A bsr.w $639a8 */
        if ((rc = Pb_0639A8(m, r)) < 0) return rc;
        push_long(m, r, 0x00063982u);               /* 0x06397E bsr.w $639d2 */
        if ((rc = Pb_0639D2(m, r)) < 0) return rc;
        push_long(m, r, 0x00063986u);               /* 0x063982 bsr.w $63a1c */
        if ((rc = Pb_063A1C(m, r)) < 0) return rc;
        push_long(m, r, 0x0006398Cu);               /* 0x063986 jsr $14fcfe.l (ROM data, not code) */
        r->pc = 0x0014FCFEu;
        return 0;
    }

L_06398C:
    if (rd16(m, a5 - 0x60D6u) != 0u) {              /* 0x06398C..0x063990 tst.w -$60d6(a5) ; beq.b $639a4 */
        push_long(m, r, 0x00063996u);               /* 0x063992 bsr.w $639a8 */
        if ((rc = Pb_0639A8(m, r)) < 0) return rc;
        push_long(m, r, 0x0006399Au);               /* 0x063996 bsr.w $639d2 */
        if ((rc = Pb_0639D2(m, r)) < 0) return rc;
        push_long(m, r, 0x0006399Eu);               /* 0x06399A bsr.w $63a1c */
        if ((rc = Pb_063A1C(m, r)) < 0) return rc;
        push_long(m, r, 0x00063906u);               /* 0x06399E jsr $14fcfe.l (ROM data, not code) */
        r->pc = 0x0014FCFEu;
        return 0;
    }

    goto L_063906;                                  /* 0x0639A4 bra.w $63906 */
}
