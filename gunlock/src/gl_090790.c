/* ROM 0x090790: spawn child object (type 0x6F) via Gl_03A4A4 at A4+8/+C/(+10 - 0x100) with D4=0x70000 and link A4<->A1. */
#include "gl_auto.h"

int Gl_090790(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = rd32(m, a4 + 0x08u);              /* 0x090790 movem.l $8(a4), d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u) - 0x0100u;    /* 0x090796 subi.l #$100, d2 */
    r->d[3] = set_word(r->d[3], 0x006Fu);       /* 0x09079C move.w #$6f, d3 */
    r->d[4] = 0x00070000u;                      /* 0x0907A0..0x0907A2 moveq #7, d4; swap d4 */

    push_long(m, r, 0x000907AAu);               /* 0x0907A4 jsr $3a4a4.l */
    Gl_03A4A4(m, r);

    if (r->a[1] != 0u) {                        /* 0x0907AA beq.w $907b6 */
        wr32(m, r->a[1] + 0x60u, a4);           /* 0x0907AE move.l a4, $60(a1) */
        wr32(m, a4 + 0x15Cu, r->a[1]);          /* 0x0907B2 move.l a1, $15c(a4) */
    }
    r->a[7] += 4u;                              /* 0x0907B6 rts */
    return 0;
}
