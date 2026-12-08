/* ROM 0x029A0E: append one entry to the A5-0x2918/A5-0x2914 staging
 * buffers: bump the count at A5-0x291A, store count/D2 in the first buffer,
 * then a 0x14-byte record (0, D4, D3, D0, D1, D5, A0, handler 0x3247C) in the
 * second. On overflow/full return D0=0x7FF, D1=0x7FF, D2=0xFFFF. */
#include "gl_auto.h"

int Gl_029A0E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t d3 = r->d[3], d4 = r->d[4], d5 = r->d[5];
    uint32_t d6 = r->d[6];
    uint32_t a0 = r->a[0], a1 = r->a[1], a1out = r->a[1];

    d6 = (d6 & 0xFFFF0000u) | rd16(m, a5 - 0x291Au);    /* 0x029A0E move.w -$291a(a5),d6 */
    if ((int16_t)(uint16_t)d6 >= 0x7F)                  /* 0x029A12 cmpi.w #$7f,d6 ; 0x029A16 bge */
        goto full;
    d2 = (uint32_t)((int32_t)d2 >> 8);                  /* 0x029A18 asr.l #8,d2 */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 + 0x0100u); /* 0x029A1A addi.w #$100 */
    if ((d2 & 0x8000u) != 0u)                           /* 0x029A1E bmi.b $29a52 */
        goto full;
    if ((uint16_t)d2 == 0u)                             /* 0x029A20 beq.b $29a52 */
        goto full;

    d6 = (d6 & 0xFFFF0000u) | (uint16_t)(d6 + 1u);      /* 0x029A22 addq.w #1,d6 */
    wr16(m, a5 - 0x291Au, (uint16_t)d6);                /* 0x029A24 move.w d6,-$291a(a5) */
    a1 = rd32(m, a5 - 0x2918u);                         /* 0x029A28 movea.l -$2918(a5),a1 */
    wr16(m, a1, (uint16_t)d6);                          /* 0x029A2C move.w d6,(a1)+ */
    wr16(m, a1 + 2u, (uint16_t)d2);                     /* 0x029A2E move.w d2,(a1)+ */
    wr32(m, a5 - 0x2918u, a1 + 4u);                     /* 0x029A30 move.l a1,-$2918(a5) */

    a1 = rd32(m, a5 - 0x2914u);                         /* 0x029A34 movea.l -$2914(a5),a1 */
    wr16(m, a1, 0u);                                    /* 0x029A38 clr.w (a1)+ */
    wr16(m, a1 + 2u, (uint16_t)d4);                     /* 0x029A3A move.w d4,(a1)+ */
    wr16(m, a1 + 4u, (uint16_t)d3);                     /* 0x029A3C move.w d3,(a1)+ */
    wr16(m, a1 + 6u, (uint16_t)d0);                     /* 0x029A3E move.w d0,(a1)+ */
    wr16(m, a1 + 8u, (uint16_t)d1);                     /* 0x029A40 move.w d1,(a1)+ */
    wr16(m, a1 + 10u, (uint16_t)d5);                    /* 0x029A42 move.w d5,(a1)+ */
    wr32(m, a1 + 12u, a0);                              /* 0x029A44 move.l a0,(a1)+ */
    wr32(m, a1 + 16u, 0x0003247Cu);                     /* 0x029A46 move.l #$3247c,(a1)+ */
    wr32(m, a5 - 0x2914u, a1 + 20u);                    /* 0x029A4C move.l a1,-$2914(a5) */
    a1out = a1 + 20u;
    goto out;

full:
    d0 = (d0 & 0xFFFF0000u) | 0x07FFu;                  /* 0x029A52 move.w #$7ff,d0 */
    d1 = (d1 & 0xFFFF0000u) | 0x07FFu;                  /* 0x029A56 move.w #$7ff,d1 */
    d2 = (d2 & 0xFFFF0000u) | 0xFFFFu;                  /* 0x029A5A move.w #$ffff,d2 */
out:
    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
    r->d[4] = d4; r->d[5] = d5; r->d[6] = d6;
    r->a[0] = a0; r->a[1] = a1out;
    r->a[7] += 4u;                                      /* 0x029A50/0x029A5E rts */
    return 0;
}
