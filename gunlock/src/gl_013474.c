/* ROM 0x013474: reset the four video-control words at A5-0x7F2C/0x7F2A/0x7F24/
 * 0x7F22 (0x4000D4, 0x4000D6, 0x4000DC, 0x4000DE): mask the scroll/priority
 * bits, force the 0x55 and 0x4000 flags and clear the A5-0x7F2A word. */
#include "gl_auto.h"

int Gl_013474(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t w;

    w = (uint16_t)(rd16(m, a5 - 0x7F2Cu) & 0xFD00u);   /* 0x013474 andi.w #$fd00,-$7f2c(a5) */
    wr16(m, a5 - 0x7F2Cu, w);
    w = (uint16_t)(w | 0x0055u);                        /* 0x01347A ori.w #$55,-$7f2c(a5) */
    wr16(m, a5 - 0x7F2Cu, w);

    w = (uint16_t)(rd16(m, a5 - 0x7F22u) & 0x0FFFu);    /* 0x013480 andi.w #$fff,-$7f22(a5) */
    wr16(m, a5 - 0x7F22u, w);

    w = (uint16_t)(rd16(m, a5 - 0x7F24u) & 0x3FFFu);    /* 0x013486 andi.w #$3fff,-$7f24(a5) */
    wr16(m, a5 - 0x7F24u, w);
    w = (uint16_t)(w | 0x4000u);                        /* 0x01348C ori.w #$4000,-$7f24(a5) */
    wr16(m, a5 - 0x7F24u, w);

    wr16(m, a5 - 0x7F2Au, 0u);                          /* 0x013492 move.w #$0,-$7f2a(a5) */

    r->a[7] += 4u;                                      /* 0x013498 rts */
    return 0;
}
