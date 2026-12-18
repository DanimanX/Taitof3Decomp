/* ROM 0x047EF2: compute scaled stage/camera coordinates from A5+0x615E/0x6162/0x6168 and A4+0x16/0x18/0x1A, storing into *(A4+0x0E) and *(A4+0x12). */
#include "kk_auto.h"

int Kk_047EF2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0, d1;
    uint16_t w;

    d0 = rd32(m, a5 + 0x615Eu);                                    /* 0x047EF2 move.l $615e(a5),d0 */
    d0 <<= 3;                                                      /* 0x047EF6 asl.l #$3,d0 */
    d0 = (d0 << 16) | (d0 >> 16);                                  /* 0x047EF8 swap d0 */
    d0 = (d0 & 0xFFFFu) * (uint32_t)rd16(m, a4 + 0x16u);           /* 0x047EFA mulu.w $16(a4),d0 */
    d0 += d0;                                                      /* 0x047EFE add.l d0,d0 */
    d0 = (d0 << 16) | (d0 >> 16);                                  /* 0x047F00 swap d0 */
    w = (uint16_t)((d0 & 0xFFFFu) + rd16(m, a4 + 0x1Au));          /* 0x047F02 add.w $1a(a4),d0 */
    d0 = (d0 & 0xFFFF0000u) | w;
    d0 = (d0 << 16) | (d0 >> 16);                                  /* 0x047F06 swap d0 */
    wr32(m, rd32(m, a4 + 0x0Eu), d0);                              /* 0x047F08 move.l d0,([$e,a4]) */
    d0 = (d0 << 16) | (d0 >> 16);                                  /* 0x047F0E swap d0 */
    r->d[0] = d0;

    d1 = rd32(m, a5 + 0x6162u);                                    /* 0x047F10 move.l $6162(a5),d1 */
    d1 <<= 4;                                                      /* 0x047F14 asl.l #$4,d1 */
    d1 = (d1 << 16) | (d1 >> 16);                                  /* 0x047F16 swap d1 */
    d1 = (uint32_t)((int32_t)(int16_t)(d1 & 0xFFFFu) *             /* 0x047F18 muls.w $18(a4),d1 */
                    (int32_t)(int16_t)rd16(m, a4 + 0x18u));
    d1 = (d1 << 16) | (d1 >> 16);                                  /* 0x047F1C swap d1 */
    w = (uint16_t)((d1 & 0xFFFFu) + rd16(m, a5 + 0x6168u));        /* 0x047F1E add.w $6168(a5),d1 */
    d1 = (d1 & 0xFFFF0000u) | w;
    r->d[1] = d1;
    wr16(m, rd32(m, a4 + 0x12u), w);                               /* 0x047F22 move.w d1,([$12,a4]) */

    r->a[7] += 4u;                                                 /* 0x047F28 rts */
    return 0;
}
