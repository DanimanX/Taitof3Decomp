/* ROM 0x09E470: adds the per-frame delta at A5-0x294C to the 8 sprite slots at
 * A4+0x9C (stride 0x20) and to A4+0xC, then calls 0x3D044 and re-arms A4+4 with
 * the return PC 0x09E406. */
#include "gl_auto.h"

/* ROM 0x03CDB8: for i = 0..7 add (A5-0x294C) to the long at A4+0x9C + i*0x20.
 *
 *   03CDB8  lea.l $9c(a4),a0 ; moveq #$7,d1 ; move.l -$294c(a5),d0
 *   03CDC2  add.l d0,(a0) ; lea.l $20(a0),a0 ; dbra d1,$3cdc2
 *   03CDCC  rts
 *
 * Leaves A0 = A4+0x19C, D0 = delta, D1 = -1. */
static void sGl_03CDB8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[4] + 0x009Cu;              /* 0x03CDB8 lea.l $9c(a4),a0 */
    uint32_t d0 = rd32(m, r->a[5] - 0x294Cu);     /* 0x03CDBE */
    int i;

    r->a[0] = a0;
    r->d[1] = 7u;                                 /* 0x03CDBC moveq #$7,d1 */
    r->d[0] = d0;

    for (i = 0; i < 8; i++) {                     /* 0x03CDC2..0x03CDC8 */
        wr32(m, a0, rd32(m, a0) + d0);            /* 0x03CDC2 add.l d0,(a0) */
        a0 += 0x20u;                              /* 0x03CDC4 lea.l $20(a0),a0 */
    }
    r->a[0] = a0;                                 /* A0 = A4+0x19C after the loop */
    r->d[1] = 0xFFFFFFFFu;                        /* dbra falls through with -1 */

    r->a[7] += 4u;                                /* 0x03CDCC rts */
}

int Gl_09E470(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0;

    push_long(m, r, 0x09E476u);                   /* 0x09E470 jsr $3cdb8.l */
    sGl_03CDB8(m, r);

    d0 = rd32(m, a5 - 0x294Cu);                   /* 0x09E476 move.l -$294c(a5),d0 */
    r->d[0] = d0;
    wr32(m, a4 + 0x000Cu, rd32(m, a4 + 0x000Cu) + d0); /* 0x09E47A add.l d0,$c(a4) */

    d0 = rd32(m, a4 + 0x0010u);                   /* 0x09E47E move.l $10(a4),d0 */
    r->d[0] = d0;
    r->d[1] = 0x000000C0u;                        /* 0x09E482 move.w #$c0,d1 */

    push_long(m, r, 0x09E48Cu);                   /* 0x09E486 jsr $3d044.l */
    Gl_03D044(m, r);

    wr32(m, a4 + 0x0004u, 0x0009E406u);           /* 0x09E48C move.l #$9e406,$4(a4) */

    r->a[7] = sp + 4u;                            /* 0x09E494 rts */
    return 0;
}
