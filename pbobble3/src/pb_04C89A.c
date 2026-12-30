/* ROM 0x04C89A: if pending value at A5+0x2E6A is non-negative, emit it via Pb_003E92 and reset A5+0x2E6A to 0xFFFF. */
#include "pb_auto.h"

int Pb_04C89A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t d0w;

    r->a[7] = sp - 4u;                              /* 0x04C89A movem.l d0,-(a7) */
    wr32(m, r->a[7], r->d[0]);

    d0w = rd16(m, a5 + 0x2E6Au);                    /* 0x04C89E move.w $2e6a(a5),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    if ((int16_t)d0w >= 0) {                        /* 0x04C8A2 bmi.b $4c8b6 */
        push_word(m, r, d0w);                       /* 0x04C8A4 move.w d0,-(a7) */
        push_long(m, r, 0x0004C8ACu);               /* 0x04C8A6 jsr $3e92.l */
        if (Pb_003E92(m, r) < 0) {
            return -1;
        }
        r->a[7] += 2u;                              /* 0x04C8AC lea.l $2(a7),a7 */
        wr16(m, a5 + 0x2E6Au, 0xFFFFu);             /* 0x04C8B0 move.w #$ffff,$2e6a(a5) */
    }

    r->d[0] = rd32(m, r->a[7]);                     /* 0x04C8B6 movem.l (a7)+,d0 */
    r->a[7] = sp + 4u;                              /* 0x04C8BA rts */
    return 0;
}
