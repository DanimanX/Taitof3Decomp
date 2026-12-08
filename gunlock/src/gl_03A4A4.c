/* ROM 0x03A4A4: allocate a sprite slot: flip the bank flag A5+0x620B; scan
 * bank 0x419A08 upward (or 0x41BA08 downward) in 0x200-byte steps for a free
 * word, then fill it from D3/D0-D2/D4 and the ROM pointer table at 0x39214. */
#include "gl_auto.h"

int Gl_03A4A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d7 = r->d[7];
    uint32_t a1;
    uint8_t b;
    int found = 0;
    unsigned i;

    push_long(m, r, d7);                                /* 0x03A4A4 move.l d7,-(a7) */
    b = (uint8_t)~rd8(m, a5 + 0x620Bu);                 /* 0x03A4A6 not.b $620b(a5) */
    wr8(m, a5 + 0x620Bu, b);
    if ((b & 0x80u) != 0u) {                            /* 0x03A4AA bmi.b $3a4ca */
        a1 = 0x0041BA08u;                               /* 0x03A4CA lea.l $41ba08.l,a1 */
        for (i = 0u; i <= 0x0Fu; i++) {                 /* 0x03A4D0 move.w #$f,d7 */
            a1 -= 0x0200u;                              /* 0x03A4D4 lea.l -$200(a1),a1 */
            if (rd16(m, a1) == 0u) {                    /* 0x03A4D8 tst.w (a1) */
                found = 1;
                break;
            }
        }
    } else {
        a1 = 0x00419A08u;                               /* 0x03A4AC lea.l $419a08.l,a1 */
        for (i = 0u; i <= 0x0Fu; i++) {                 /* 0x03A4B2 move.w #$f,d7 */
            if (rd16(m, a1) == 0u) {                    /* 0x03A4B6 tst.w (a1) */
                found = 1;
                break;
            }
            a1 += 0x0200u;                              /* 0x03A4BA lea.l $200(a1),a1 */
        }
    }

    if (found) {
        wr16(m, a1, (uint16_t)r->d[3]);                 /* 0x03A4E8 move.w d3,(a1) */
        wr32(m, a1 + 4u,
             rd32(m, 0x00039214u + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[3] * 4u)); /* 0x03A4EA */
        wr32(m, a1 + 0x08u, r->d[0]);                   /* 0x03A4F2 movem.l d0-d2,$8(a1) */
        wr32(m, a1 + 0x0Cu, r->d[1]);
        wr32(m, a1 + 0x10u, r->d[2]);
        wr32(m, a1 + 0x40u, r->d[4]);                   /* 0x03A4F8 move.l d4,$40(a1) */
        wr32(m, a1 + 0x3Cu, 0u);                        /* 0x03A4FC clr.l $3c(a1) */
        wr16(m, a1 + 0x34u, 0u);                        /* 0x03A500 clr.w $34(a1) */
        wr16(m, a1 + 0x3Au, 0u);                        /* 0x03A504 clr.w $3a(a1) */
        wr16(m, a1 + 0x24u, 0x07FFu);                   /* 0x03A508 move.w #$7ff,$24(a1) */
        wr16(m, a1 + 0x26u, 0x07FFu);                   /* 0x03A50E move.w #$7ff,$26(a1) */
    } else {
        a1 = 0u;                                        /* 0x03A4C4/0x03A4E2 suba.l a1,a1 */
    }

    r->d[7] = rd32(m, r->a[7]);                         /* 0x03A514 move.l (a7)+,d7 */
    r->a[7] += 4u;
    r->a[1] = a1;
    r->a[7] += 4u;                                      /* 0x03A518 rts */
    return 0;
}
