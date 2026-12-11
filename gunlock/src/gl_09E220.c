/* ROM 0x09E220: advance the 8 object Y-history slots by global scroll delta, then set state +4 to 0x09E230. */
#include "gl_auto.h"

/* ROM 0x03CDB8: add -$294C(A5) to 8 longwords at A4+0x9C spaced by 0x20. */
static void s_03CDB8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[4] + 0x9Cu;                  /* 0x03CDB8 lea.l $9c(a4),a0 */
    uint32_t d0 = rd32(m, r->a[5] - 0x294Cu);       /* 0x03CDBE move.l -$294c(a5),d0 */
    uint16_t i;

    for (i = 0u; i < 8u; i++) {                     /* 0x03CDBC moveq #$7,d1 ; 0x03CDC8 dbra d1,$3cdc2 */
        wr32(m, a0, rd32(m, a0) + d0);              /* 0x03CDC2 add.l d0,(a0) */
        a0 += 0x20u;                                /* 0x03CDC4 lea.l $20(a0),a0 */
    }
    r->a[0] = a0;
    r->d[0] = d0;
    r->d[1] = 0x0000FFFFu;                          /* dbra ends at 0xFFFF in D1.w */
    r->a[7] += 4u;                                  /* 0x03CDCC rts */
}

int Gl_09E220(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0009E226u);                   /* 0x09E220 jsr $3cdb8.l */
    s_03CDB8(m, r);
    wr32(m, r->a[4] + 4u, 0x0009E230u);             /* 0x09E226 move.l #$9e230,$4(a4) */
    r->a[7] += 4u;                                  /* 0x09E22E rts */
    return 0;
}
