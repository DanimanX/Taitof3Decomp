/* ROM 0x031346: jump-table case 0 of 0x031330 (index 0 -> 0x031346):
 * patch the sprite record at A0-0x0E with the word at A2+0x0A, then derive
 * the two 12-bit fields at A0-0x0A (from D2/D6, added) and A0-0x0C (from
 * D3/D4, added), step A0 back one record, and rejoin the shared tail at
 * 0x03129C (D6 = D5, bump A4+0x1C, pop the loop counter and A6, rts). */
#include "gl_auto.h"

int Gl_031346(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a4 = r->a[4];
    uint32_t d2 = r->d[2], d3 = r->d[3];
    uint16_t w;

    wr16(m, a0 - 0x0Eu, rd16(m, r->a[2] + 0x0Au));   /* 0x031346 move.w $a(a2),-$e(a0) */

    d2 = (d2 << 16) | (d2 >> 16);                     /* 0x03134C swap d2 */
    d2 &= 0xFFFF0000u;                                /* 0x03134E clr.w d2 */
    d2 += r->d[6];                                    /* 0x031350 add.l d6,d2 */
    d2 = (d2 << 16) | (d2 >> 16);                     /* 0x031352 swap d2 */
    d2 = (d2 & 0xFFFF0000u) | (d2 & 0xFFFu);          /* 0x031354 andi.w #$fff,d2 */
    wr16(m, a0 - 0x0Au, (uint16_t)d2);                /* 0x031358 move.w d2,-$a(a0) */

    d3 = (d3 << 16) | (d3 >> 16);                     /* 0x03135C swap d3 */
    d3 &= 0xFFFF0000u;                                /* 0x03135E clr.w d3 */
    d3 += r->d[4];                                    /* 0x031360 add.l d4,d3 */
    d3 = (d3 << 16) | (d3 >> 16);                     /* 0x031362 swap d3 */
    d3 = (d3 & 0xFFFF0000u) | (d3 & 0xFFFu);          /* 0x031364 andi.w #$fff,d3 */
    wr16(m, a0 - 0x0Cu, (uint16_t)d3);                /* 0x031368 move.w d3,-$c(a0) */

    a0 -= 0x10u;                                      /* 0x03136C lea -$10(a0),a0 */
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[0] = a0;

    /* 0x031370 bra.w 0x03129C */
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
