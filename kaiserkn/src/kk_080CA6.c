/* ROM 0x080CA6: compute (swap(D7) - D7).w into D0 and A5+0x6DDC, and save A2 and *(A2-0xC) to A5+0x6DDE/A5+0x6DE2. */
#include "kk_auto.h"

int Kk_080CA6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t d7 = r->d[7];
    uint32_t d0 = (d7 >> 16) | (d7 << 16);                         /* 0x080CA6..0x080CA8 move.l d7, d0 ; swap d0 */
    uint16_t diff = (uint16_t)((uint16_t)d0 - (uint16_t)d7);       /* 0x080CAA sub.w d7, d0 */

    d0 = set_word(d0, diff);
    r->d[0] = d0;
    wr16(m, a5 + 0x6DDCu, diff);                                   /* 0x080CAC move.w d0, $6ddc(a5) */
    wr32(m, a5 + 0x6DDEu, a2);                                     /* 0x080CB0 move.l a2, $6dde(a5) */
    wr32(m, a5 + 0x6DE2u, rd32(m, a2 - 0x0Cu));                    /* 0x080CB4 move.l -$c(a2), $6de2(a5) */
    r->a[7] += 4u;                                                 /* 0x080CBA rts */
    return 0;
}
