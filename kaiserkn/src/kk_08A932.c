/* ROM 0x08A932: clear bit 9 (mask 0xFDFF) across 0xD8 words at 0x626010 + (int16_t)rd16(A5 - 0x7EF8). */
#include "kk_auto.h"

int Kk_08A932(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = 0xFDFFu;                                        /* 0x08A932 move.w #$fdff,d0 */
    uint32_t a0 = 0x00626010u;                                     /* 0x08A936 lea.l $626010.l,a0 */
    uint16_t d1w = 0x00D7u;                                        /* 0x08A940 move.w #$d7,d1 */

    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u);       /* 0x08A93C adda.w -$7ef8(a5),a0 */

    do {
        wr16(m, a0, rd16(m, a0) & d0w);                            /* 0x08A944 and.w d0,(a0)+ */
        a0 += 2u;
    } while (--d1w != 0xFFFFu);                                    /* 0x08A946 dbra d1,$8a944 */

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->a[0] = a0;
    r->a[7] += 4u;                                                 /* 0x08A94A rts */
    return 0;
}
