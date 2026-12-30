/* ROM 0x0905CA: draw a map/scroll tile sprite at (D2, D3) offset by *(A5+0x3016)->+4 using Pb_002A70. */
#include "pb_auto.h"

int Pb_0905CA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0;
    uint16_t d2 = (uint16_t)r->d[2];
    uint16_t d3 = (uint16_t)r->d[3];

    /* 0x0905CA movem.l d2-d3/a0, -(a7) */
    r->a[7] = sp - 12u;
    wr32(m, r->a[7] + 0u, r->d[2]);
    wr32(m, r->a[7] + 4u, r->d[3]);
    wr32(m, r->a[7] + 8u, r->a[0]);

    a0 = rd32(m, a5 + 0x3016u);                 /* 0x0905CE movea.l $3016(a5), a0 */
    a0 = rd32(m, a0 + 4u);                      /* 0x0905D2 movea.l $4(a0), a0 */
    d2 = (uint16_t)(d2 + rd16(m, a0 + 4u));     /* 0x0905D6 add.w $4(a0), d2 */
    d3 = (uint16_t)(d3 + rd16(m, a0 + 6u));     /* 0x0905DA add.w $6(a0), d3 */

    r->a[0] = a0;
    r->d[2] = set_word(r->d[2], d2);
    r->d[3] = set_word(r->d[3], d3);

    push_word(m, r, rd16(m, a0 + 8u));          /* 0x0905DE move.w $8(a0), -(a7) */
    push_word(m, r, 0x01A2u);                   /* 0x0905E2 move.w #$1a2, -(a7) */
    push_word(m, r, d3);                        /* 0x0905E6 move.w d3, -(a7) */
    push_word(m, r, d2);                        /* 0x0905E8 move.w d2, -(a7) */
    push_word(m, r, 0u);                        /* 0x0905EA move.w #$0, -(a7) */
    push_long(m, r, rd32(m, a0));               /* 0x0905EE move.l (a0), -(a7) */
    push_long(m, r, 0x000905F6u);               /* 0x0905F0 jsr $2a70.l */
    Pb_002A70(m, r);
    r->a[7] += 14u;                             /* 0x0905F6 lea.l $e(a7), a7 */

    /* 0x0905FA movem.l (a7)+, d2-d3/a0 */
    r->d[2] = rd32(m, r->a[7] + 0u);
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;                          /* 0x0905FE rts */
    return 0;
}
