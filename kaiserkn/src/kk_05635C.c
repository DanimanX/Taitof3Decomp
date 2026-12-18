/* ROM 0x05635C: mask off high byte of 0xD8 words starting at 0x626010 + (int16_t)A5[-0x7EF8]. */
#include "kk_auto.h"

int Kk_05635C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x00626000u;                                     /* 0x05635C movea.l #$626000,a0 */
    uint32_t a1;

    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u);       /* 0x056362 adda.w -$7ef8(a5),a0 */
    a0 += 0x10u;                                                   /* 0x056366 adda.w #$10,a0 */
    a1 = a0 + 0x1B0u;                                              /* 0x05636A..0x05636C movea.l a0,a1 ; adda.w #$1b0,a1 */

    do {
        wr16(m, a0, (uint16_t)(rd16(m, a0) & 0x00FFu));            /* 0x056370 andi.w #$ff,(a0)+ */
        a0 += 2u;
    } while (a0 != a1);                                            /* 0x056374..0x056376 cmpa.l a1,a0 ; bne.w $56370 */

    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                                 /* 0x05637A rts */
    return 0;
}
