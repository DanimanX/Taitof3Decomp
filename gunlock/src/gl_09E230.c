/* ROM 0x09E230: scroll particle slot positions via 0x03CDB8, set next state 0x09E1EC, and tail-jump to 0x03D044. */
#include "gl_auto.h"

/* ROM 0x03CDB8: add scroll delta *(A5-0x294C) to the eight particle Y coordinates at A4+0x9C..+0x17C. */
static void sGl_03CDB8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[4] + 0x9Cu;                  /* 0x03CDB8 lea.l $9c(a4), a0 */
    uint32_t delta = rd32(m, r->a[5] - 0x294Cu);    /* 0x03CDBE move.l -$294c(a5), d0 */

    for (unsigned i = 0; i < 8u; ++i) {             /* 0x03CDBC..0x03CDC8 moveq #7,d1 ; dbra */
        wr32(m, a0, rd32(m, a0) + delta);           /* 0x03CDC2 add.l d0, (a0) */
        a0 += 0x20u;                                /* 0x03CDC4 lea.l $20(a0), a0 */
    }
    r->d[0] = delta;
    r->d[1] = set_word(r->d[1], 0xFFFFu);
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x03CDCC rts */
}

int Gl_09E230(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    push_long(m, r, 0x0009E236u);                   /* 0x09E230 jsr $3cdb8.l */
    sGl_03CDB8(m, r);
    r->d[0] = rd32(m, a4 + 0x10u);                  /* 0x09E236 move.l $10(a4), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x46u)); /* 0x09E23A move.w $46(a4), d1 */
    wr32(m, a4 + 4u, 0x0009E1ECu);                  /* 0x09E23E move.l #$9e1ec, $4(a4) */
    return Gl_03D044(m, r);                         /* 0x09E246 jmp $3d044.l */
}
