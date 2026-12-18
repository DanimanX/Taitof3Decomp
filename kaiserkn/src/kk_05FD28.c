/* ROM 0x05FD28: fill 160 words at 0x62B080 + (D0 & 3) * 0x200 + (int16_t)A5[-0x7EF8] with 0x7000, preserving D0/A0-A1. */
#include "kk_auto.h"

int Kk_05FD28(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t d0w = (uint16_t)(r->d[0] & 0x0003u);                  /* 0x05FD2C andi.w #$3,d0 */
    int32_t off = (int32_t)(int16_t)d0w * 0x0200;                  /* 0x05FD30 muls.w #$200,d0 */
    uint32_t a0 = 0x0062B080u;                                     /* 0x05FD34 movea.l #$62b080,a0 */
    uint16_t d1w;

    r->a[7] = sp - 12u;                                            /* 0x05FD28 movem.l d0/a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    wr32(m, r->a[7] + 8u, r->a[1]);

    a0 += (uint32_t)(int32_t)(int16_t)off;                         /* 0x05FD3A adda.w d0,a0 */
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x7EF8u);  /* 0x05FD3C adda.w -$7ef8(a5),a0 */
    d1w = 0x009Fu;                                                 /* 0x05FD40 move.w #$9f,d1 */
    do {
        wr16(m, a0, 0x7000u);                                      /* 0x05FD44 move.w #$7000,(a0)+ */
        a0 += 2u;
        d1w = (uint16_t)(d1w - 1u);                                /* 0x05FD48 dbra d1,$5fd44 */
    } while (d1w != 0xFFFFu);
    r->d[1] = set_word(r->d[1], d1w);

    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x05FD4C movem.l (a7)+,d0/a0-a1 */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;                                             /* 0x05FD50 rts */
    return 0;
}
