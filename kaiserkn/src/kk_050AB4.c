/* ROM 0x050AB4: when both fighter states (A5+0x3222 and A5+0x3422) equal 0x000B, fill 0x628000+off with 0x0080 and set bit 14 on 0x62B000+off. */
#include "kk_auto.h"

int Kk_050AB4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    int16_t off;
    uint32_t a0;
    uint16_t d1w;

    if (rd16(m, a5 + 0x3222u) != 0x000Bu) {                        /* 0x050AB4..0x050ABA cmpi.w #$b,$3222(a5) ; bne.b $50b00 */
        r->a[7] += 4u;                                             /* 0x050B00 rts */
        return 0;
    }
    if (rd16(m, a5 + 0x3422u) != 0x000Bu) {                        /* 0x050ABC..0x050AC2 cmpi.w #$b,$3422(a5) ; bne.b $50b00 */
        r->a[7] += 4u;                                             /* 0x050B00 rts */
        return 0;
    }

    r->a[7] = sp - 16u;                                            /* 0x050AC4 movem.l d0-d1/a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[1]);

    off = (int16_t)rd16(m, a5 - 0x7EF8u);                          /* 0x050ACE / 0x050AE4 -$7ef8(a5) */

    a0 = (uint32_t)(0x00628000 + (int32_t)off);                    /* 0x050AC8..0x050ACE lea.l $628000.l,a0 ; adda.w -$7ef8(a5),a0 */
    d1w = 0x005Fu;                                                 /* 0x050AD2 moveq #$5f,d1 */
    do {
        wr16(m, a0, 0x0080u);                                      /* 0x050AD4..0x050AD8 move.w #$80,d0 ; move.w d0,(a0)+ */
        a0 += 2u;
        d1w = (uint16_t)(d1w - 1u);                                /* 0x050ADA dbra d1,$50ad8 */
    } while (d1w != 0xFFFFu);

    a0 = (uint32_t)(0x0062B000 + (int32_t)off);                    /* 0x050ADE..0x050AE4 lea.l $62b000.l,a0 ; adda.w -$7ef8(a5),a0 */
    d1w = 0x00DFu;                                                 /* 0x050AE8 move.w #$df,d1 */
    {
        uint16_t w = (uint16_t)((rd16(m, a0) & 0x3FFFu) | 0x4000u);/* 0x050AEC..0x050AF2 move.w (a0),d0 ; andi.w #$3fff,d0 ; ori.w #$4000,d0 */
        do {
            wr16(m, a0, w);                                        /* 0x050AF6 move.w d0,(a0)+ */
            a0 += 2u;
            d1w = (uint16_t)(d1w - 1u);                            /* 0x050AF8 dbra d1,$50af6 */
        } while (d1w != 0xFFFFu);
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x050AFC movem.l (a7)+,d0-d1/a0-a1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[7] = sp + 4u;                                             /* 0x050B00 rts */
    return 0;
}
