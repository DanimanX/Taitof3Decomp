/* ROM 0x093E8C: initialize animated sprite object A4 from D0-D7 and script A0, call Pb_08A414, and arm 0x093EC8 in (A6). */
#include "pb_auto.h"

int Pb_093E8C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int rc;

    wr16(m, a4 + 0x08u, (uint16_t)r->d[0]);             /* 0x093E8C move.w d0,$8(a4) */
    wr16(m, a4 + 0x0Cu, (uint16_t)r->d[1]);             /* 0x093E90 move.w d1,$c(a4) */
    wr16(m, a4 + 0x0Au, 0u);                            /* 0x093E94 clr.w $a(a4) */
    wr16(m, a4 + 0x0Eu, 0u);                            /* 0x093E98 clr.w $e(a4) */
    wr32(m, a4 + 0x10u, r->d[2]);                       /* 0x093E9C move.l d2,$10(a4) */
    wr32(m, a4 + 0x14u, r->d[3]);                       /* 0x093EA0 move.l d3,$14(a4) */
    wr16(m, a4 + 0x20u, (uint16_t)r->d[4]);             /* 0x093EA4 move.w d4,$20(a4) */
    wr16(m, a4 + 0x22u, (uint16_t)r->d[5]);             /* 0x093EA8 move.w d5,$22(a4) */
    wr8(m, a4 + 0x28u, (uint8_t)r->d[6]);               /* 0x093EAC move.b d6,$28(a4) */
    wr16(m, a4 + 0x2Au, (uint16_t)r->d[7]);             /* 0x093EB0 move.w d7,$2a(a4) */

    push_long(m, r, a4);                                /* 0x093EB4 move.l a4,-(a7) */
    push_long(m, r, r->a[0]);                           /* 0x093EB6 move.l a0,-(a7) */
    push_long(m, r, 0x00093EBEu);                       /* 0x093EB8 jsr $8a414.l */
    if ((rc = Pb_08A414(m, r)) < 0) return rc;
    r->a[7] += 8u;                                      /* 0x093EBE addq.w #$8,a7 */

    wr32(m, r->a[6], 0x00093EC8u);                      /* 0x093EC0 move.l #$93ec8,(a6) */
    r->a[7] += 4u;                                      /* 0x093EC6 rts */
    return 0;
}
