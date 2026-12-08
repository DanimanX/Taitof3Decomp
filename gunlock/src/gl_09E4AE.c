/* ROM 0x09E4AE: add a Work-RAM delta to eight 0x20-spaced longs at A4+0x9C (via 0x03CDB8),
 * then re-arm the object's script pointer at A4+4 with 0x0009E496 around a call to 0x03D044. */
#include "gl_auto.h"

/* ROM 0x03CDB8: for i = 0..7 add the long at A5-0x294C to the long at A4+0x9C+0x20*i.
 *
 *   03CDB8  lea.l $9C(A4),A0
 *   03CDBC  moveq #$7,D1
 *   03CDBE  move.l -$294C(A5),D0
 *   03CDC2  add.l D0,(A0)        <- loop head
 *   03CDC4  lea.l $20(A0),A0
 *   03CDC8  dbra D1,$3CDC2
 *   03CDCC  rts
 *
 * Leaves A0 = A4+0x19C, D0 = the delta, D1 = -1, and pops its own return address. */
static void sGl_03CDB8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[4] + 0x009Cu;                  /* 0x03CDB8 lea.l $9C(A4),A0 */
    int32_t d1 = 7;                                   /* 0x03CDBC moveq #$7,D1 */
    uint32_t d0 = rd32(m, r->a[5] - 0x294Cu);         /* 0x03CDBE move.l -$294C(A5),D0 */

    for (;;) {                                        /* 0x03CDC2..0x03CDC8 */
        wr32(m, a0, rd32(m, a0) + d0);                /* 0x03CDC2 add.l D0,(A0) */
        a0 += 0x20u;                                  /* 0x03CDC4 lea.l $20(A0),A0 */
        d1 -= 1;                                      /* 0x03CDC8 dbra D1 */
        if (d1 < 0) break;
    }

    r->a[0] = a0;                                     /* A0 = A4+0x19C after the last lea */
    r->d[0] = d0;
    r->d[1] = (uint32_t)d1;                           /* -1 */
    r->a[7] = r->a[7] + 4u;                           /* 0x03CDCC rts */
}

int Gl_09E4AE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    push_long(m, r, 0x0009E4B4u);                     /* 0x09E4AE jsr $3CDB8 */
    sGl_03CDB8(m, r);

    r->d[0] = rd32(m, r->a[4] + 0x10u);               /* 0x09E4B4 move.l $10(A4),D0 */
    r->d[1] = 0x000000C0u;                            /* 0x09E4B8 move.w #$C0,D1 (zero high word) */
    wr32(m, r->a[4] + 0x04u, 0x0009E496u);            /* 0x09E4BC move.l #$9E496,$4(A4) */

    push_long(m, r, 0x0009E4CAu);                     /* 0x09E4C4 jsr $3D044 */
    Gl_03D044(m, r);

    wr32(m, r->a[4] + 0x04u, 0x0009E496u);            /* 0x09E4CA move.l #$9E496,$4(A4) */

    r->a[7] = sp + 4u;                                /* 0x09E4D2 rts */
    return 0;
}
