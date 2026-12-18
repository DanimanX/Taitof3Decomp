/* ROM 0x05FD52: fill 160 words at 0x62B680 + (int16_t)A5[-0x7EF8] with 0x7008, preserving D0/A0-A1. */
#include "kk_auto.h"

int Kk_05FD52(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = 0x0062B680u;                                     /* 0x05FD56 movea.l #$62b680,a0 */
    uint16_t d0w;

    r->a[7] = sp - 12u;                                            /* 0x05FD52 movem.l d0/a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    wr32(m, r->a[7] + 8u, r->a[1]);

    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x7EF8u);  /* 0x05FD5C adda.w -$7ef8(a5),a0 */
    d0w = 0x009Fu;                                                 /* 0x05FD60 move.w #$9f,d0 */
    do {
        wr16(m, a0, 0x7008u);                                      /* 0x05FD64 move.w #$7008,(a0)+ */
        a0 += 2u;
        d0w = (uint16_t)(d0w - 1u);                                /* 0x05FD68 dbra d0,$5fd64 */
    } while (d0w != 0xFFFFu);

    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x05FD6C movem.l (a7)+,d0/a0-a1 */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;                                             /* 0x05FD70 rts */
    return 0;
}
