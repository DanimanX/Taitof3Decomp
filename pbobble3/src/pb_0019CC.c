/* ROM 0x0019CC: unpack exception frame fields from *(A5-0x24B6) into A5-0x24C0..A5-0x24B8. */
#include "pb_auto.h"

int Pb_0019CC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = rd32(m, a5 - 0x24B6u);             /* 0x0019CC movea.l -$24b6(a5), a0 */
    uint16_t d0w;
    uint16_t d1w;

    wr16(m, a5 - 0x24C0u, rd16(m, a0));             /* 0x0019D0 move.w (a0), -$24c0(a5) */
    wr32(m, a5 - 0x24BEu, rd32(m, a0 + 2u));        /* 0x0019D4 move.l $2(a0), -$24be(a5) */
    d0w = rd16(m, a0 + 6u);                         /* 0x0019DA move.w $6(a0), d0 */
    d1w = (uint16_t)(d0w & 0x0FFFu);                /* 0x0019DE-0x0019E0 move.w d0, d1 ; andi.w #$fff, d1 */
    wr16(m, a5 - 0x24BAu, d1w);                     /* 0x0019E4 move.w d1, -$24ba(a5) */
    d0w = (uint16_t)((((uint16_t)(d0w << 4) | (uint16_t)(d0w >> 12))) & 0x000Fu); /* 0x0019E8-0x0019EA rol.w #$4, d0 ; andi.w #$f, d0 */
    wr16(m, a5 - 0x24B8u, d0w);                     /* 0x0019EE move.w d0, -$24b8(a5) */

    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->a[7] += 4u;                                  /* 0x0019F2 rts */
    return 0;
}
