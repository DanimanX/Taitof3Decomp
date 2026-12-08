/* ROM 0x02A794: staging spawn: appends a 0x14-byte record to the object spawn queue.
 * Loads the write pointer at A5+0x22A0; if it is past 0x409D9A (full) sets D0/D1=0x7FF,
 * D2=0xFFFF. Otherwise bumps the count at A5+0x22A4, makes D0/D1 relative to
 * A5-0x4504/A5-0x4502 and appends a 0x14-byte record (0, D4, D3, D0, D1, D5,
 * A0, handler 0x32404). */
#include "gl_auto.h"

int Gl_02A794(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t d3 = r->d[3], d5 = r->d[5];
    uint32_t a0 = r->a[0];
    uint32_t a1 = rd32(m, a5 + 0x22A0u);                /* 0x02A794 movea.l $22a0(a5),a1 */

    if (a1 >= 0x0040A7A6u)                              /* 0x02A798 cmpa.l #$40a7a6,a1 ; 0x02A79E bcc.b */
        goto full;

    wr16(m, a5 + 0x22A4u, (uint16_t)(rd16(m, a5 + 0x22A4u) + 1u)); /* 0x02A7A0 addq.w #1,$22a4(a5) */
    d0 = (d0 & 0xFFFF0000u) |
         (uint16_t)((uint16_t)d0 + rd16(m, a5 - 0x4504u));  /* 0x02A7A4 add.w -$4504(a5),d0 */
    d1 = (d1 & 0xFFFF0000u) |
         (uint16_t)((uint16_t)d1 + rd16(m, a5 - 0x4502u));  /* 0x02A7A8 add.w -$4502(a5),d1 */

    wr16(m, a1, 0u);                                    /* 0x02A7AC clr.w (a1)+ */
    wr16(m, a1 + 2u, (uint16_t)r->d[4]);               /* 0x02A7AE move.w d4,(a1)+ */
    wr16(m, a1 + 4u, (uint16_t)d3);                     /* 0x02A7B0 move.w d3,(a1)+ */
    wr16(m, a1 + 6u, (uint16_t)d0);                     /* 0x02A7B2 move.w d0,(a1)+ */
    wr16(m, a1 + 8u, (uint16_t)d1);                     /* 0x02A7B4 move.w d1,(a1)+ */
    wr16(m, a1 + 10u, (uint16_t)d5);                    /* 0x02A7B6 move.w d5,(a1)+ */
    wr32(m, a1 + 12u, a0);                              /* 0x02A7B8 move.l a0,(a1)+ */
    wr32(m, a1 + 16u, 0x00032404u);                     /* 0x02A7BA move.l #$32404,(a1)+ */
    wr32(m, a5 + 0x22A0u, a1 + 20u);                    /* 0x02A7C0 move.l a1,$22a0(a5) */
    r->a[1] = a1 + 20u;
    r->d[0] = d0; r->d[1] = d1;
    r->a[7] += 4u;                                      /* 0x02A7C4 rts */
    return 0;

full:
    d0 = (d0 & 0xFFFF0000u) | 0x07FFu;                  /* 0x02A7C6 move.w #$7ff,d0 */
    d1 = (d1 & 0xFFFF0000u) | 0x07FFu;                  /* 0x02A7CA move.w #$7ff,d1 */
    d2 = (d2 & 0xFFFF0000u) | 0xFFFFu;                  /* 0x02A7CE move.w #$ffff,d2 */
    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2;
    r->a[7] += 4u;                                      /* 0x02A7D2 rts */
    return 0;
}
