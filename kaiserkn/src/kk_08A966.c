/* ROM 0x08A966: fill 0xD8 words with 0xB00F starting at 0x627210 + (int16_t)rd16(A5 - 0x7EF8). */
#include "kk_auto.h"

int Kk_08A966(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = 0xB00Fu;                                        /* 0x08A966 move.w #$b00f,d0 */
    uint32_t a0 = 0x00627210u;                                     /* 0x08A96A bra.b $8a950 ; 0x08A950 lea.l $627210.l,a0 */
    uint16_t d1w = 0x00D7u;                                        /* 0x08A95A move.w #$d7,d1 */

    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u);       /* 0x08A956 adda.w -$7ef8(a5),a0 */

    do {
        wr16(m, a0, d0w);                                          /* 0x08A95E move.w d0,(a0)+ */
        a0 += 2u;
    } while (--d1w != 0xFFFFu);                                    /* 0x08A960 dbra d1,$8a95e */

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->a[0] = a0;
    r->a[7] += 4u;                                                 /* 0x08A964 rts */
    return 0;
}
