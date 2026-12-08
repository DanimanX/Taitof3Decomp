/* ROM 0x0298BA: append one entry to the two A5-0x2918/A5-0x2914 staging
 * buffers: bump the count at A5-0x291A, store count/D2 in the first buffer,
 * then a 0x14-byte record (0, sprite class from the ROM 0x2EE74 table via
 * D2, D3, D0, D1, D5, A0, handler 0x3247C) in the second. On overflow/full
 * return D0=0x7FF, D1=0x7FF, D2=0xFFFF. */
#include "gl_auto.h"

int Gl_0298BA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t d3 = r->d[3], d4 = r->d[4], d5 = r->d[5];
    uint32_t d6 = r->d[6];
    uint32_t a0 = r->a[0], a1 = r->a[1], a1out = r->a[1];

    d6 = (d6 & 0xFFFF0000u) | rd16(m, a5 - 0x291Au);    /* 0x0298BA move.w -$291a(a5),d6 */
    if ((int16_t)(uint16_t)d6 >= 0x7F)                  /* 0x0298BE cmpi.w #$7f,d6 ; 0x0298C2 bge */
        goto full;
    d2 = (uint32_t)((int32_t)d2 >> 8);                  /* 0x0298C4 asr.l #8,d2 */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 + 0x0100u); /* 0x0298C6 addi.w #$100 */
    if ((d2 & 0x8000u) != 0u)                           /* 0x0298CA bmi.b $29904 */
        goto full;
    if ((uint16_t)d2 == 0u)                             /* 0x0298CC beq.b $29904 */
        goto full;

    d6 = (d6 & 0xFFFF0000u) | (uint16_t)(d6 + 1u);      /* 0x0298CE addq.w #1,d6 */
    wr16(m, a5 - 0x291Au, (uint16_t)d6);                /* 0x0298D0 move.w d6,-$291a(a5) */
    a1 = rd32(m, a5 - 0x2918u);                         /* 0x0298D4 movea.l -$2918(a5),a1 */
    wr16(m, a1, (uint16_t)d6);                          /* 0x0298D8 move.w d6,(a1)+ */
    wr16(m, a1 + 2u, (uint16_t)d2);                     /* 0x0298DA move.w d2,(a1)+ */
    wr32(m, a5 - 0x2918u, a1 + 4u);                     /* 0x0298DC move.l a1,-$2918(a5) */

    a1 = rd32(m, a5 - 0x2914u);                         /* 0x0298E0 movea.l -$2914(a5),a1 */
    wr16(m, a1, 0u);                                    /* 0x0298E4 clr.w (a1)+ */
    d4 = (d4 & 0xFFFFFF00u) |
         (uint8_t)rd8(m, 0x0002EE74u + (uint32_t)(int32_t)(int16_t)(uint16_t)d2); /* 0x0298E6 */
    wr16(m, a1 + 2u, (uint16_t)d4);                     /* 0x0298EC move.w d4,(a1)+ */
    wr16(m, a1 + 4u, (uint16_t)d3);                     /* 0x0298EE move.w d3,(a1)+ */
    wr16(m, a1 + 6u, (uint16_t)d0);                     /* 0x0298F0 move.w d0,(a1)+ */
    wr16(m, a1 + 8u, (uint16_t)d1);                     /* 0x0298F2 move.w d1,(a1)+ */
    wr16(m, a1 + 10u, (uint16_t)d5);                    /* 0x0298F4 move.w d5,(a1)+ */
    wr32(m, a1 + 12u, a0);                              /* 0x0298F6 move.l a0,(a1)+ */
    wr32(m, a1 + 16u, 0x0003247Cu);                     /* 0x0298F8 move.l #$3247c,(a1)+ */
    wr32(m, a5 - 0x2914u, a1 + 20u);                    /* 0x0298FE move.l a1,-$2914(a5) */
    a1out = a1 + 20u;
    goto out;

full:
    d0 = (d0 & 0xFFFF0000u) | 0x07FFu;                  /* 0x029904 move.w #$7ff,d0 */
    d1 = (d1 & 0xFFFF0000u) | 0x07FFu;                  /* 0x029908 move.w #$7ff,d1 */
    d2 = (d2 & 0xFFFF0000u) | 0xFFFFu;                  /* 0x02990C move.w #$ffff,d2 */
out:
    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
    r->d[4] = d4; r->d[5] = d5; r->d[6] = d6;
    r->a[0] = a0; r->a[1] = a1out;
    r->a[7] += 4u;                                      /* 0x029902/0x029910 rts */
    return 0;
}
