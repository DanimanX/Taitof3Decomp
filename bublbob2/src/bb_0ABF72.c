/* ROM 0x0ABF72: item A4 enters state 0x47: advance ring index A5+0x6CEB & 0xF
 * and angle A5+0x6CEC += 0x60, pick tile from 0x0AC25C, compute velocity
 * (+0x28, +0x2C) via Bb_0BDD3E(speed=0x40, angle), and set display flags. */
#include "bb_auto.h"

int Bb_0ABF72(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint8_t idx, ang;

    idx = (uint8_t)((rd8(m, a5 + 0x6CEBu) + 1u) & 0x0Fu); /* 0x0ABF74..0x0ABF78 */
    wr8(m, a5 + 0x6CEBu, idx);
    ang = (uint8_t)(rd8(m, a5 + 0x6CECu) + 0x60u); /* 0x0ABF7E */
    wr8(m, a5 + 0x6CECu, ang);
    wr16(m, a4 + 4u, rd16(m, 0x000AC25Cu + (uint32_t)idx * 2u)); /* 0x0ABF84..0x0ABF88 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | ang;   /* 0x0ABF72 clr.w d0 ; 0x0ABF90 move.b */
    push_word(m, r, (uint16_t)ang);            /* 0x0ABF94 */
    push_word(m, r, 0x0040u);                  /* 0x0ABF96 */
    push_long(m, r, 0u);                       /* 0x0ABF9A */
    push_long(m, r, 0u);                       /* 0x0ABFA0 */
    push_long(m, r, 0x000ABFACu);              /* 0x0ABFA6 jsr 0xbdd3e */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    wr32(m, a4 + 0x2Cu, rd32(m, r->a[7] + 4u)); /* 0x0ABFAC */
    wr32(m, a4 + 0x28u, rd32(m, r->a[7]));      /* 0x0ABFB2 */
    r->a[7] += 12u;                            /* 0x0ABFB6 adda.w #$c,a7 */
    wr8(m, a4 + 3u, (uint8_t)(rd8(m, a4 + 3u) | 0x40u)); /* 0x0ABFBA */
    wr8(m, a4 + 0x24u, 0x47u);                 /* 0x0ABFC0 */
    wr8(m, a4 + 1u, (uint8_t)(rd8(m, a4 + 1u) | 0x80u)); /* 0x0ABFC6 */
    wr8(m, a4 + 2u, (uint8_t)(rd8(m, a4 + 2u) | 0x40u)); /* 0x0ABFCC */
    r->a[7] += 4u;                             /* 0x0ABFD2 rts */
    return 0;
}
