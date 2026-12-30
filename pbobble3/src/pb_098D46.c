/* ROM 0x098D46: initialize sprite object A4 from descriptor stream A2, index D0.w, X pos D1.w, and arm 0x098D76 in (A6). */
#include "pb_auto.h"

int Pb_098D46(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a4 = r->a[4];
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];

    wr16(m, a4 + 0x28u, d0w);                       /* 0x098D46 move.w d0, $28(a4) */
    wr32(m, a4 + 0x1Cu, rd32(m, a2));               /* 0x098D4A move.l (a2)+, $1c(a4) */
    a2 += 4u;
    wr32(m, a4 + 0x00u, rd32(m, a2));               /* 0x098D4E move.l (a2)+, (a4) */
    a2 += 4u;
    wr32(m, a4 + 0x2Cu, rd32(m, a2));               /* 0x098D50 move.l (a2)+, $2c(a4) */
    a2 += 4u;
    wr16(m, a4 + 0x22u, rd16(m, a2));               /* 0x098D54 move.w (a2)+, $22(a4) */
    a2 += 2u;
    wr16(m, a4 + 0x04u, rd16(m, a2));               /* 0x098D58 move.w (a2)+, $4(a4) */
    a2 += 2u;
    wr16(m, a4 + 0x26u, rd16(m, a2));               /* 0x098D5C move.w (a2)+, $26(a4) */
    a2 += 2u;
    wr16(m, a4 + 0x10u, d1w);                       /* 0x098D60 move.w d1, $10(a4) */
    wr16(m, a4 + 0x08u, d1w);                       /* 0x098D64 move.w d1, $8(a4) */
    wr16(m, a4 + 0x0Cu, 0x0078u);                   /* 0x098D68 move.w #$78, $c(a4) */
    wr32(m, r->a[6], 0x00098D76u);                  /* 0x098D6E move.l #$98d76, (a6) */

    r->a[2] = a2;
    r->a[7] += 4u;                                  /* 0x098D74 rts */
    return 0;
}
