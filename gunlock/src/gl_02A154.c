/* ROM 0x02A154: staging spawn: appends a 0x14-byte record to the object spawn queue.
 * Loads the write pointer at A5+0x1894; if it is past 0x409D9A (full) sets D0/D1=0x7FF,
 * D2=0xFFFF. Otherwise bumps the count at A5+0x1898, makes D0/D1 relative to
 * A5-0x4704/A5-0x4702 and appends a 0x14-byte record (0, 0, D3, D0, D1, D5,
 * A0, handler 0x32652). */
#include "gl_auto.h"

int Gl_02A154(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t d3 = r->d[3], d5 = r->d[5];
    uint32_t a0 = r->a[0];
    uint32_t a1 = rd32(m, a5 + 0x1894u);                /* 0x02A154 movea.l $1894(a5),a1 */

    if (a1 >= 0x00409D9Au)                              /* 0x02A158 cmpa.l #$409d9a,a1 ; 0x02A15E bcc.b */
        goto full;

    wr16(m, a5 + 0x1898u, (uint16_t)(rd16(m, a5 + 0x1898u) + 1u)); /* 0x02A160 addq.w #1,$1898(a5) */
    d0 = (d0 & 0xFFFF0000u) |
         (uint16_t)((uint16_t)d0 + rd16(m, a5 - 0x4704u));  /* 0x02A164 add.w -$4704(a5),d0 */
    d1 = (d1 & 0xFFFF0000u) |
         (uint16_t)((uint16_t)d1 + rd16(m, a5 - 0x4702u));  /* 0x02A168 add.w -$4702(a5),d1 */

    wr16(m, a1, 0u);                                    /* 0x02A16C clr.w (a1)+ */
    wr16(m, a1 + 2u, 0u);                               /* 0x02A16E clr.w (a1)+ */
    wr16(m, a1 + 4u, (uint16_t)d3);                     /* 0x02A170 move.w d3,(a1)+ */
    wr16(m, a1 + 6u, (uint16_t)d0);                     /* 0x02A172 move.w d0,(a1)+ */
    wr16(m, a1 + 8u, (uint16_t)d1);                     /* 0x02A174 move.w d1,(a1)+ */
    wr16(m, a1 + 10u, (uint16_t)d5);                    /* 0x02A176 move.w d5,(a1)+ */
    wr32(m, a1 + 12u, a0);                              /* 0x02A178 move.l a0,(a1)+ */
    wr32(m, a1 + 16u, 0x00032652u);                     /* 0x02A17A move.l #$32652,(a1)+ */
    wr32(m, a5 + 0x1894u, a1 + 20u);                    /* 0x02A180 move.l a1,$1894(a5) */
    r->a[1] = a1 + 20u;
    r->d[0] = d0; r->d[1] = d1;
    r->a[7] += 4u;                                      /* 0x02A184 rts */
    return 0;

full:
    d0 = (d0 & 0xFFFF0000u) | 0x07FFu;                  /* 0x02A186 move.w #$7ff,d0 */
    d1 = (d1 & 0xFFFF0000u) | 0x07FFu;                  /* 0x02A18A move.w #$7ff,d1 */
    d2 = (d2 & 0xFFFF0000u) | 0xFFFFu;                  /* 0x02A18E move.w #$ffff,d2 */
    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2;
    r->a[7] += 4u;                                      /* 0x02A192 rts */
    return 0;
}
