/* ROM 0x1479B2: advance the 8-entry sprite/effect stream that A4+0x40 walks.
 * Every 8th call (A4+0x3A counts 7..0) it emits one 0x20-byte record at the
 * cursor: command 0x20, two A4+0x22/+0x26 addresses rebased to 0x1200000 and
 * 0x1500000, size 4, the A4+0x3C index (0..7), a zero tail; then it bumps and
 * wraps A4+0x3C, moves the cursor on 0x20 and, when the A4+0x3E count underflows
 * (every 32 records), reseeds it and restarts the cursor at A4+0x2444.
 *
 * The capture (elvactr/work/recipes/1479B2.env) injects with A4 on three
 * synthetic object records in free Work RAM (0x411000/0x411100/0x411200): A4
 * = 0x411000 takes the emit + bpl path, 0x411100 the emit + 0x3E underflow
 * path (cursor reset to A4+0x2444), 0x411200 the early "counter still > 0"
 * return. A4+0x40 points into sprite RAM (0x600400/0x600800), so the emitted
 * records are in the compared SPR snapshot. */
#include "ea_auto.h"

int Ea_1479B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a3, d3, d4;
    uint16_t w;

    w = (uint16_t)(rd16(m, a4 + 0x003Au) - 1u);    /* 0x1479B2 subq.w #$1,$3a(a4) */
    wr16(m, a4 + 0x003Au, w);
    if ((int16_t)w > 0) goto l_7a24;               /* 0x1479B6 bgt.w $147a24 */

    wr16(m, a4 + 0x003Au, 0x0007u);                /* 0x1479BA move.w #$7,$3a(a4) */
    a3 = rd32(m, a4 + 0x0040u);                    /* 0x1479C0 movea.l $40(a4),a3 */
    r->a[3] = a3;
    wr32(m, a3, 0x00000020u);                      /* 0x1479C4 move.l #$20,(a3) */
    d3 = rd32(m, a4 + 0x0022u);                    /* 0x1479CA move.l $22(a4),d3 */
    d4 = rd32(m, a4 + 0x0026u);                    /* 0x1479CE move.l $26(a4),d4 */
    d3 += 0x01200000u;                             /* 0x1479D2 addi.l #$1200000,d3 */
    d4 += 0x01500000u;                             /* 0x1479D8 addi.l #$1500000,d4 */
    r->d[3] = d3;
    r->d[4] = d4;
    wr32(m, a3 + 0x0004u, d3);                     /* 0x1479DE move.l d3,$4(a3) */
    wr32(m, a3 + 0x0008u, d4);                     /* 0x1479E2 move.l d4,$8(a3) */
    wr32(m, a3 + 0x0014u, 0x00000004u);            /* 0x1479E6 move.l #$4,$14(a3) */
    wr16(m, a3 + 0x0018u, rd16(m, a4 + 0x003Cu));  /* 0x1479EE move.w $3c(a4),$18(a3) */
    wr32(m, a3 + 0x001Cu, 0u);                     /* 0x1479F4 move.l #$0,$1c(a3) */
    /* 0x1479FC addq.w #$1,$3c(a4) ; 0x147A00 andi.w #$7,$3c(a4) */
    wr16(m, a4 + 0x003Cu, (uint16_t)(rd16(m, a4 + 0x003Cu) + 1u));
    wr16(m, a4 + 0x003Cu, (uint16_t)(rd16(m, a4 + 0x003Cu) & 0x0007u));
    /* 0x147A06 addi.l #$20,$40(a4) */
    wr32(m, a4 + 0x0040u, rd32(m, a4 + 0x0040u) + 0x00000020u);

    w = (uint16_t)(rd16(m, a4 + 0x003Eu) - 1u);    /* 0x147A0E subq.w #$1,$3e(a4) */
    wr16(m, a4 + 0x003Eu, w);
    if ((int16_t)w >= 0) goto l_7a24;              /* 0x147A12 bpl.w $147a24 */
    wr16(m, a4 + 0x003Eu, 0x001Fu);                /* 0x147A16 move.w #$1f,$3e(a4) */
    a3 = a4 + 0x2444u;                             /* 0x147A1C lea.l $2444(a4),a3 */
    r->a[3] = a3;
    wr32(m, a4 + 0x0040u, a3);                     /* 0x147A20 move.l a3,$40(a4) */

l_7a24:
    r->a[7] += 4u;                                 /* 0x147A24 rts */
    return 0;
}
