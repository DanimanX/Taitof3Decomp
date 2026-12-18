/* ROM 0x000C3E: allocate a task slot from the front of 0x408162..0x40DF62 with flags 0xFFFF for task id arg0 and stack arg arg1. */
#include "kk_auto.h"

int Kk_000C3E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6 = r->a[6];
    uint32_t d1 = r->d[1];
    uint16_t d0_w = (uint16_t)r->d[0];
    uint32_t a0 = r->a[0];
    uint32_t tbl;
    int16_t cnt;

    r->a[7] = sp - 4u;                                             /* 0x000C3E move.l a6,-(a7) */
    wr32(m, r->a[7], a6);
    a6 = 0x00408162u;                                              /* 0x000C40 lea.l $408162.l,a6 */
    r->a[7] -= 4u;                                                 /* 0x000C46 move.l d1,-(a7) */
    wr32(m, r->a[7], d1);
    d1 = 0xFFFFFFFFu;                                              /* 0x000C48 moveq #$ff,d1 */

    while (rd16(m, a6) != 0u) {                                    /* 0x000C4A bra.b $c62 ; 0x000C62 tst.w (a6) ; 0x000C64 beq.b $c78 */
        a6 += 0x200u;                                              /* 0x000C66 lea.l $200(a6),a6 */
        if (a6 >= 0x0040E162u) {                                   /* 0x000C6A cmpa.l #$40e162,a6 ; 0x000C70 bcs.b $c62 */
            r->d[1] = rd32(m, r->a[7]);                            /* 0x000C72 move.l (a7)+,d1 */
            r->a[6] = rd32(m, r->a[7] + 4u);                       /* 0x000C74 movea.l (a7)+,a6 */
            r->a[7] = sp + 4u;                                     /* 0x000C76 rts */
            return 0;
        }
    }

    r->a[7] -= 2u;                                                 /* 0x000C78 move.w d0,-(a7) */
    wr16(m, r->a[7], d0_w);
    d0_w = rd16(m, r->a[7] + 0x0Eu);                               /* 0x000C7A move.w $e(a7),d0 */
    r->a[7] -= 4u;                                                 /* 0x000C7E move.l a0,-(a7) */
    wr32(m, r->a[7], a0);

    wr16(m, a6, 0xFF01u);                                          /* 0x000C80 move.w #$ff01,(a6)+ */
    a6 += 2u;
    a0 = a6 + 0x1BAu;                                              /* 0x000C84 lea.l $1ba(a6),a0 */
    wr32(m, a6, a0);                                               /* 0x000C88 move.l a0,(a6)+ */
    a6 += 4u;
    wr16(m, a6, d0_w);                                             /* 0x000C8A move.w d0,(a6)+ */
    a6 += 2u;
    wr32(m, a6, 0u);                                               /* 0x000C8C clr.l (a6) */
    wr16(m, a6 + 6u, (uint16_t)d1);                                /* 0x000C8E move.w d1,$6(a6) */

    tbl = (uint32_t)(0x00000FF6 + (int32_t)(int16_t)d0_w * 4);     /* 0x000C92 lea.l $362(pc,d0.w*4),a6 */
    cnt = 0x000E;                                                  /* 0x000C98 move.w #$e,d0 */
    do {
        wr32(m, a0, 0u);                                           /* 0x000C9C clr.l (a0)+ */
        a0 += 4u;
    } while (--cnt != -1);                                         /* 0x000C9E dbra d0,$c9c */

    wr32(m, a0 - 8u, 0x00410000u);                                 /* 0x000CA2 move.l #$410000,-$8(a0) */
    wr32(m, a0, rd32(m, tbl));                                     /* 0x000CAA move.l (a6),(a0)+ */
    a0 += 4u;
    wr32(m, a0, rd32(m, r->a[7] + 0x14u));                         /* 0x000CAC move.l $14(a7),(a0) */

    r->a[0] = rd32(m, r->a[7]);                                    /* 0x000CB0 movea.l (a7)+,a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[7] + 4u);     /* 0x000CB2 move.w (a7)+,d0 */
    r->d[1] = rd32(m, r->a[7] + 6u);                               /* 0x000CB4 move.l (a7)+,d1 */
    r->a[6] = rd32(m, r->a[7] + 10u);                              /* 0x000CB6 movea.l (a7)+,a6 */
    r->a[7] = sp + 4u;                                             /* 0x000CB8 rts */
    return 0;
}
