/* ROM 0x05EDAE: play sound 0x18, decrement 0x41F84B (resetting timers/state 0x0B on underflow), and call graphics/data table targets 0x146C48..0x1492D0 and 0x060074 (segment-captured via injection). */
#include "pb_auto.h"

int Pb_05EDAE(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    switch (r->pc) {
    case 0x05EDCAu: goto L_05EDCA;
    case 0x05EDE8u: goto L_05EDE8;
    case 0x05EDEEu: goto L_05EDEE;
    case 0x05EDF4u: goto L_05EDF4;
    case 0x05EDFAu: goto L_05EDFA;
    case 0x05EE00u: goto L_05EE00;
    case 0x05EE06u: goto L_05EE06;
    case 0x05EE0Cu: goto L_05EE0C;
    case 0x05EE12u: goto L_05EE12;
    case 0x05EE18u: goto L_05EE18;
    case 0x05EE1Eu: goto L_05EE1E;
    case 0x05EE22u: goto L_05EE22;
    default: break;
    }

    push_word(m, r, 0x0018u);                       /* 0x05EDAE move.w #$18, -(a7) */
    push_long(m, r, 0x0005EDB8u);                   /* 0x05EDB2 jsr $3d04.l */
    if ((rc = Pb_003D04(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 2u;                                  /* 0x05EDB8 lea.l $2(a7), a7 */

    {
        uint8_t v = rd8(m, 0x0041F84Bu);            /* 0x05EDBC subi.b #$1, $41f84b.l */
        uint8_t nv = (uint8_t)(v - 1u);
        wr8(m, 0x0041F84Bu, nv);
        if (v == 0u) {                              /* 0x05EDC4 bcc.b $5ede0 */
            push_long(m, r, 0x0005EDCAu);           /* 0x05EDC6 bsr.w $60412 (mid-routine of 0x060402) */
            r->pc = 0x00060412u;
            return 0;
        }
    }

    wr8(m, 0x0041F84Cu, 0x3Bu);                     /* 0x05EDE0 move.b #$3b, $41f84c.l */
    goto L_05EDE8;

L_05EDCA:
    wr16(m, 0x0041F7DAu, 0u);                       /* 0x05EDCA clr.w $41f7da.l */
    wr16(m, 0x0041F774u, 0u);                       /* 0x05EDD0 clr.w $41f774.l */
    wr16(m, 0x0041F772u, 0x000Bu);                  /* 0x05EDD6 move.w #$b, $41f772.l */
    goto L_05EDE8;                                  /* 0x05EDDE bra.b $5ede8 */

L_05EDE8:
    push_long(m, r, 0x0005EDEEu);                   /* 0x05EDE8 jsr $146c48.l (ROM data table) */
    r->pc = 0x00146C48u;
    return 0;

L_05EDEE:
    push_long(m, r, 0x0005EDF4u);                   /* 0x05EDEE jsr $14de2a.l (ROM data table) */
    r->pc = 0x0014DE2Au;
    return 0;

L_05EDF4:
    push_long(m, r, 0x0005EDFAu);                   /* 0x05EDF4 jsr $1526f6.l (ROM data table) */
    r->pc = 0x001526F6u;
    return 0;

L_05EDFA:
    push_long(m, r, 0x0005EE00u);                   /* 0x05EDFA jsr $14fe10.l (ROM data table) */
    r->pc = 0x0014FE10u;
    return 0;

L_05EE00:
    push_long(m, r, 0x0005EE06u);                   /* 0x05EE00 jsr $147980.l (ROM data table) */
    r->pc = 0x00147980u;
    return 0;

L_05EE06:
    push_long(m, r, 0x0005EE0Cu);                   /* 0x05EE06 jsr $151dfe.l (ROM data table) */
    r->pc = 0x00151DFEu;
    return 0;

L_05EE0C:
    push_long(m, r, 0x0005EE12u);                   /* 0x05EE0C jsr $146e96.l (ROM data table) */
    r->pc = 0x00146E96u;
    return 0;

L_05EE12:
    push_long(m, r, 0x0005EE18u);                   /* 0x05EE12 jsr $14864e.l (ROM data table) */
    r->pc = 0x0014864Eu;
    return 0;

L_05EE18:
    push_long(m, r, 0x0005EE1Eu);                   /* 0x05EE18 jsr $1492d0.l (ROM data table) */
    r->pc = 0x001492D0u;
    return 0;

L_05EE1E:
    push_long(m, r, 0x0005EE22u);                   /* 0x05EE1E bsr.w $60074 (ROM data table) */
    r->pc = 0x00060074u;
    return 0;

L_05EE22:
    r->pc = rd32(m, r->a[7]);                       /* 0x05EE22 rts */
    r->a[7] += 4u;
    return 0;
}
