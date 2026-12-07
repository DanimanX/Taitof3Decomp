/* ROM 0x0337CC: build a display/command list at A0 (descending) from a source table at A4 */
#include "gl_auto.h"

int Gl_0337CC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    uint32_t d1 = r->d[1];
    uint32_t d4 = r->d[4];
    uint32_t d5 = r->d[5];
    uint16_t w;

    a4 += 4;                                    /* 0x0337CC addq.l #$4,a4 */
    a0 -= 8;                                    /* 0x0337CE subq.l #$8,a0 */
    wr16(m, a0, 0x7500);                        /* 0x0337D0 move.w #$7500,(a0) */
    a0 -= 8;                                    /* 0x0337D4 subq.l #$8,a0 */
    a4 -= 2; w = rd16(m, a4); wr16(m, a0, w);   /* 0x0337D6 move.w -(a4),(a0) */
    a0 -= 8;                                    /* 0x0337D8 subq.l #$8,a0 */
    wr16(m, a0, 0xcd00);                        /* 0x0337DA move.w #$cd00,(a0) */
    a0 -= 8;                                    /* 0x0337DE subq.l #$8,a0 */
    a4 -= 2; w = rd16(m, a4); wr16(m, a0, w);   /* 0x0337E0 move.w -(a4),(a0) */
    a4 += 8;                                    /* 0x0337E2 addq.l #$8,a4 */
    a0 -= 8;                                    /* 0x0337E4 subq.l #$8,a0 */
    wr16(m, a0, 0x7d00);                        /* 0x0337E6 move.w #$7d00,(a0) */
    a0 -= 8;                                    /* 0x0337EA subq.l #$8,a0 */
    a4 -= 2; w = rd16(m, a4); wr16(m, a0, w);   /* 0x0337EC move.w -(a4),(a0) */
    a0 -= 8;                                    /* 0x0337EE subq.l #$8,a0 */
    wr16(m, a0, 0xcd00);                        /* 0x0337F0 move.w #$cd00,(a0) */
    a0 -= 8;                                    /* 0x0337F4 subq.l #$8,a0 */
    a4 -= 2; w = rd16(m, a4); wr16(m, a0, w);   /* 0x0337F6 move.w -(a4),(a0) */
    a4 += 8;                                    /* 0x0337F8 addq.l #$8,a4 */
    a0 -= 8;                                    /* 0x0337FA subq.l #$8,a0 */
    wr16(m, a0, 0x7d00);                        /* 0x0337FC move.w #$7d00,(a0) */
    a0 -= 8;                                    /* 0x033800 subq.l #$8,a0 */
    a4 -= 2; w = rd16(m, a4); wr16(m, a0, w);   /* 0x033802 move.w -(a4),(a0) */
    a0 -= 8;                                    /* 0x033804 subq.l #$8,a0 */
    wr16(m, a0, 0xcd00);                        /* 0x033806 move.w #$cd00,(a0) */
    a0 -= 8;                                    /* 0x03380A subq.l #$8,a0 */
    a4 -= 2; w = rd16(m, a4); wr16(m, a0, w);   /* 0x03380C move.w -(a4),(a0) */
    a4 += 8;                                    /* 0x03380E addq.l #$8,a4 */
    a0 -= 8;                                    /* 0x033810 subq.l #$8,a0 */
    wr16(m, a0, 0x7d00);                        /* 0x033812 move.w #$7d00,(a0) */
    a0 -= 8;                                    /* 0x033816 subq.l #$8,a0 */
    a4 -= 2; w = rd16(m, a4); wr16(m, a0, w);   /* 0x033818 move.w -(a4),(a0) */
    a0 -= 8;                                    /* 0x03381A subq.l #$8,a0 */
    d5 |= 0x900;                                /* 0x03381C ori.w #$900,d5 */
    wr16(m, a0, (uint16_t)d5);                  /* 0x033820 move.w d5,(a0) */
    a0 -= 4; wr32(m, a0, d1);                   /* 0x033822 move.l d1,-(a0) */
    a0 -= 2; wr16(m, a0, (uint16_t)d4);         /* 0x033824 move.w d4,-(a0) */
    a4 -= 2; w = rd16(m, a4);                   /* 0x033826 move.w -(a4),-(a0) */
    a0 -= 2; wr16(m, a0, w);

    r->a[0] = a0;
    r->a[4] = a4;
    r->d[5] = d5;
    r->a[7] += 4;                               /* 0x033828 rts */
    return 0;
}
