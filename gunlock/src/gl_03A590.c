/* ROM 0x03A590: allocate a 0x80-byte object slot from either of two tables of
 * slot headers (0x41BA08 ascending / 0x41C608 descending, 0x18 slots each,
 * picked by the high bit of the byte NOTed at A5+0x620C), seed it with D3 and
 * the per-type long from the ROM table at 0x39474, copy D0-D2, store D4 and
 * clear/initialise the remaining fields. Returns the slot in A1 (0 when none
 * is free). */
#include "gl_auto.h"

int Gl_03A590(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a1;
    uint32_t d7;
    uint8_t b;
    int found = 0;

    /* 0x03A590 move.l d7,-(a7) */
    sp -= 4u;
    wr32(m, sp, r->d[7]);
    r->a[7] = sp;

    /* 0x03A592 not.b $620c(a5) ; 0x03A596 bmi.b $3a5b6 */
    b = (uint8_t)~rd8(m, a5 + 0x620Cu);
    wr8(m, a5 + 0x620Cu, b);

    if (b & 0x80u) {
        /* 0x03A5B6 lea.l $41c608.l,a1 ; 0x03A5BC move.w #$17,d7 */
        a1 = 0x0041C608u;
        d7 = 0x0017u;
        for (;;) {
            /* 0x03A5C0 lea.l -$80(a1),a1 ; 0x03A5C4 tst.w (a1) ; 0x03A5C6 beq.b $3a5d4 */
            a1 -= 0x80u;
            if (rd16(m, a1) == 0u) {
                found = 1;
                break;
            }
            d7--;                                   /* 0x03A5C8 dbra d7, $3a5c0 */
            if ((int16_t)d7 < 0)
                break;
        }
    } else {
        /* 0x03A598 lea.l $41ba08.l,a1 ; 0x03A59E move.w #$17,d7 */
        a1 = 0x0041BA08u;
        d7 = 0x0017u;
        for (;;) {
            /* 0x03A5A2 tst.w (a1) ; 0x03A5A4 beq.b $3a5d4 */
            if (rd16(m, a1) == 0u) {
                found = 1;
                break;
            }
            a1 += 0x80u;                            /* 0x03A5A6 lea.l $80(a1),a1 */
            d7--;                                   /* 0x03A5AA dbra d7, $3a5a2 */
            if ((int16_t)d7 < 0)
                break;
        }
    }

    if (!found) {
        /* 0x03A5AE / 0x03A5CC move.l (a7)+,d7 ; suba.l a1,a1 ; 0x03A5B4 rts */
        r->d[7] = rd32(m, sp);
        r->a[1] = 0u;
        r->a[7] = sp + 8u;                          /* pop d7, then the rts */
        return 0;
    }

    /* 0x03A5D4 move.w d3,(a1) */
    wr16(m, a1, (uint16_t)r->d[3]);
    /* 0x03A5D6 move.l $ee9c(a16,d3.w*4),$4(a1) — long table at 0x3a5d8-0x1164 */
    wr32(m, a1 + 4u, rd32(m, 0x00039474u
                             + (uint32_t)(int32_t)(int16_t)(r->d[3] & 0xFFFFu) * 4u));
    /* 0x03A5DE movem.l d0-d2,$8(a1) */
    wr32(m, a1 + 8u, r->d[0]);
    wr32(m, a1 + 0xCu, r->d[1]);
    wr32(m, a1 + 0x10u, r->d[2]);
    /* 0x03A5E4 move.l d4,$40(a1) */
    wr32(m, a1 + 0x40u, r->d[4]);
    /* 0x03A5E8 clr.l $3c(a1) */
    wr32(m, a1 + 0x3Cu, 0u);
    /* 0x03A5EC clr.w $34(a1) ; 0x03A5F0 clr.w $3a(a1) */
    wr16(m, a1 + 0x34u, 0u);
    wr16(m, a1 + 0x3Au, 0u);
    /* 0x03A5F4 move.w #$7ff,$24(a1) ; 0x03A5FA move.w #$7ff,$26(a1) */
    wr16(m, a1 + 0x24u, 0x07FFu);
    wr16(m, a1 + 0x26u, 0x07FFu);

    /* 0x03A600 move.l (a7)+,d7 ; 0x03A602 tst.l a1 ; 0x03A604 rts */
    r->d[7] = rd32(m, sp);
    r->a[1] = a1;
    r->a[7] = sp + 8u;                              /* pop d7, then the rts */
    return 0;
}
