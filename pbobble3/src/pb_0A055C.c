/* ROM 0x0A055C: debug/stage-select PLAY STAGE decrement tail (0x0A055C..0x0A0580) and MY CHARA left/right handler (0x0A0582..0x0A05DC), both continuing at 0x0A02CA. */
#include "pb_auto.h"

int Pb_0A055C(const f3mem_t *m, f3regs_t *r)
{
    uint16_t v;

    switch (r->pc) {
    case 0x000A0582u:
        goto L_0A0582;
    case 0x000A055Cu:
    default:
        break;
    }

    v = (uint16_t)(rd16(m, 0x0041F81Au) - 1u);     /* 0x0A055C subi.w #$1, $41f81a.l */
    wr16(m, 0x0041F81Au, v);
    if (v != 0xFFFFu) {                             /* 0x0A0564 bcc.b $a054e */
        r->pc = 0x000A02CAu;                        /* tail bra.w $a02ca */
        return 0;
    }
    if (rd16(m, 0x0041F820u) == 0u) {               /* 0x0A0566..0x0A056C tst.w $41f820.l ; bne.b $a0578 */
        wr16(m, 0x0041F81Au, 2u);                   /* 0x0A056E move.w #$2, $41f81a.l */
        r->pc = 0x000A02CAu;                        /* 0x0A0576 bra.b $a054e -> $a02ca */
        return 0;
    }
    wr16(m, 0x0041F81Au, 0x000Au);                  /* 0x0A0578 move.w #$a, $41f81a.l */
    r->pc = 0x000A02CAu;                            /* 0x0A0580 bra.b $a054e -> $a02ca */
    return 0;

L_0A0582:
    if ((rd8(m, 0x00407955u) & 0x08u) != 0u) {      /* 0x0A0582 btst.b #$3, $407955.l */
        goto L_0A05AE;                              /* 0x0A058A bne.b $a05ae */
    }
    if ((rd8(m, 0x00407959u) & 0x08u) != 0u) {      /* 0x0A058C btst.b #$3, $407959.l */
        goto L_0A05AE;                              /* 0x0A0594 bne.b $a05ae */
    }
    if ((rd8(m, 0x00407955u) & 0x04u) != 0u) {      /* 0x0A0596 btst.b #$2, $407955.l */
        goto L_0A05CA;                              /* 0x0A059E bne.b $a05ca */
    }
    if ((rd8(m, 0x00407959u) & 0x04u) != 0u) {      /* 0x0A05A0 btst.b #$2, $407959.l */
        goto L_0A05CA;                              /* 0x0A05A8 bne.b $a05ca */
    }
    goto L_0A05C6;                                  /* 0x0A05AA bra.w $a05c6 */

L_0A05AE:
    v = (uint16_t)(rd16(m, 0x0041F818u) + 1u);      /* 0x0A05AE addi.w #$1, $41f818.l */
    wr16(m, 0x0041F818u, v);
    if (v >= 8u) {                                  /* 0x0A05B6..0x0A05BE cmpi.w #$8, $41f818.l ; bcs.b $a05c6 */
        wr16(m, 0x0041F818u, 0u);                   /* 0x0A05C0 clr.w $41f818.l */
    }
L_0A05C6:
    r->pc = 0x000A02CAu;                            /* 0x0A05C6 bra.w $a02ca */
    return 0;

L_0A05CA:
    v = (uint16_t)(rd16(m, 0x0041F818u) - 1u);      /* 0x0A05CA subi.w #$1, $41f818.l */
    wr16(m, 0x0041F818u, v);
    if (v != 0xFFFFu) {                             /* 0x0A05D2 bcc.b $a05c6 */
        goto L_0A05C6;
    }
    wr16(m, 0x0041F818u, 7u);                       /* 0x0A05D4 move.w #$7, $41f818.l */
    goto L_0A05C6;                                  /* 0x0A05DC bra.b $a05c6 */
}
