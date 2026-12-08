/* ROM 0x02A914: staging spawn: appends a 0x14-byte record to the object spawn queue.
 * Loads the write pointer at A5+0x2CAC; if it is past 0x40B1B2 (full) sets D0/D1=0x7FF,
 * D2=0xFFFF. Otherwise bumps the count at A5+0x2CB0, makes D0/D1 relative to
 * A5-0x4304/A5-0x4302 and appends a 0x14-byte record (0, D4, D3, D0, D1, D5,
 * A0, handler 0x3257E). */
#include "gl_auto.h"

int Gl_02A914(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t d3 = r->d[3], d5 = r->d[5];
    uint32_t a0 = r->a[0];
    uint32_t a1 = rd32(m, a5 + 0x2CACu);                /* 0x02A914 movea.l $2cac(a5),a1 */

    if (a1 >= 0x0040B1B2u)                              /* 0x02A918 cmpa.l #$40b1b2,a1 ; 0x02A91E bcc.b */
        goto full;

    wr16(m, a5 + 0x2CB0u, (uint16_t)(rd16(m, a5 + 0x2CB0u) + 1u)); /* 0x02A920 addq.w #1,$2cb0(a5) */
    d0 = (d0 & 0xFFFF0000u) |
         (uint16_t)((uint16_t)d0 + rd16(m, a5 - 0x4304u));  /* 0x02A924 add.w -$4304(a5),d0 */
    d1 = (d1 & 0xFFFF0000u) |
         (uint16_t)((uint16_t)d1 + rd16(m, a5 - 0x4302u));  /* 0x02A928 add.w -$4302(a5),d1 */

    wr16(m, a1, 0u);                                    /* 0x02A92C clr.w (a1)+ */
    wr16(m, a1 + 2u, (uint16_t)r->d[4]);               /* 0x02A92E move.w d4,(a1)+ */
    wr16(m, a1 + 4u, (uint16_t)d3);                     /* 0x02A930 move.w d3,(a1)+ */
    wr16(m, a1 + 6u, (uint16_t)d0);                     /* 0x02A932 move.w d0,(a1)+ */
    wr16(m, a1 + 8u, (uint16_t)d1);                     /* 0x02A934 move.w d1,(a1)+ */
    wr16(m, a1 + 10u, (uint16_t)d5);                    /* 0x02A936 move.w d5,(a1)+ */
    wr32(m, a1 + 12u, a0);                              /* 0x02A938 move.l a0,(a1)+ */
    wr32(m, a1 + 16u, 0x0003257Eu);                     /* 0x02A93A move.l #$3257E,(a1)+ */
    wr32(m, a5 + 0x2CACu, a1 + 20u);                    /* 0x02A940 move.l a1,$2cac(a5) */
    r->a[1] = a1 + 20u;
    r->d[0] = d0; r->d[1] = d1;
    r->a[7] += 4u;                                      /* 0x02A944 rts */
    return 0;

full:
    d0 = (d0 & 0xFFFF0000u) | 0x07FFu;                  /* 0x02A946 move.w #$7ff,d0 */
    d1 = (d1 & 0xFFFF0000u) | 0x07FFu;                  /* 0x02A94A move.w #$7ff,d1 */
    d2 = (d2 & 0xFFFF0000u) | 0xFFFFu;                  /* 0x02A94E move.w #$ffff,d2 */
    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2;
    r->a[7] += 4u;                                      /* 0x02A952 rts */
    return 0;
}
