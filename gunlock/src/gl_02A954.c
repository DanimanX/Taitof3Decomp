/* ROM 0x02A954: staging spawn: appends a 0x14-byte record to the object spawn queue.
 * Loads the write pointer at A5+0x36B8; if it is past 0x40BBBE (full) sets D0/D1=0x7FF,
 * D2=0xFFFF. Otherwise bumps the count at A5+0x36BC, makes D0/D1 relative to
 * A5-0x4104/A5-0x4102 and appends a 0x14-byte record (0, D4, D3, D0, D1, D5,
 * A0, handler 0x32686). */
#include "gl_auto.h"

int Gl_02A954(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t d3 = r->d[3], d5 = r->d[5];
    uint32_t a0 = r->a[0];
    uint32_t a1 = rd32(m, a5 + 0x36B8u);                /* 0x02A954 movea.l $36b8(a5),a1 */

    if (a1 >= 0x0040BBBEu)                              /* 0x02A958 cmpa.l #$40bbbe,a1 ; 0x02A95E bcc.b */
        goto full;

    wr16(m, a5 + 0x36BCu, (uint16_t)(rd16(m, a5 + 0x36BCu) + 1u)); /* 0x02A960 addq.w #1,$36bc(a5) */
    d0 = (d0 & 0xFFFF0000u) |
         (uint16_t)((uint16_t)d0 + rd16(m, a5 - 0x4104u));  /* 0x02A964 add.w -$4104(a5),d0 */
    d1 = (d1 & 0xFFFF0000u) |
         (uint16_t)((uint16_t)d1 + rd16(m, a5 - 0x4102u));  /* 0x02A968 add.w -$4102(a5),d1 */

    wr16(m, a1, 0u);                                    /* 0x02A96C clr.w (a1)+ */
    wr16(m, a1 + 2u, (uint16_t)r->d[4]);               /* 0x02A96E move.w d4,(a1)+ */
    wr16(m, a1 + 4u, (uint16_t)d3);                     /* 0x02A970 move.w d3,(a1)+ */
    wr16(m, a1 + 6u, (uint16_t)d0);                     /* 0x02A972 move.w d0,(a1)+ */
    wr16(m, a1 + 8u, (uint16_t)d1);                     /* 0x02A974 move.w d1,(a1)+ */
    wr16(m, a1 + 10u, (uint16_t)d5);                    /* 0x02A976 move.w d5,(a1)+ */
    wr32(m, a1 + 12u, a0);                              /* 0x02A978 move.l a0,(a1)+ */
    wr32(m, a1 + 16u, 0x00032686u);                     /* 0x02A97A move.l #$32686,(a1)+ */
    wr32(m, a5 + 0x36B8u, a1 + 20u);                    /* 0x02A980 move.l a1,$36b8(a5) */
    r->a[1] = a1 + 20u;
    r->d[0] = d0; r->d[1] = d1;
    r->a[7] += 4u;                                      /* 0x02A984 rts */
    return 0;

full:
    d0 = (d0 & 0xFFFF0000u) | 0x07FFu;                  /* 0x02A986 move.w #$7ff,d0 */
    d1 = (d1 & 0xFFFF0000u) | 0x07FFu;                  /* 0x02A98A move.w #$7ff,d1 */
    d2 = (d2 & 0xFFFF0000u) | 0xFFFFu;                  /* 0x02A98E move.w #$ffff,d2 */
    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2;
    r->a[7] += 4u;                                      /* 0x02A992 rts */
    return 0;
}
