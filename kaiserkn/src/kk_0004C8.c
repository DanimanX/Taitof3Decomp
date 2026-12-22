/* ROM 0x0004C8: IRQ3 video sync handler; if 0x408112 != 0 set 0x408113=0xFF, clear 0x408112, and RTE (0x0004DC); otherwise set SR=0x2200 and fall through to IRQ2 VBlank (0x0004E4). */
#include "kk_auto.h"

/* DATA 0x0004DE-0x0004DF: FFFF alignment padding between the rte at 0x0004DC and 0x0004E0. */
int Kk_0004C8(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x000004C8u:
        goto L_0004C8;
    default:
        return -1;
    }

L_0004C8:
    /* 0x0004C8  tst.b $408112.l ; 0x0004CE  beq.b $4e0 */
    if (rd8(m, 0x00408112u) == 0u) {
        r->sr = 0x2200u;                                           /* 0x0004E0 move.w #$2200, sr */
        r->pc = 0x000004E4u;
        return Kk_0004E4(m, r);
    }
    /* 0x0004D0  st.b $408113.l */
    wr8(m, 0x00408113u, 0xFFu);
    /* 0x0004D6  clr.b $408112.l */
    wr8(m, 0x00408112u, 0x00u);
    /* 0x0004DC  rte (exit PC for segment harness) */
    r->pc = 0x000004DCu;
    return 0;
}
