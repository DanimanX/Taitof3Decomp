/* partial 0x007962: service-menu switch test setup/teardown wrapper (clears fix RAM, exits when 0x40794D bits 3..4 are set). */
#include "pb_auto.h"

int Pb_007962(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 36u;
    uint32_t d0, d1;

    r->a[7] = save_sp;                              /* 0x007962 movem.l d2-d7/a2-a4, -(a7) */
    wr32(m, save_sp + 0u, r->d[2]);
    wr32(m, save_sp + 4u, r->d[3]);
    wr32(m, save_sp + 8u, r->d[4]);
    wr32(m, save_sp + 12u, r->d[5]);
    wr32(m, save_sp + 16u, r->d[6]);
    wr32(m, save_sp + 20u, r->d[7]);
    wr32(m, save_sp + 24u, r->a[2]);
    wr32(m, save_sp + 28u, r->a[3]);
    wr32(m, save_sp + 32u, r->a[4]);

    r->a[3] = 0x00005688u;                          /* 0x007966 movea.l #$5688, a3 */
    r->a[4] = 0x0061C000u;                          /* 0x00796C movea.l #$61c000, a4 */
    r->d[2] = 0x000078DCu;                          /* 0x007972 move.l #$78dc, d2 */
    r->d[3] = 0x00407954u;                          /* 0x007978 move.l #$407954, d3 */
    r->d[4] = 0x00407958u;                          /* 0x00797E move.l #$407958, d4 */
    r->d[6] = 0x00407950u;                          /* 0x007984 move.l #$407950, d6 */
    r->d[7] = 0x0040795Cu;                          /* 0x00798A move.l #$40795c, d7 */

    push_long(m, r, 0x00007996u);                   /* 0x007990 jsr $5830.l */
    if (Pb_005830(m, r) < 0) {
        return -1;
    }

    r->d[5] = 0u;                                   /* 0x007996 moveq #$0, d5 */

    /* 0x007998 bra.w $8218 */
    d1 = (uint32_t)rd8(m, 0x0040794Du);             /* 0x008218..0x00821A moveq #$0, d1 ; move.b $40794d.l, d1 */
    d0 = d1;                                        /* 0x008220 move.l d1, d0 */
    d0 = set_word(d0, (uint16_t)(d0 & 0x0010u));    /* 0x008222 andi.w #$10, d0 */
    d1 = set_word(d1, (uint16_t)(d1 & 0x0008u));    /* 0x008226 andi.w #$8, d1 */
    d0 |= d1;                                       /* 0x00822A or.l d1, d0 */
    r->d[0] = d0;
    r->d[1] = d1;
    if (d0 == 0u) {                                 /* 0x00822C beq.w $799c */
        /* 0x00799C..0x008216 (no capture reaches it yet, not counted) */
        return -1;
    }

    wr8(m, 0x00407964u, 0u);                        /* 0x008230 clr.b $407964.l */
    wr8(m, 0x00407965u, 0u);                        /* 0x008236 clr.b $407965.l */
    push_long(m, r, 0x00008242u);                   /* 0x00823C jsr $5830.l */
    if (Pb_005830(m, r) < 0) {
        return -1;
    }

    r->d[2] = rd32(m, save_sp + 0u);                /* 0x008242 movem.l (a7)+, d2-d7/a2-a4 */
    r->d[3] = rd32(m, save_sp + 4u);
    r->d[4] = rd32(m, save_sp + 8u);
    r->d[5] = rd32(m, save_sp + 12u);
    r->d[6] = rd32(m, save_sp + 16u);
    r->d[7] = rd32(m, save_sp + 20u);
    r->a[2] = rd32(m, save_sp + 24u);
    r->a[3] = rd32(m, save_sp + 28u);
    r->a[4] = rd32(m, save_sp + 32u);
    r->a[7] = sp + 4u;                              /* 0x008246 rts */
    return 0;
}
