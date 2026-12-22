/* ROM 0x000D70: scan task slots 0x408162..0x40DF62 matching ID word at SP+0 and non-zero pending PC at +8 (excluding current slot), shift saved 15-long frame down by 4, inject pending PC, and mark slot 0xFF01. */
#include "kk_auto.h"

int Kk_000D70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t d0w;
    uint32_t a6, a1, a0, d1, d2;
    int i;

    r->a[7] = sp - 28u;                                            /* 0x000D70 movem.l d0-d3/a0-a1/a6, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->a[0]);
    wr32(m, r->a[7] + 20u, r->a[1]);
    wr32(m, r->a[7] + 24u, r->a[6]);

    d0w = rd16(m, r->a[7] + 0x1Cu);                                /* 0x000D74 move.w $1c(a7), d0 */
    a6 = 0x00408162u;                                              /* 0x000D78 lea.l $408162.l, a6 */
    a1 = rd32(m, 0x0040E162u) - 2u;                                /* 0x000D7E..0x000D84 movea.l $40e162.l, a1 ; subq.l #$2, a1 */

    d1 = 0u;                                                       /* 0x000D86 moveq #$0, d1 */
    do {
        if (rd16(m, a6) != 0u &&                                   /* 0x000D88..0x000D8A tst.w (a6) ; beq.b $dba */
            rd16(m, a6 + 6u) == d0w) {                             /* 0x000D8C..0x000D90 cmp.w $6(a6), d0 ; bne.b $dba */
            d2 = rd32(m, a6 + 8u);                                 /* 0x000D92 move.l $8(a6), d2 */
            if (d2 != 0u && a6 != a1) {                            /* 0x000D96..0x000D9A beq.b $dba ; cmpa.l a1, a6 ; beq.b $dba */
                wr32(m, a6 + 8u, 0u);                              /* 0x000D9C clr.l $8(a6) */
                a0 = rd32(m, a6 + 2u) - 4u;                        /* 0x000DA0..0x000DA4 movea.l $2(a6), a0 ; subq.l #$4, a0 */
                wr32(m, a6 + 2u, a0);                              /* 0x000DA6 move.l a0, $2(a6) */
                for (i = 0; i < 15; i++) {                         /* 0x000DAA..0x000DB0 moveq #$e, d1 ; move.l $4(a0), (a0)+ ; dbra d1, $dac */
                    wr32(m, a0, rd32(m, a0 + 4u));
                    a0 += 4u;
                }
                d1 = 0xFFFFu;                                      /* 0x000DB0 (d1.w after the dbra) */
                wr32(m, a0, d2);                                   /* 0x000DB4 move.l d2, (a0)+ */
                wr16(m, a6, 0xFF01u);                              /* 0x000DB6 move.w #$ff01, (a6) */
            }
        }
        a6 += 0x0200u;                                             /* 0x000DBA lea.l $200(a6), a6 */
    } while (a6 < 0x0040E162u);                                    /* 0x000DBE..0x000DC4 cmpa.l #$40e162, a6 ; bcs.b $d88 */

    d1 = set_word(d1, (uint16_t)(d1 - 1u));                        /* 0x000DC6 subq.w #$1, d1 */
    (void)d1;                                                      /* dead: the movem restores D1 */
    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x000DC8 movem.l (a7)+, d0-d3/a0-a1/a6 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[0] = rd32(m, r->a[7] + 16u);
    r->a[1] = rd32(m, r->a[7] + 20u);
    r->a[6] = rd32(m, r->a[7] + 24u);
    r->a[7] = sp + 4u;                                             /* 0x000DCC rts */
    return 0;
}
