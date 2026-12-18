/* ROM 0x02218A: clear 0x36 words (0x6C bytes) starting at A2. */
#include "kk_auto.h"

int Kk_02218A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d0w = 0x0035u;                                        /* 0x02218A move.w #$35,d0 */

    do {
        wr16(m, a2, 0u);                                           /* 0x02218E clr.w (a2)+ */
        a2 += 2u;
    } while (--d0w != 0xFFFFu);                                    /* 0x022190 dbra d0,$2218e */

    r->d[0] = set_word(r->d[0], d0w);
    r->a[2] = a2;
    r->a[7] += 4u;                                                 /* 0x022194 rts */
    return 0;
}
