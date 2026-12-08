/* ROM 0x029FF2: staging spawn like 0x029F3A but with handler 0x3247C.
 * D0 is made relative to A5-0x2968 and D0/D1 are divided by D2 (signed
 * 16-bit); appends a 0x14-byte record (0, D4, D3, quotD0, quotD1, D5, A0,
 * 0x3247C); on full/overflow D0=0x7FF, D1=0x7FF, D2=0xFFFF. */
#include "gl_auto.h"

/* DIVS.W Dn: 32-bit dividend / signed 16-bit divisor -> high word remainder,
 * low word quotient; on overflow or divide-by-zero Dn is unchanged. */
static uint32_t divs_w(uint32_t d, uint16_t divisor)
{
    int32_t dividend = (int32_t)d;
    int16_t div = (int16_t)divisor;
    int32_t q, rem;

    if (div == 0)
        return d;
    if (dividend == (int32_t)0x80000000u && div == -1)
        return d;
    q = dividend / div;
    if (q < -32768 || q > 32767)
        return d;
    rem = dividend % div;
    return ((uint32_t)(uint16_t)rem << 16) | (uint16_t)q;
}

int Gl_029FF2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t d3 = r->d[3], d4 = r->d[4], d5 = r->d[5];
    uint32_t d6 = r->d[6];
    uint32_t a0 = r->a[0], a1;

    d6 = (d6 & 0xFFFF0000u) | rd16(m, a5 - 0x291Au);    /* 0x029FF2 move.w -$291a(a5),d6 */
    if ((int16_t)(uint16_t)d6 >= 0x7F)                  /* 0x029FF6 cmpi.w #$7f,d6 ; 0x029FFA bge.w */
        goto full;
    d2 = (uint32_t)((int32_t)d2 >> 8);                  /* 0x029FFE asr.l #8,d2 */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 + 0x0100u); /* 0x02A000 addi.w #$100 */
    if ((d2 & 0x8000u) != 0u)                           /* 0x02A004 bmi.b */
        goto full;
    if ((uint16_t)d2 == 0u)                             /* 0x02A006 beq.b */
        goto full;

    d0 = d0 - rd32(m, a5 - 0x2968u);                    /* 0x02A008 sub.l -$2968(a5),d0 */
    d0 = divs_w(d0, (uint16_t)d2);                      /* 0x02A00C divs.w d2,d0 */
    d1 = divs_w(d1, (uint16_t)d2);                      /* 0x02A00E divs.w d2,d1 */

    d6 = (d6 & 0xFFFF0000u) | (uint16_t)(d6 + 1u);      /* 0x02A010 addq.w #1,d6 */
    wr16(m, a5 - 0x291Au, (uint16_t)d6);                /* 0x02A012 move.w d6,-$291a(a5) */
    a1 = rd32(m, a5 - 0x2918u);                         /* 0x02A016 movea.l -$2918(a5),a1 */
    wr16(m, a1, (uint16_t)d6);                          /* 0x02A01A move.w d6,(a1)+ */
    wr16(m, a1 + 2u, (uint16_t)d2);                     /* 0x02A01C move.w d2,(a1)+ */
    wr32(m, a5 - 0x2918u, a1 + 4u);                     /* 0x02A01E move.l a1,-$2918(a5) */

    a1 = rd32(m, a5 - 0x2914u);                         /* 0x02A022 movea.l -$2914(a5),a1 */
    wr16(m, a1, 0u);                                    /* 0x02A026 clr.w (a1)+ */
    wr16(m, a1 + 2u, (uint16_t)d4);                     /* 0x02A028 move.w d4,(a1)+ */
    wr16(m, a1 + 4u, (uint16_t)d3);                     /* 0x02A02A move.w d3,(a1)+ */
    wr16(m, a1 + 6u, (uint16_t)d0);                     /* 0x02A02C move.w d0,(a1)+ */
    wr16(m, a1 + 8u, (uint16_t)d1);                     /* 0x02A02E move.w d1,(a1)+ */
    wr16(m, a1 + 10u, (uint16_t)d5);                    /* 0x02A030 move.w d5,(a1)+ */
    wr32(m, a1 + 12u, a0);                              /* 0x02A032 move.l a0,(a1)+ */
    wr32(m, a1 + 16u, 0x0003247Cu);                     /* 0x02A034 move.l #$3247c,(a1)+ */
    wr32(m, a5 - 0x2914u, a1 + 20u);                    /* 0x02A03A move.l a1,-$2914(a5) */
    r->a[1] = a1 + 20u;
    goto out;

full:
    d0 = (d0 & 0xFFFF0000u) | 0x07FFu;                  /* 0x02A040 move.w #$7ff,d0 */
    d1 = (d1 & 0xFFFF0000u) | 0x07FFu;                  /* 0x02A044 move.w #$7ff,d1 */
    d2 = (d2 & 0xFFFF0000u) | 0xFFFFu;                  /* 0x02A048 move.w #$ffff,d2 */
out:
    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
    r->d[4] = d4; r->d[5] = d5; r->d[6] = d6;
    r->a[7] += 4u;                                      /* 0x02A03E/0x02A04C rts */
    return 0;
}
