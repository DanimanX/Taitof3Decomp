/* ROM 0x0148D0: fill 224-entry scroll/raster line offset and scale tables at *(A5-0x5CA8) and *(A5-0x5CB8) from 64-byte ROM table 0x014916..0x014955 indexed by *(A5-0x7F50)&0x3F and ROM lookup 0x01016C. */
#include "gl_auto.h"

int Gl_0148D0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t idx = (uint16_t)(rd16(m, a5 - 0x7F50u) & 0x003Fu); /* 0x0148D0..0x0148D4 */
    uint32_t a0 = 0x00014916u + (uint32_t)idx;                  /* 0x0148D8 lea.l $14916(pc, d0.w), a0 */
    uint32_t a1 = 0x00014956u;                                  /* 0x0148DC lea.l $14956(pc), a1 */
    uint32_t a2 = rd32(m, a5 - 0x5CA8u);                        /* 0x0148E0 movea.l -$5ca8(a5), a2 */
    uint32_t a3 = rd32(m, a5 - 0x5CB8u);                        /* 0x0148E4 movea.l -$5cb8(a5), a3 */
    uint32_t a6 = 0x0001016Cu;                                  /* 0x0148E8 lea.l $1016c.l, a6 */
    uint8_t d2b = rd8(m, a5 - 0x7F31u);                         /* 0x0148EE move.b -$7f31(a5), d2 */
    uint16_t d0w = idx;
    uint16_t d1w = (uint16_t)r->d[1];
    int i;

    for (i = 0; i < 0xE0; i++) {                                /* 0x0148F2..0x014910 move.w #$df, d7 ; dbra */
        uint8_t b = rd8(m, a0++);                               /* 0x0148F6 move.b (a0)+, d0 */
        d0w = (uint16_t)(((uint16_t)b << 8) | d2b);             /* 0x0148F8..0x0148FC */
        wr16(m, a2, d0w);                                       /* 0x0148FE move.w d0, (a2)+ */
        a2 += 2u;
        d1w = (uint16_t)b;                                      /* 0x014900 andi.w #$ff, d1 */
        wr16(m, a3, rd16(m, a6 + (uint32_t)d1w * 2u));          /* 0x014904 move.w (a6, d1.w * 2), (a3)+ */
        a3 += 2u;
        if (a0 >= a1) {                                         /* 0x014908..0x01490A cmpa.l a1, a0 ; bcs */
            a0 = 0x00014916u;                                   /* 0x01490C lea.l $14916(pc), a0 */
        }
    }

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;
    r->d[7] = set_word(r->d[7], 0xFFFFu);
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = a3;
    r->a[6] = a6;
    r->a[7] += 4u;                                              /* 0x014914 rts */
    return 0;
}
