/* ROM 0x04D3C0: initialize stage palette/object slot table at A5+0x5D9A/0x5DCA from descriptor list A0 and store A1 at A5+0x5E8A. */
#include "kk_auto.h"

int Kk_04D3C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = 0u;                                              /* 0x04D3CA moveq #$0, d2 */
    uint32_t a4 = r->a[0];                                         /* 0x04D3C4 movea.l a0,a4 */
    uint32_t a0, a1;
    uint16_t d0w;

    r->a[7] = sp - 8u;                                             /* 0x04D3C0 movem.l d2/a4,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[2]);
    wr32(m, r->a[7] + 4u, r->a[4]);

    wr32(m, a5 + 0x5E8Au, r->a[1]);                                /* 0x04D3C6 move.l a1,$5e8a(a5) */
    a0 = a5 + 0x5D9Au;                                             /* 0x04D3CC lea.l $5d9a(a5),a0 */
    a1 = a5 + 0x5DCAu;                                             /* 0x04D3D0 lea.l $5dca(a5),a1 ; 0x04D3D4 bra.b $4d3e4 */

    for (;;) {
        d0w = rd16(m, a4);                                         /* 0x04D3E4 move.w (a4)+,d0 */
        a4 += 2u;
        d0 = set_word(d0, d0w);
        if ((int16_t)d0w <= 0) {                                   /* 0x04D3E6 bgt.b $4d3d6 */
            break;
        }
        d1 = rd32(m, a4);                                          /* 0x04D3D6 move.l (a4)+,d1 */
        a4 += 4u;
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 + d0w));         /* 0x04D3D8 add.w d0,d2 */
        d0w = (uint16_t)(d0w - 1u);                                /* 0x04D3DA subq.w #$1,d0 */
        do {
            wr8(m, a0, 0u);                                        /* 0x04D3DC clr.b (a0)+ */
            a0 += 1u;
            wr32(m, a1, d1);                                       /* 0x04D3DE move.l d1,(a1)+ */
            a1 += 4u;
            d0w = (uint16_t)(d0w - 1u);                            /* 0x04D3E0 dbra d0,$4d3dc */
        } while (d0w != 0xFFFFu);
        d0 = set_word(d0, d0w);
    }

    wr16(m, a5 + 0x5E92u, (uint16_t)d2);                           /* 0x04D3E8 move.w d2,$5e92(a5) */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[2] = rd32(m, r->a[7] + 0u);                               /* 0x04D3EC movem.l (a7)+,d2/a4 */
    r->a[4] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;                                             /* 0x04D3F0 rts */
    return 0;
}
