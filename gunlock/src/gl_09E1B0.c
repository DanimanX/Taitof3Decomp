/* ROM 0x09E1B0: scroll the eight trail slots at A4+0x9C..0x17C and A4+0x0C by A5-0x294C, then switch handler to 0x09E1C8. */
#include "gl_auto.h"

/* ROM 0x03CDB8: add A5-0x294C to eight longwords spaced by 0x20 starting at A4+0x9C. */
static void sGl_03CDB8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[4] + 0x009Cu;                                    /* 0x03CDB8 lea.l $9c(a4), a0 */
    uint16_t d1w = 7u;                                                  /* 0x03CDBC moveq #$7, d1 */
    uint32_t d0 = rd32(m, r->a[5] - 0x294Cu);                           /* 0x03CDBE move.l -$294c(a5), d0 */

    r->d[0] = d0;
    do {
        wr32(m, a0, rd32(m, a0) + d0);                                  /* 0x03CDC2 add.l d0, (a0) */
        a0 += 0x20u;                                                    /* 0x03CDC4 lea.l $20(a0), a0 */
    } while (d1w-- != 0u);                                              /* 0x03CDC8 dbra d1, $3cdc2 */

    r->d[1] = set_word(r->d[1], d1w);
    r->a[0] = a0;
    r->a[7] += 4u;                                                      /* 0x03CDCC rts */
}

int Gl_09E1B0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    push_long(m, r, 0x0009E1B6u);                                       /* 0x09E1B0 jsr $3cdb8.l */
    sGl_03CDB8(m, r);

    r->d[0] = rd32(m, a5 - 0x294Cu);                                    /* 0x09E1B6 move.l -$294c(a5), d0 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]);                 /* 0x09E1BA add.l d0, $c(a4) */
    wr32(m, a4 + 0x04u, 0x0009E1C8u);                                   /* 0x09E1BE move.l #$9e1c8, $4(a4) */
    r->a[7] += 4u;                                                      /* 0x09E1C6 rts */
    return 0;
}
