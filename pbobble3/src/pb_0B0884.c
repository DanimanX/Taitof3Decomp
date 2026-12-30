/* ROM 0x0B0884: count occupied rows in bubble grid A4 by scanning backwards from cell 0x41F788. */
#include "pb_auto.h"

int Pb_0B0884(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[4];                          /* 0x0B0884 movea.l a4, a1 */
    uint16_t d0w = (uint16_t)(rd16(m, 0x0041F788u) << 4); /* 0x0B0886..0x0B088C */
    uint32_t d1 = 0u;
    uint16_t d1w;

    a1 += (uint32_t)(int32_t)(int16_t)d0w;          /* 0x0B088E adda.w d0, a1 */
    d0w = 0x000Eu;                                  /* 0x0B0890 move.w #$e, d0 */

    for (;;) {
        d1 = rd8(m, 0x0041F828u);                   /* 0x0B0894..0x0B0896 moveq #0,d1 ; move.b $41f828.l,d1 */
        d1w = (uint16_t)((uint16_t)d1 - 1u);        /* 0x0B089C subi.w #1, d1 */
        d1 = set_word(d1, d1w);
        for (;;) {
            uint8_t cell = rd8(m, a1 + 2u);         /* 0x0B08A0..0x0B08AE */
            if (cell != 0x00u && cell != 0xFFu) {
                goto done;
            }
            a1 -= 0x10u;                            /* 0x0B08B0 suba.l #$10, a1 */
            d1w = (uint16_t)(d1w - 1u);             /* 0x0B08B6 dbra d1, $b08a0 */
            d1 = set_word(d1, d1w);
            if (d1w == 0xFFFFu) {
                break;
            }
        }
        d0w = (uint16_t)(d0w - 1u);                 /* 0x0B08BA dbra d0, $b0894 */
        if (d0w == 0xFFFFu) {
            break;
        }
    }

done:
    d0w = (uint16_t)(d0w + 1u);                     /* 0x0B08BE addi.w #1, d0 */
    r->a[1] = a1;
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = d1;
    r->a[7] += 4u;                                  /* 0x0B08C2 rts */
    return 0;
}
