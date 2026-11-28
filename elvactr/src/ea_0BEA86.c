/* ROM 0x0BEA86: reset the object/animation state block at A4 (mode timers,
 * script pointer, frame counters, collision bounds) to its idle values and set
 * D0 = -1. Only D0 changes. */
#include "ea_auto.h"

int Ea_0BEA86(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;

    wr16(m, a4 + 0x06Eu, 0u);                       /* 0x0BEA86 clr.w $6e(a4) */
    wr16(m, a4 + 0x07Cu, 0u);                       /* 0x0BEA8A clr.w $7c(a4) */
    wr16(m, a4 + 0x084u, 0u);                       /* 0x0BEA8E clr.w $84(a4) */
    wr16(m, a4 + 0x082u, 0xFFFFu);                  /* 0x0BEA92 move.w #$ffff,$82(a4) */
    wr16(m, a4 + 0x096u, 0xFFFFu);                  /* 0x0BEA98 move.w #$ffff,$96(a4) */
    wr16(m, a4 + 0x098u, 0x0002u);                  /* 0x0BEA9E move.w #$2,$98(a4) */
    wr32(m, a4 + 0x09Cu, 0u);                       /* 0x0BEAA4 clr.l $9c(a4) */
    wr32(m, a4 + 0x0AAu, 0u);                       /* 0x0BEAA8 clr.l $aa(a4) */
    wr16(m, a4 + 0x086u, 0x0001u);                  /* 0x0BEAAC move.w #$1,$86(a4) */
    wr32(m, a4 + 0x0AEu, 0u);                       /* 0x0BEAB2 clr.l $ae(a4) */
    wr16(m, a4 + 0x830u, 0u);                       /* 0x0BEAB6 clr.w $830(a4) */
    wr16(m, a4 + 0x06Cu, 0u);                       /* 0x0BEABA clr.w $6c(a4) */
    wr16(m, a4 + 0x84Au, 0u);                       /* 0x0BEABE clr.w $84a(a4) */
    wr16(m, a4 + 0x826u, 0u);                       /* 0x0BEAC2 clr.w $826(a4) */
    wr16(m, a4 + 0x828u, 0u);                       /* 0x0BEAC6 clr.w $828(a4) */
    wr32(m, a4 + 0x05Au, 0u);                       /* 0x0BEACA clr.l $5a(a4) */
    wr32(m, a4 + 0x042u, 0u);                       /* 0x0BEACE clr.l $42(a4) */
    wr16(m, a4 + 0x046u, 0u);                       /* 0x0BEAD2 clr.w $46(a4) */
    wr32(m, a4 + 0x03Eu, 0u);                       /* 0x0BEAD6 clr.l $3e(a4) */
    wr16(m, a4 + 0x832u, 0xFFFFu);                  /* 0x0BEADA move.w #$ffff,$832(a4) */
    wr16(m, a4 + 0x0CEu, 0x8000u);                  /* 0x0BEAE0 move.w #$8000,$ce(a4) */
    wr16(m, a4 + 0x0D0u, 0x7FFFu);                  /* 0x0BEAE6 move.w #$7fff,$d0(a4) */
    wr16(m, a4 + 0x82Au, 0x00B4u);                  /* 0x0BEAEC move.w #$b4,$82a(a4) */
    wr32(m, a4 + 0x062u, 0u);                       /* 0x0BEAF2 clr.l $62(a4) */
    d0 = 0xFFFFFFFFu;                               /* 0x0BEAF6 moveq #$ff,d0 */
    wr32(m, a4 + 0x84Cu, d0);                       /* 0x0BEAF8 move.l d0,$84c(a4) */
    wr16(m, a4 + 0x850u, (uint16_t)d0);             /* 0x0BEAFC move.w d0,$850(a4) */
    wr16(m, a4 + 0x852u, (uint16_t)d0);             /* 0x0BEB00 move.w d0,$852(a4) */
    wr16(m, a4 + 0x854u, (uint16_t)d0);             /* 0x0BEB04 move.w d0,$854(a4) */
    wr16(m, a4 + 0x856u, (uint16_t)d0);             /* 0x0BEB08 move.w d0,$856(a4) */

    r->d[0] = d0;
    r->a[7] = r->a[7] + 4u;                         /* 0x0BEB0C rts */
    return 0;
}
