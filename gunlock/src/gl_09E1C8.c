/* ROM 0x09E1C8: add scroll delta A5-0x294C to child slots and A4+0x0C, set state 0x09E122, and tail-jump to 0x03D044. */
#include "gl_auto.h"

/* ROM 0x03CDB8: add long A5-0x294C to 8 longs at A4+0x9C (stride 0x20). */
static int sub_03CDB8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[4] + 0x9Cu;                      /* 0x03CDB8 lea.l $9c(a4), a0 */
    uint32_t d0 = rd32(m, r->a[5] - 0x294Cu);           /* 0x03CDBE move.l -$294c(a5), d0 */
    uint16_t d1w = 7u;                                  /* 0x03CDBC moveq #$7, d1 */

    for (;;) {
        wr32(m, a0, rd32(m, a0) + d0);                  /* 0x03CDC2 add.l d0, (a0) */
        a0 += 0x20u;                                    /* 0x03CDC4 lea.l $20(a0), a0 */
        d1w = (uint16_t)(d1w - 1u);
        if (d1w == 0xFFFFu)                             /* 0x03CDC8 dbra d1, $3cdc2 */
            break;
    }

    r->a[0] = a0;
    r->d[0] = d0;
    r->d[1] = 0x0000FFFFu;
    r->a[7] += 4u;                                      /* 0x03CDCC rts */
    return 0;
}

int Gl_09E1C8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0;

    push_long(m, r, 0x0009E1CEu);                       /* 0x09E1C8 jsr $3cdb8.l */
    sub_03CDB8(m, r);

    d0 = rd32(m, a5 - 0x294Cu);                         /* 0x09E1CE move.l -$294c(a5), d0 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0);      /* 0x09E1D2 add.l d0, $c(a4) */
    r->d[0] = rd32(m, a4 + 0x10u);                      /* 0x09E1D6 move.l $10(a4), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x46u));   /* 0x09E1DA move.w $46(a4), d1 */
    wr32(m, a4 + 0x04u, 0x0009E122u);                   /* 0x09E1DE move.l #$9e122, $4(a4) */
    return Gl_03D044(m, r);                             /* 0x09E1E6 jmp $3d044.l */
}
