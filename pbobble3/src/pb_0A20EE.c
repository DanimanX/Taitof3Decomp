/* ROM 0x0A20EE: step round-clear/win transition (Pb_0A5BCC), update both players' score/field/HUD and object sync via 0x0A2074/0x0A2082. */
#include "pb_auto.h"

int Pb_0A20EE(const f3mem_t *m, f3regs_t *r)
{
    int rc;
    int is_seg = (r->pc == 0x000A20F8u);

    if (is_seg) {
        goto L_0A20F8;
    }

    push_long(m, r, 0x000A20F4u);                   /* 0x0A20EE jsr $a5bcc.l */
    if ((rc = Pb_0A5BCC(m, r)) < 0) return rc;

    if ((uint16_t)r->d[0] != 0u) {                  /* 0x0A20F4..0x0A20F6 tst.w d0 ; beq.b $a2082 */
L_0A20F8:
        wr16(m, 0x0041F7DAu, 0u);                   /* 0x0A20F8 clr.w $41f7da.l */
        if (rd16(m, 0x0041F76Cu) == 3u) {           /* 0x0A20FE..0x0A2106 cmpi.w #$3, $41f76c.l ; bne.b $a214c */
            if ((rd8(m, 0x0041F83Cu) & 0x10u) != 0u) { /* 0x0A2108..0x0A2110 btst.b #$4, $41f83c.l ; beq.b $a2130 */
                if (rd8(m, 0x0041F85Eu) == 1u) {    /* 0x0A2112..0x0A211A cmpi.b #$1, $41f85e.l ; bne.b $a214c */
                    push_long(m, r, 0x000A2122u);   /* 0x0A211C jsr $a81e8.l */
                    if ((rc = Pb_0A81E8(m, r)) < 0) return rc;
                    push_long(m, r, 0x000A2128u);   /* 0x0A2122 jsr $b4774.l */
                    if ((rc = Pb_0B4774(m, r)) < 0) return rc;
                    push_long(m, r, 0x000A212Eu);   /* 0x0A2128 jsr $a8436.l */
                    if ((rc = Pb_0A8436(m, r)) < 0) return rc;
                    goto L_0A214C;                  /* 0x0A212E bra.b $a214c */
                }
            } else if (rd8(m, 0x0041F85Eu) == 2u) { /* 0x0A2130..0x0A2138 cmpi.b #$2, $41f85e.l ; bne.b $a214c */
                push_long(m, r, 0x000A2140u);       /* 0x0A213A jsr $a829e.l */
                if ((rc = Pb_0A829E(m, r)) < 0) return rc;
                push_long(m, r, 0x000A2146u);       /* 0x0A2140 jsr $b4774.l */
                if ((rc = Pb_0B4774(m, r)) < 0) return rc;
                push_long(m, r, 0x000A214Cu);       /* 0x0A2146 jsr $a8474.l */
                if ((rc = Pb_0A8474(m, r)) < 0) return rc;
            }
        }
L_0A214C:
        if (is_seg) {
            r->pc = 0x000A2074u;                    /* 0x0A214C bra.w $a2074 */
            return 0;
        }
        /* 0x0A214C bra.w $a2074 */
        wr16(m, 0x0041F7DAu, 0u);                   /* 0x0A2074 clr.w $41f7da.l */
        wr16(m, 0x0041F774u, (uint16_t)(rd16(m, 0x0041F774u) + 1u)); /* 0x0A207A addi.w #$1, $41f774.l */
    }

    /* 0x0A2082: */
    push_long(m, r, 0x000A2088u);                   /* 0x0A2082 jsr $a905c.l */
    if ((rc = Pb_0A905C(m, r)) < 0) return rc;
    push_long(m, r, 0x000A208Eu);                   /* 0x0A2088 jsr $a81e8.l */
    if ((rc = Pb_0A81E8(m, r)) < 0) return rc;
    push_long(m, r, 0x000A2094u);                   /* 0x0A208E jsr $afea6.l */
    if ((rc = Pb_0AFEA6(m, r)) < 0) return rc;
    push_long(m, r, 0x000A209Au);                   /* 0x0A2094 jsr $b5072.l */
    if ((rc = Pb_0B5072(m, r)) < 0) return rc;
    push_long(m, r, 0x000A20A0u);                   /* 0x0A209A jsr $b2362.l */
    if ((rc = Pb_0B2362(m, r)) < 0) return rc;
    push_long(m, r, 0x000A20A6u);                   /* 0x0A20A0 jsr $a8fc4.l */
    if ((rc = Pb_0A8FC4(m, r)) < 0) return rc;
    push_long(m, r, 0x000A20ACu);                   /* 0x0A20A6 jsr $b462e.l */
    if ((rc = Pb_0B462E(m, r)) < 0) return rc;
    push_long(m, r, 0x000A20B2u);                   /* 0x0A20AC jsr $a8436.l */
    if ((rc = Pb_0A8436(m, r)) < 0) return rc;
    push_long(m, r, 0x000A20B8u);                   /* 0x0A20B2 jsr $a829e.l */
    if ((rc = Pb_0A829E(m, r)) < 0) return rc;
    push_long(m, r, 0x000A20BEu);                   /* 0x0A20B8 jsr $afea6.l */
    if ((rc = Pb_0AFEA6(m, r)) < 0) return rc;
    push_long(m, r, 0x000A20C4u);                   /* 0x0A20BE jsr $b5096.l */
    if ((rc = Pb_0B5096(m, r)) < 0) return rc;
    push_long(m, r, 0x000A20CAu);                   /* 0x0A20C4 jsr $b2362.l */
    if ((rc = Pb_0B2362(m, r)) < 0) return rc;
    push_long(m, r, 0x000A20D0u);                   /* 0x0A20CA jsr $a8fc4.l */
    if ((rc = Pb_0A8FC4(m, r)) < 0) return rc;
    push_long(m, r, 0x000A20D6u);                   /* 0x0A20D0 jsr $b462e.l */
    if ((rc = Pb_0B462E(m, r)) < 0) return rc;
    push_long(m, r, 0x000A20DCu);                   /* 0x0A20D6 jsr $a8474.l */
    if ((rc = Pb_0A8474(m, r)) < 0) return rc;
    push_long(m, r, 0x000A20E2u);                   /* 0x0A20DC jsr $aa012.l */
    if ((rc = Pb_0AA012(m, r)) < 0) return rc;
    push_long(m, r, 0x000A20E8u);                   /* 0x0A20E2 jsr $aadec.l */
    if ((rc = Pb_0AADEC(m, r)) < 0) return rc;
    push_long(m, r, 0x000A20ECu);                   /* 0x0A20E8 bsr.w $a2d66 */
    if ((rc = Pb_0A2D66(m, r)) < 0) return rc;

    r->a[7] += 4u;                                  /* 0x0A20EC rts */
    return 0;
}
