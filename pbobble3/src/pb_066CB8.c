/* ROM 0x066CB8: format unsigned 32-bit integer 8(A6) (up to 8 decimal digits) into buffer C(A6) padded with char 10(A6) to width 12(A6) + NUL. */
#include "pb_auto.h"

static uint32_t divu_w(uint32_t dividend, uint16_t divisor)
{
    uint32_t q = dividend / divisor;
    uint32_t rem = dividend % divisor;
    if (q > 0xFFFFu) {
        return dividend;
    }
    return (rem << 16) | q;
}

int Pb_066CB8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;                    /* 0x066CB8 link.w a6,#$0 */
    uint32_t save_sp = a6_frame - 28u;
    uint32_t d7, a0, d5, d4;
    uint16_t d1w, d2w, d3w;

    wr32(m, a6_frame, r->a[6]);
    r->a[7] = save_sp;                              /* 0x066CBC movem.l d1-d5/d7/a0,-(a7) */
    wr32(m, save_sp + 0u, r->d[1]);
    wr32(m, save_sp + 4u, r->d[2]);
    wr32(m, save_sp + 8u, r->d[3]);
    wr32(m, save_sp + 12u, r->d[4]);
    wr32(m, save_sp + 16u, r->d[5]);
    wr32(m, save_sp + 20u, r->d[7]);
    wr32(m, save_sp + 24u, r->a[0]);

    d7 = rd32(m, a6_frame + 8u);                    /* 0x066CC0 move.l $8(a6),d7 */
    a0 = rd32(m, a6_frame + 0x0Cu);                 /* 0x066CC4 movea.l $c(a6),a0 */
    d1w = rd16(m, a6_frame + 0x10u);                /* 0x066CC8 move.w $10(a6),d1 */
    d2w = rd16(m, a6_frame + 0x12u);                /* 0x066CCC move.w $12(a6),d2 */

    d7 = divu_w(d7, 0x2710u);                       /* 0x066CD0 divu.w #$2710,d7 */
    d5 = (uint16_t)d7;                              /* 0x066CD4..0x066CD6 clr.l d5 ; move.w d7,d5 */
    d7 = (d7 >> 16);                                /* 0x066CD8..0x066CDA clr.w d7 ; swap d7 */
    d3w = 8u;                                       /* 0x066CDC moveq #$8,d3 */
    d4 = 0x03E8u;                                   /* 0x066CDE move.l #$3e8,d4 */

    for (;;) {                                      /* 0x066CE4..0x066D12 */
        d5 = divu_w(d5, (uint16_t)d4);              /* 0x066CE4 divu.w d4,d5 */
        if ((uint16_t)d5 > 0u || (int16_t)d3w <= 1) { /* 0x066CE6..0x066CF0 */
            break;
        }
        d3w = (uint16_t)(d3w - 1u);                 /* 0x066CF2 subq.w #$1,d3 */
        if (d3w == 4u) {                            /* 0x066CF4..0x066CF8 */
            d4 = 0x03E8u;                           /* 0x066CFA move.l #$3e8,d4 */
            d5 = d7;                                /* 0x066D00 move.l d7,d5 */
        } else {
            d4 = divu_w(d4, 10u) & 0xFFFFu;         /* 0x066D04..0x066D08 divu.w #$a,d4 ; andi.l #$ffff,d4 */
            d5 >>= 16;                              /* 0x066D0E..0x066D10 clr.w d5 ; swap d5 */
        }
    }

    d2w = (uint16_t)(d2w - d3w);                    /* 0x066D14 sub.w d3,d2 */
    while ((int16_t)d2w > 0) {                      /* 0x066D16..0x066D20 */
        wr8(m, a0++, (uint8_t)d1w);                 /* 0x066D1C move.b d1,(a0)+ */
        d2w = (uint16_t)(d2w - 1u);                 /* 0x066D1E subq.w #$1,d2 */
    }

    for (;;) {                                      /* 0x066D22..0x066D50 */
        d5 = (d5 & 0xFFFF0000u) | (uint16_t)((d5 & 0xFFFFu) | 0x0030u); /* 0x066D22 ori.w #$30,d5 */
        wr8(m, a0++, (uint8_t)d5);                  /* 0x066D26 move.b d5,(a0)+ */
        if ((int16_t)d3w <= 1) {                    /* 0x066D28..0x066D2C */
            break;
        }
        d3w = (uint16_t)(d3w - 1u);                 /* 0x066D2E subq.w #$1,d3 */
        if (d3w == 4u) {                            /* 0x066D30..0x066D34 */
            d4 = 0x03E8u;                           /* 0x066D36 move.l #$3e8,d4 */
            d5 = d7;                                /* 0x066D3C move.l d7,d5 */
        } else {
            d4 = divu_w(d4, 10u) & 0xFFFFu;         /* 0x066D40..0x066D44 */
            d5 >>= 16;                              /* 0x066D4A..0x066D4C */
        }
        d5 = divu_w(d5, (uint16_t)d4);              /* 0x066D4E divu.w d4,d5 */
    }

    wr8(m, a0, 0u);                                 /* 0x066D52 move.b #$0,(a0)+ */

    r->d[1] = rd32(m, save_sp + 0u);                /* 0x066D56 movem.l (a7)+,d1-d5/d7/a0 */
    r->d[2] = rd32(m, save_sp + 4u);
    r->d[3] = rd32(m, save_sp + 8u);
    r->d[4] = rd32(m, save_sp + 12u);
    r->d[5] = rd32(m, save_sp + 16u);
    r->d[7] = rd32(m, save_sp + 20u);
    r->a[0] = rd32(m, save_sp + 24u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x066D5A unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x066D5C rts */
    return 0;
}
