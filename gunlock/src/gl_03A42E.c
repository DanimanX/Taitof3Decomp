/* ROM 0x03A42E: allocate a free 0x300-byte slot in bank 0x413008 (4 slots, upward or downward by toggling A5+0x6208) and initialize it from D0-D4 and table 0x0393D4. */
#include "gl_auto.h"

int Gl_03A42E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint8_t b;
    uint16_t i;
    int found = 1;

    push_long(m, r, r->d[7]);                           /* 0x03A42E move.l d7,-(a7) */
    b = (uint8_t)~rd8(m, a5 + 0x6208u);                 /* 0x03A430 not.b $6208(a5) */
    wr8(m, a5 + 0x6208u, b);
    if ((b & 0x80u) != 0u) {                            /* 0x03A434 bmi.b $3a454 (no capture reaches it yet, not counted) */
        a1 = 0x00413C08u;                               /* 0x03A454 lea.l $413c08.l,a1 */
        r->a[1] = a1;
        for (i = 0;; i++) {                             /* 0x03A45A move.w #$3,d7 */
            a1 -= 0x300u;                               /* 0x03A45E lea.l -$300(a1),a1 */
            r->a[1] = a1;
            if (rd16(m, a1) == 0u)                      /* 0x03A462 tst.w (a1) */
                break;
            if (i == 3u) {                              /* 0x03A466 dbra d7,$3a45e */
                found = 0;
                break;
            }
        }
        if (!found) {
            a1 = 0u;                                    /* 0x03A46C suba.l a1,a1 */
            r->a[1] = a1;
        }
    } else {
        a1 = 0x00413008u;                               /* 0x03A436 lea.l $413008.l,a1 */
        r->a[1] = a1;
        for (i = 0;; i++) {                             /* 0x03A43C move.w #$3,d7 */
            if (rd16(m, a1) == 0u)                      /* 0x03A440 tst.w (a1) */
                break;
            a1 += 0x300u;                               /* 0x03A444 (no capture reaches it yet, not counted) */
            r->a[1] = a1;
            if (i == 3u) {                              /* 0x03A448 dbra d7,$3a440 */
                found = 0;
                break;
            }
        }
        if (!found) {                                   /* 0x03A44C..0x03A452 (no capture reaches it yet, not counted) */
            a1 = 0u;
            r->a[1] = a1;
        }
    }

    if (found) {
        uint16_t d3w = (uint16_t)r->d[3];
        /* 0x03A472 move.w d3,(a1) ; 0x03A474 move.l $ef5e(pc,d3.w*4),$4(a1) */
        wr16(m, a1, d3w);
        wr32(m, a1 + 4u, rd32(m, 0x000393D4u + (uint32_t)(int32_t)(int16_t)d3w * 4u));
        wr32(m, a1 + 0x08u, r->d[0]);                   /* 0x03A47C movem.l d0-d2,$8(a1) */
        wr32(m, a1 + 0x0Cu, r->d[1]);
        wr32(m, a1 + 0x10u, r->d[2]);
        wr32(m, a1 + 0x40u, r->d[4]);                   /* 0x03A482 move.l d4,$40(a1) */
        wr32(m, a1 + 0x3Cu, 0u);                        /* 0x03A486 clr.l $3c(a1) */
        wr16(m, a1 + 0x34u, 0u);                        /* 0x03A48A clr.w $34(a1) */
        wr16(m, a1 + 0x3Au, 0u);                        /* 0x03A48E clr.w $3a(a1) */
        wr16(m, a1 + 0x24u, 0x07FFu);                   /* 0x03A492 move.w #$7ff,$24(a1) */
        wr16(m, a1 + 0x26u, 0x07FFu);                   /* 0x03A498 move.w #$7ff,$26(a1) */
    }
    r->d[7] = rd32(m, r->a[7]);                         /* 0x03A49E move.l (a7)+,d7 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                      /* 0x03A4A2 rts */
    return 0;
}
