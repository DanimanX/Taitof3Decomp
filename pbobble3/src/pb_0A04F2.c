/* ROM 0x0A04F6: debug/stage-select PLAY STAGE left/right handler (0A04F2..0A04F5 is the "10\0\xff" string read by 0A035E in pb_0A0190.c; code starts at 0x0A04F6 and jumps to 0A02CA or 0A055C). */
#include "pb_auto.h"

int Pb_0A04F2(const f3mem_t *m, f3regs_t *r)
{
    uint16_t v;

    /* DATA 0x0A04F2-0x0A04F5: "10\0\xff" string read by 0A035E lea.l $a04f2.l, a1 (pb_0A0190.c). */
    if ((rd8(m, 0x00407955u) & 0x08u) != 0u) {      /* 0x0A04F6 btst.b #$3, $407955.l */
        goto L_0A0522;                              /* 0x0A04FE bne.b $a0522 */
    }
    if ((rd8(m, 0x00407959u) & 0x08u) != 0u) {      /* 0x0A0500 btst.b #$3, $407959.l */
        goto L_0A0522;                              /* 0x0A0508 bne.b $a0522 */
    }
    if ((rd8(m, 0x00407955u) & 0x04u) != 0u) {      /* 0x0A050A btst.b #$2, $407955.l */
        r->pc = 0x000A055Cu;                        /* 0x0A0512 bne.b $a055c */
        return 0;
    }
    if ((rd8(m, 0x00407959u) & 0x04u) != 0u) {      /* 0x0A0514 btst.b #$2, $407959.l */
        r->pc = 0x000A055Cu;                        /* 0x0A051C bne.b $a055c */
        return 0;
    }
    r->pc = 0x000A02CAu;                            /* 0x0A051E bra.w $a02ca */
    return 0;

L_0A0522:
    v = (uint16_t)(rd16(m, 0x0041F81Au) + 1u);      /* 0x0A0522 addi.w #$1, $41f81a.l */
    wr16(m, 0x0041F81Au, v);
    if (rd16(m, 0x0041F820u) != 0u) {               /* 0x0A052A tst.w $41f820.l */
        goto L_0A053E;                              /* 0x0A0530 bne.b $a053e */
    }
    if (v < 3u) {                                   /* 0x0A0532 cmpi.w #$3, $41f81a.l */
        goto L_0A054E;                              /* 0x0A053A bcs.b $a054e */
    }
    goto L_0A0548;                                  /* 0x0A053C bra.b $a0548 */

L_0A053E:
    if (v < 0x000Bu) {                              /* 0x0A053E cmpi.w #$b, $41f81a.l */
        goto L_0A054E;                              /* 0x0A0546 bcs.b $a054e */
    }

L_0A0548:
    wr16(m, 0x0041F81Au, 0u);                       /* 0x0A0548 clr.w $41f81a.l */

L_0A054E:
    r->pc = 0x000A02CAu;                            /* 0x0A054E bra.w $a02ca */
    return 0;
}
