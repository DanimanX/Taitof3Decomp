/* ROM 0x0313D0: jump-table case 3 of 0x031330 (index 3 -> 0x0313D0):
 * same body as 0x031346 but both fields are D2-high - D6 and D3-high - D4;
 * step A0 back one record and rejoin the shared tail at 0x03129C. */
#include "gl_auto.h"

int Gl_0313D0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a4 = r->a[4];
    uint32_t d2 = r->d[2], d3 = r->d[3];
    uint16_t w;

    wr16(m, a0 - 0x0Eu, rd16(m, r->a[2] + 0x0Au));   /* 0x0313D0 move.w $a(a2),-$e(a0) */

    d2 = (d2 << 16) | (d2 >> 16);                     /* 0x0313D6 swap d2 */
    d2 &= 0xFFFF0000u;                                /* 0x0313D8 clr.w d2 */
    d2 -= r->d[6];                                    /* 0x0313DA sub.l d6,d2 */
    d2 = (d2 << 16) | (d2 >> 16);                     /* 0x0313DC swap d2 */
    d2 = (d2 & 0xFFFF0000u) | (d2 & 0xFFFu);          /* 0x0313DE andi.w #$fff,d2 */
    wr16(m, a0 - 0x0Au, (uint16_t)d2);                /* 0x0313E2 move.w d2,-$a(a0) */

    d3 = (d3 << 16) | (d3 >> 16);                     /* 0x0313E6 swap d3 */
    d3 &= 0xFFFF0000u;                                /* 0x0313E8 clr.w d3 */
    d3 -= r->d[4];                                    /* 0x0313EA sub.l d4,d3 */
    d3 = (d3 << 16) | (d3 >> 16);                     /* 0x0313EC swap d3 */
    d3 = (d3 & 0xFFFF0000u) | (d3 & 0xFFFu);          /* 0x0313EE andi.w #$fff,d3 */
    wr16(m, a0 - 0x0Cu, (uint16_t)d3);                /* 0x0313F2 move.w d3,-$c(a0) */

    a0 -= 0x10u;                                      /* 0x0313F6 lea -$10(a0),a0 */
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[0] = a0;

    /* 0x0313FA bra.w 0x03129C */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (r->d[5] & 0xFFFFu); /* 0x03129C move.w d5,d6 */
    wr16(m, a4 + 0x1Cu, (uint16_t)(rd16(m, a4 + 0x1Cu) + 2u)); /* 0x03129E addq.w #$2,$1c(a4) */
    w = (uint16_t)(rd16(m, r->a[7]) - 1u);            /* 0x0312A2 subq.w #$1,(a7) */
    wr16(m, r->a[7], w);
    if ((int16_t)w >= 0)                              /* 0x0312A4 bpl.w $311d0 */
        return -1;                                    /* 0x0311D0 (no capture reaches it yet, not counted) */
    r->a[7] += 2u;                                    /* 0x0312A8 addq.l #$2,a7 */
    r->a[6] = rd32(m, r->a[7]);                       /* 0x0312AA movea.l (a7)+,a6 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                    /* 0x0312AC rts */
    return 0;
}
