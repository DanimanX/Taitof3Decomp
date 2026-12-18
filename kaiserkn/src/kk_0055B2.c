/* ROM 0x0055B2: fill 0x626200 line-RAM bank (A5-0x7EF8) with 8 words of 0x00F0 followed by 0xD8 words of 0x0000. */
#include "kk_auto.h"

int Kk_0055B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x00626200u + (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x7EF8u); /* 0x0055B2..0x0055B8 */
    uint16_t d0w = 7u;                                             /* 0x0055BC move.w #$7,d0 */

    do {
        wr16(m, a0, 0x00F0u);                                      /* 0x0055C0 move.w #$f0,(a0)+ */
        a0 += 2u;
    } while (d0w-- != 0u);                                         /* 0x0055C4 dbra d0,$55c0 */

    d0w = 0x00D7u;                                                 /* 0x0055C8 move.w #$d7,d0 */
    do {
        wr16(m, a0, 0x0000u);                                      /* 0x0055CC clr.w (a0)+ */
        a0 += 2u;
    } while (d0w-- != 0u);                                         /* 0x0055CE dbra d0,$55cc */

    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], 0xFFFFu);
    r->a[7] += 4u;                                                 /* 0x0055D2 rts */
    return 0;
}
