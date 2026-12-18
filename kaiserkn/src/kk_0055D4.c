/* ROM 0x0055D4: fill 0x626200 line-RAM bank (A5-0x7EF8) with 8 words of 0x0FFF followed by 0xD8 words of 0xFFFF. */
#include "kk_auto.h"

int Kk_0055D4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x00626200u + (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x7EF8u); /* 0x0055D4..0x0055DA */
    uint16_t d0w = 7u;                                             /* 0x0055DE moveq #$7,d0 */

    do {
        wr16(m, a0, 0x0FFFu);                                      /* 0x0055E0 move.w #$fff,(a0)+ */
        a0 += 2u;
    } while (d0w-- != 0u);                                         /* 0x0055E4 dbra d0,$55e0 */

    d0w = 0x00D7u;                                                 /* 0x0055E8 move.w #$d7,d0 */
    do {
        wr16(m, a0, 0xFFFFu);                                      /* 0x0055EC move.w #$ffff,(a0)+ */
        a0 += 2u;
    } while (d0w-- != 0u);                                         /* 0x0055F0 dbra d0,$55ec */

    r->a[0] = a0;
    r->d[0] = 0x0000FFFFu;
    r->a[7] += 4u;                                                 /* 0x0055F4 rts */
    return 0;
}
